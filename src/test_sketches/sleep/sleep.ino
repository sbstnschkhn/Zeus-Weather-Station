// Raspberry Pi Pico / Pico 2 W timed sleep demo (Arduino)
// - Awake 5s, then sleep 5s, repeat
// - Uses Pico SDK sleep API; switches to ROSC before sleep to reduce power
// - Reinitializes USB Serial after wake (USB can drop during sleep)

#include <Arduino.h>

#if defined(ARDUINO_ARCH_RP2040)
extern "C" {
#include "hardware/clocks.h"
#include "pico/time.h"
}
#endif

// Adjustable durations (milliseconds)
static const uint32_t ACTIVE_MS = 5000;
static const uint32_t SLEEP_MS  = 5000;

#ifndef LED_BUILTIN
#define LED_BUILTIN 25
#endif

static void enterTimedSleep_ms(uint32_t ms) {
#if defined(ARDUINO_ARCH_RP2040)
	Serial.println("Underclocking and preparing timed low-power wait...");

	// Reduce system clock to lower power (e.g., 12 MHz). This is not dormant sleep
	// but significantly reduces consumption and is compatible with Arduino core headers.
	set_sys_clock_khz(12000, true);

	delay(50); // allow Serial buffer to flush

	// Reliable timed sleep in Arduino environment: block for ms while underclocked
	// (This is not deepest sleep, but significantly reduces power and is stable.)
	sleep_ms(ms);

	// Resume here after wake
	// Restore clocks to default ~125 MHz for normal operation
	set_sys_clock_khz(125000, true);

	// USB Serial might have dropped; reinit
	Serial.begin(9600);
	delay(10);
	Serial.println("Woke up from timed sleep");
#else
	// Fallback for non-RP2040 boards: just delay to simulate
	delay(ms);
#endif
}

void setup() {
	pinMode(LED_BUILTIN, OUTPUT);
	digitalWrite(LED_BUILTIN, LOW);

	Serial.begin(9600);
	delay(2000); // give USB time to enumerate
	Serial.println("Pico timed sleep demo: 5s awake, 5s sleep (loop)");
}

void loop() {
	// Awake phase
	Serial.println("Awake: doing work for 5s...");
	digitalWrite(LED_BUILTIN, HIGH);
	delay(ACTIVE_MS);

	// Sleep phase
	Serial.println("Sleeping for 5s...");
	digitalWrite(LED_BUILTIN, LOW);
	delay(100); // small grace for Serial to flush
	enterTimedSleep_ms(SLEEP_MS);
}

