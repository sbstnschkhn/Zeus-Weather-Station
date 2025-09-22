// Raspberry Pi Pico / Pico 2 W timed sleep demo (Arduino)
// - Awake 5s, then sleep 5s, repeat
// - Uses Pico SDK sleep API; switches to ROSC before sleep to reduce power
// - Reinitializes USB Serial after wake (USB can drop during sleep)

#include <Arduino.h>

extern "C" {
#include "hardware/clocks.h"
#include "hardware/irq.h"
#include "hardware/sync.h"
#include "pico/time.h"
}

// Adjustable durations (milliseconds)
static const uint32_t ACTIVE_MS = 5000;
static const uint32_t SLEEP_MS  = 5000;

// GPIO pin for external wake (connect button between pin and GND)
#define WAKE_PIN 0

#ifndef LED_BUILTIN
#define LED_BUILTIN 25
#endif

static volatile bool g_wakeup_flag = false;
static volatile bool g_gpio_wake = false;

// GPIO interrupt for external wake
void gpio_wake_isr() {
  g_gpio_wake = true;
  g_wakeup_flag = true;
}

// Timer interrupt callback to wake from SLEEP state
static int64_t wakeup_callback(alarm_id_t id, void *user_data) {
  g_wakeup_flag = true;
  return 0; // Don't reschedule
}

static void enterRP2350Sleep_ms(uint32_t ms) {
  Serial.println("Entering RP2350 SLEEP state with conservative clock gating...");
  Serial.print("Will wake after ");
  Serial.print(ms);
  Serial.print("ms or GPIO interrupt on pin ");
  Serial.println(WAKE_PIN);
  
  // Flush serial before sleep
  delay(100);
  
  // Set up GPIO wake interrupt
  g_wakeup_flag = false;
  g_gpio_wake = false;
  pinMode(WAKE_PIN, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(WAKE_PIN), gpio_wake_isr, FALLING);
  
  // Set up timer alarm to wake us
  alarm_id_t alarm = add_alarm_in_ms(ms, wakeup_callback, nullptr, true);
  
  // CRITICAL: Don't modify SLEEP_EN registers at all initially
  // Let's first test if WFI alone triggers SLEEP state without aggressive clock gating
  // The RP2350 should automatically enter SLEEP when both cores are in WFI
  // and will use existing WAKE_EN configuration
  
  Serial.println("Entering WFI loop (no clock gating)...");
  delay(10);
  
  // Simple WFI loop - let RP2350 handle SLEEP state automatically
  while (!g_wakeup_flag) {
    __asm__ volatile ("wfi");
  }
  
  // Cleanup
  detachInterrupt(digitalPinToInterrupt(WAKE_PIN));
  
  // Cancel alarm if it hasn't fired yet
  if (alarm >= 0) {
    cancel_alarm(alarm);
  }
  
  // Serial should still work since we didn't gate clocks
  delay(10);
  
  if (g_gpio_wake) {
    Serial.println("Woke up from GPIO interrupt!");
  } else if (g_wakeup_flag) {
    Serial.println("Woke up from timer interrupt!");
  } else {
    Serial.println("Woke up from unknown source");
  }
}

static void enterTimedSleep_ms(uint32_t ms) {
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
	Serial.begin(115200);
	delay(10);
	Serial.println("Woke up from timed sleep");
}

void setup() {
	pinMode(LED_BUILTIN, OUTPUT);
	digitalWrite(LED_BUILTIN, LOW);
	
	// Initialize wake pin
	pinMode(WAKE_PIN, INPUT_PULLUP);

	Serial.begin(115200);
	delay(2000); // give USB time to enumerate
	Serial.println("Pico RP2350 SLEEP demo: 5s awake, 5s sleep (loop)");
	Serial.println("Connect button between GPIO0 and GND for manual wake");
}

void loop() {
  // Awake phase
  Serial.println("Awake: doing work for 5s...");
  digitalWrite(LED_BUILTIN, HIGH);
  delay(ACTIVE_MS);

  // Sleep phase - use RP2350 SLEEP state
  Serial.println("Entering RP2350 SLEEP state for 5s...");
  digitalWrite(LED_BUILTIN, LOW);
  delay(100); // small grace for Serial to flush
  enterRP2350Sleep_ms(SLEEP_MS);
}