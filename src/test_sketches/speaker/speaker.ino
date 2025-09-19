// Simple PWM audio playback for RP2040 (Pico/Pico W) without a DAC.
// Includes required Arduino and C headers.
#include <Arduino.h>
#include <math.h>
#include <string.h>
#include <LittleFS.h>
// Plays an embedded 8-bit mono PCM WAV snippet via high-frequency PWM.
// On non-RP2040 boards, falls back to simple tone() demo.

// Hardware note:
// - Drive the speaker via a small amplifier or a transistor + resistor.
// - At minimum, use a 100–220 ohm resistor in series with a small piezo.
// - For better audio, add a simple RC low-pass filter (e.g., 1k + 10nF).

// Configure the GPIO pin used for audio output.
// Override with -DSPEAKER_PIN=xx if desired.
#ifndef SPEAKER_PIN
#define SPEAKER_PIN 15
#endif
const int speakerPin = SPEAKER_PIN;


// Earle Philhower Arduino-Pico core supports analogWriteFreq()/analogWriteRange().
// We'll use ~62.5 kHz PWM to push PWM noise well above the audio band.
// Trade-off: higher PWM range improves quantization, but lowers PWM freq.
// We choose ~44.1 kHz PWM with 10-bit range for better audio and low hiss.
static const uint32_t PWM_FREQ_HZ = 44100; // PWM carrier frequency
static const uint16_t PWM_RANGE   = 1023;  // 10-bit duty range (0..1023)

// --- Minimal 8-bit PCM WAV parser (RIFF/WAVE, mono, 8-bit, PCM only) ---
struct WavInfo {
  uint32_t sampleRate = 8000;
  uint32_t dataOffset = 44;   // default typical header size
  uint32_t dataSize   = 0;    // size in bytes
  uint16_t bitsPerSample = 8;
  uint16_t numChannels   = 1;
  bool     ok            = false;
};

static uint32_t rd32(const uint8_t* p) {
  return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}
static uint16_t rd16(const uint8_t* p) {
  return (uint16_t)p[0] | ((uint16_t)p[1] << 8);
}

static WavInfo parseWav(const uint8_t* buf, size_t len) {
  WavInfo info;
  if (len < 44) return info;

  if (!(buf[0]=='R' && buf[1]=='I' && buf[2]=='F' && buf[3]=='F')) return info;
  if (!(buf[8]=='W' && buf[9]=='A' && buf[10]=='V' && buf[11]=='E')) return info;

  size_t pos = 12; // after RIFF header
  bool gotFmt = false, gotData = false;
  while (pos + 8 <= len) {
    uint32_t chunkId = rd32(buf + pos);
    uint32_t chunkSz = rd32(buf + pos + 4);
    pos += 8;
    if (pos + chunkSz > len) break;

    if (chunkId == 0x20746D66) { // 'fmt '
      if (chunkSz >= 16) {
        uint16_t audioFormat  = rd16(buf + pos + 0);
        uint16_t numChannels  = rd16(buf + pos + 2);
        uint32_t sampleRate   = rd32(buf + pos + 4);
        // uint32_t byteRate   = rd32(buf + pos + 8);
        // uint16_t blockAlign = rd16(buf + pos + 12);
        uint16_t bitsPerSample = rd16(buf + pos + 14);
        if (audioFormat == 1 && numChannels == 1 && bitsPerSample == 8) {
          info.sampleRate = sampleRate;
          info.numChannels = numChannels;
          info.bitsPerSample = bitsPerSample;
          gotFmt = true;
        }
      }
    } else if (chunkId == 0x61746164) { // 'data'
      info.dataOffset = pos;
      info.dataSize = chunkSz;
      gotData = true;
    }
    pos += chunkSz + (chunkSz & 1); // chunks are word-aligned
    if (gotFmt && gotData) break;
  }
  info.ok = gotFmt && gotData;
  return info;
}

// Play 8-bit mono PCM data via PWM at given sample rate.
static void playPCM8(const uint8_t* data, size_t len, uint32_t sampleRate) {
  const uint32_t usPerSample = 1000000UL / sampleRate;
  uint32_t nextTick = micros();
  for (size_t i = 0; i < len; ++i) {
    // 8-bit unsigned PCM maps directly to PWM duty 0..255
    // Scale to 10-bit range (x4) for finer steps
    analogWrite(speakerPin, (uint16_t)data[i] << 2);
    nextTick += usPerSample;
    // Wait until next sample time (simple busy-wait timing)
    while ((int32_t)(micros() - nextTick) < 0) {
      // spin
    }
  }
}

// Convenience: play an embedded WAV buffer (8-bit mono PCM only)
static bool playWav(const uint8_t* wav, size_t len) {
  WavInfo info = parseWav(wav, len);
  if (!info.ok) return false;
  const uint8_t* pcm = wav + info.dataOffset;
  size_t pcmLen = info.dataSize;
  if (info.bitsPerSample != 8 || info.numChannels != 1) return false;
  playPCM8(pcm, pcmLen, info.sampleRate);
  return true;
}

// ====== Streaming WAV from LittleFS with double buffer and dual-core playback ======

// Ring buffer holds pre-scaled 10-bit samples (0..PWM_RANGE)
// Use power-of-two size for fast index wrap.
static const size_t AUDIO_BUF_SAMPLES = 16384; // 16k samples (~0.74s at 22.05kHz)
static const size_t AUDIO_BUF_MASK = AUDIO_BUF_SAMPLES - 1;
static_assert((AUDIO_BUF_SAMPLES & AUDIO_BUF_MASK) == 0, "Buffer size must be power of two");

static volatile uint16_t gBuf[AUDIO_BUF_SAMPLES];
static volatile size_t gReadIdx = 0;
static volatile size_t gWriteIdx = 0;
static volatile bool   gPlayActive = false;
static volatile bool   gProducerDone = false;
static volatile uint32_t gSampleRate = 22050; // default, will be set per file

static inline size_t rbCount() {
  size_t w = gWriteIdx, r = gReadIdx;
  return (w - r) & AUDIO_BUF_MASK;
}
static inline size_t rbSpace() {
  return (AUDIO_BUF_SAMPLES - 1) - rbCount();
}
static inline void rbWrite(uint16_t v) {
  // Wait if full
  while (rbSpace() == 0 && gPlayActive) {
    tight_loop_contents();
  }
  size_t w = gWriteIdx;
  gBuf[w] = v;
  gWriteIdx = (w + 1) & AUDIO_BUF_MASK;
}
static inline bool rbRead(uint16_t &out) {
  if (rbCount() == 0) return false;
  size_t r = gReadIdx;
  out = gBuf[r];
  gReadIdx = (r + 1) & AUDIO_BUF_MASK;
  return true;
}

// Core1: precise sample output at target sample rate from ring buffer
void setup1() {}
void loop1() {
  static uint32_t nextTick = 0;
  const uint16_t mid = PWM_RANGE / 2;
  if (!gPlayActive) {
    delay(1);
    return;
  }
  // Initialize timing when playback starts
  nextTick = micros();
  const uint32_t usPerSample = 1000000UL / gSampleRate;

  while (gPlayActive) {
    uint16_t v;
    if (!rbRead(v)) {
      // Underflow: output mid to reduce clicks
      v = mid;
    }
    analogWrite(speakerPin, v);
    nextTick += usPerSample;
    while ((int32_t)(micros() - nextTick) < 0) {
      // busy-wait for precise timing
    }

    // If producer is done and buffer drained, stop playback
    if (gProducerDone && rbCount() == 0) {
      gPlayActive = false;
    }
  }
}

// File playback: supports WAV PCM mono 8-bit or 16-bit
// Returns true on success
bool playWavFile(const char* path) {
  if (!LittleFS.begin()) {
    // LittleFS not mounted or partition not set up
    return false;
  }
  File f = LittleFS.open(path, "r");
  if (!f) return false;

  // Read header (at least 44 bytes)
  uint8_t hdr[64];
  int hdrRead = f.read(hdr, sizeof(hdr));
  if (hdrRead < 44) { f.close(); return false; }
  WavInfo info = parseWav(hdr, hdrRead);
  if (!info.ok) { f.close(); return false; }
  // Seek to data
  f.seek(info.dataOffset);

  // Configure playback
  gReadIdx = gWriteIdx = 0;
  gProducerDone = false;
  gSampleRate = info.sampleRate;

  // Prefill ~half buffer to avoid underflow at start
  const size_t prefillTarget = AUDIO_BUF_SAMPLES / 2;

  if (info.bitsPerSample == 8) {
    // 8-bit unsigned mono
    while (rbCount() < prefillTarget) {
      uint8_t tmp[1024];
      int n = f.read(tmp, sizeof(tmp));
      if (n <= 0) break;
      for (int i = 0; i < n; ++i) {
        uint16_t s10 = ((uint16_t)tmp[i]) << 2; // 8->10 bit
        rbWrite(s10);
      }
    }
  } else if (info.bitsPerSample == 16) {
    // 16-bit signed mono -> 10-bit unsigned
    while (rbCount() < prefillTarget) {
      uint8_t tmp[1024];
      int n = f.read(tmp, sizeof(tmp));
      if (n <= 0) break;
      // Ensure even number of bytes
      int ns = n & ~1;
      for (int i = 0; i < ns; i += 2) {
        int16_t s = (int16_t)(tmp[i] | (tmp[i+1] << 8));
        uint16_t u = (uint16_t)(s + 32768);
        uint16_t s10 = (uint16_t)(u >> 6); // 16->10 bit
        rbWrite(s10);
      }
    }
  } else {
    f.close();
    return false; // unsupported
  }

  // Start playback on core1
  gPlayActive = true;

  // Producer loop: continue filling until EOF
  if (info.bitsPerSample == 8) {
    uint8_t tmp[2048];
    while (true) {
      int n = f.read(tmp, sizeof(tmp));
      if (n <= 0) break;
      for (int i = 0; i < n; ++i) {
        uint16_t s10 = ((uint16_t)tmp[i]) << 2;
        rbWrite(s10);
      }
    }
  } else { // 16-bit
    uint8_t tmp[2048];
    while (true) {
      int n = f.read(tmp, sizeof(tmp));
      if (n <= 0) break;
      int ns = n & ~1;
      for (int i = 0; i < ns; i += 2) {
        int16_t s = (int16_t)(tmp[i] | (tmp[i+1] << 8));
        uint16_t u = (uint16_t)(s + 32768);
        uint16_t s10 = (uint16_t)(u >> 6);
        rbWrite(s10);
      }
    }
  }

  // Signal end and wait until playback stops
  gProducerDone = true;
  while (gPlayActive) {
    delay(1);
  }

  f.close();
  return true;
}

// --- Demo WAV: 440Hz sine, ~0.5s, 8-bit mono, 11025 Hz ---
// Header + small data table. Generated formulaically; tiny for demo.
// If you want to play real audio, convert to 8-bit mono PCM and embed or stream.
static const uint8_t demoWav[] = {
  // RIFF header (44 bytes)
  'R','I','F','F', 0,0,0,0, 'W','A','V','E', 'f','m','t',' ',
  16,0,0,0, 1,0, 1,0, 0x19,0x2B,0,0, 0x19,0x2B,0,0, 1,0, 8,0,
  'd','a','t','a', 0,0,0,0,
  // data will follow (we'll fill sizes at runtime before play)
  // We'll append generated samples below as constants for simplicity.
};

// We'll create the audio samples at runtime and play them, but we still keep a header
// buffer to demonstrate the WAV parsing path.

void setup() {
  pinMode(speakerPin, OUTPUT);
  // Configure high-frequency PWM for audio
  analogWriteFreq(PWM_FREQ_HZ);
  analogWriteRange(PWM_RANGE); // 0..1023
  LittleFS.begin(); // mount if available (ignore failure silently)
  Serial.begin(115200);
  delay(100);
}

void loop() {
  // If a file exists, play it; prefer /guitar.wav then /voice.wav; else demo
  if (LittleFS.exists("/guitar.wav")) {
    if (Serial) Serial.println("Playing /guitar.wav from LittleFS...");
    (void)playWavFile("/guitar.wav");
    delay(300);
    return;
  } else if (LittleFS.exists("/voice.wav")) {
    if (Serial) Serial.println("Playing /voice.wav from LittleFS...");
    (void)playWavFile("/voice.wav");
    delay(300);
    return;
  }

  // Play a 440Hz sine, then a 440Hz saw, each for ~0.5s at 22050 Hz
  const uint32_t sampleRate = 22050;
  const float durationSec = 0.5f;
  const float freq = 440.0f;
  const size_t totalSamples = (size_t)(sampleRate * durationSec);

  // Use a modest chunk size to limit RAM while maintaining smooth playback
  const size_t maxSamples = 2048;
  const size_t headerSize = 44;
  static uint8_t wavBuf[44 + maxSamples];

  // Prepare a header template we can patch per-chunk
  uint8_t wavHdr[headerSize];
  memcpy(wavHdr, demoWav, headerSize);
  // Patch sampleRate and byteRate (byteRate == sampleRate * channels * bytesPerSample)
  wavHdr[24] = (uint8_t)(sampleRate & 0xFF);
  wavHdr[25] = (uint8_t)((sampleRate >> 8) & 0xFF);
  wavHdr[26] = (uint8_t)((sampleRate >> 16) & 0xFF);
  wavHdr[27] = (uint8_t)((sampleRate >> 24) & 0xFF);
  wavHdr[28] = wavHdr[24];
  wavHdr[29] = wavHdr[25];
  wavHdr[30] = wavHdr[26];
  wavHdr[31] = wavHdr[27];

  auto patchSizes = [&](uint32_t dataSize){
    uint32_t riffSize = 36 + dataSize;
    wavHdr[4]  = (uint8_t)(riffSize & 0xFF);
    wavHdr[5]  = (uint8_t)((riffSize >> 8) & 0xFF);
    wavHdr[6]  = (uint8_t)((riffSize >> 16) & 0xFF);
    wavHdr[7]  = (uint8_t)((riffSize >> 24) & 0xFF);
    wavHdr[40] = (uint8_t)(dataSize & 0xFF);
    wavHdr[41] = (uint8_t)((dataSize >> 8) & 0xFF);
    wavHdr[42] = (uint8_t)((dataSize >> 16) & 0xFF);
    wavHdr[43] = (uint8_t)((dataSize >> 24) & 0xFF);
  };

  // Helper to fill and play a waveform defined by a lambda producing [-1,1]
  auto playWave = [&](auto sampleFn){
    size_t pos = 0;
    while (pos < totalSamples) {
      size_t chunk = (totalSamples - pos) < maxSamples ? (totalSamples - pos) : maxSamples;
      uint32_t dataSize = (uint32_t)chunk;
      patchSizes(dataSize);
      memcpy(wavBuf, wavHdr, headerSize);
      for (size_t i = 0; i < chunk; ++i) {
        float t = (float)(pos + i) / (float)sampleRate;
        float s = sampleFn(t); // -1..1
        uint8_t pcm = (uint8_t)((s * 0.45f + 0.5f) * 255.0f);
        wavBuf[44 + i] = pcm;
      }
      (void)playWav(wavBuf, headerSize + chunk);
      pos += chunk;
    }
  };

  // 1) Sine wave
  playWave([&](float t){
    return sinf(2.0f * 3.14159265f * freq * t);
  });

  delay(100);

  // 2) Sawtooth wave: value ramps from -1 to +1 each period
  playWave([&](float t){
    float cyc = freq * t;            // cycles elapsed
    float frac = cyc - floorf(cyc);  // 0..1
    return (2.0f * frac) - 1.0f;     // -1..1
  });

  delay(200); // pause, then repeat
}
