#include "mock_arduino.h"
#include <atomic>
#include <chrono>
#include <thread>

using steady_clock_t = std::chrono::steady_clock;

static steady_clock_t::time_point g_start;
static std::atomic<int> g_analog{512};

MockSerial Serial;
MockWire Wire;
MockSPI SPI;
MockWiFi WiFi;

void initialize_mock_arduino() {
  g_start = steady_clock_t::now();
  g_analog = 512;
}

unsigned long millis() {
  auto d = std::chrono::duration_cast<std::chrono::milliseconds>(steady_clock_t::now() - g_start);
  return static_cast<unsigned long>(d.count());
}

unsigned long micros() {
  auto d = std::chrono::duration_cast<std::chrono::microseconds>(steady_clock_t::now() - g_start);
  return static_cast<unsigned long>(d.count());
}

void delay(unsigned long ms) {
  std::this_thread::sleep_for(std::chrono::milliseconds(ms));
}

void delayMicroseconds(unsigned int us) {
  std::this_thread::sleep_for(std::chrono::microseconds(us));
}

void pinMode(int, int) {}
int digitalRead(int) { return LOW; }
void digitalWrite(int, int) {}
int analogRead(int) { return g_analog.load(); }

void mockSetAnalogReadValue(int value) { g_analog.store(value); }

