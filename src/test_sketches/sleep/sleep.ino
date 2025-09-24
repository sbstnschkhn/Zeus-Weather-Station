// Raspberry Pi Pico / Pico 2 W sleep library
// - Provides enterSleep() and wakeUp() functions for easy integration
// - Supports both timer-based and GPIO-based wake events
// - Uses Pico SDK sleep API with conservative clock gating

#include <Arduino.h>

extern "C" {
#include "hardware/clocks.h"
#include "hardware/irq.h"
#include "hardware/sync.h"
#include "pico/time.h"
}

// Default configurations
static const uint32_t DEFAULT_ACTIVE_MS = 5000;
static const uint32_t DEFAULT_SLEEP_MS  = 5000;
static const uint8_t  DEFAULT_WAKE_PIN  = 0;

#ifndef LED_BUILTIN
#define LED_BUILTIN 25
#endif

// Sleep state variables
static volatile bool g_wakeup_flag = false;
static volatile bool g_gpio_wake = false;
static alarm_id_t g_sleep_alarm = -1;
static uint8_t g_current_wake_pin = DEFAULT_WAKE_PIN;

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

// Initialize sleep functionality
void initializeSleep(uint8_t wake_pin = DEFAULT_WAKE_PIN) {
  g_current_wake_pin = wake_pin;
  pinMode(g_current_wake_pin, INPUT_PULLUP);
  g_wakeup_flag = false;
  g_gpio_wake = false;
  g_sleep_alarm = -1;
}

// Enter sleep mode for specified duration (ms) with optional GPIO wake
// Returns the wake reason: 'T' for timer, 'G' for GPIO, 'U' for unknown
char enterSleep(uint32_t sleep_duration_ms, bool enable_gpio_wake = true) {
  Serial.println("Entering RP2350 SLEEP state...");
  Serial.print("Sleep duration: ");
  Serial.print(sleep_duration_ms);
  Serial.println("ms");
  
  if (enable_gpio_wake) {
    Serial.print("GPIO wake enabled on pin ");
    Serial.println(g_current_wake_pin);
  }
  
  // Flush serial before sleep
  delay(100);
  
  // Reset flags
  g_wakeup_flag = false;
  g_gpio_wake = false;
  
  // Set up GPIO wake interrupt if enabled
  if (enable_gpio_wake) {
    pinMode(g_current_wake_pin, INPUT_PULLUP);
    attachInterrupt(digitalPinToInterrupt(g_current_wake_pin), gpio_wake_isr, FALLING);
  }
  
  // Set up timer alarm to wake us
  g_sleep_alarm = add_alarm_in_ms(sleep_duration_ms, wakeup_callback, nullptr, true);
  
  Serial.println("Entering WFI loop...");
  delay(10);
  
  // Simple WFI loop - let RP2350 handle SLEEP state automatically
  while (!g_wakeup_flag) {
    __asm__ volatile ("wfi");
  }
  
  // Cleanup
  if (enable_gpio_wake) {
    detachInterrupt(digitalPinToInterrupt(g_current_wake_pin));
  }
  
  // Cancel alarm if it hasn't fired yet
  if (g_sleep_alarm >= 0) {
    cancel_alarm(g_sleep_alarm);
    g_sleep_alarm = -1;
  }
  
  // Small delay for stability
  delay(10);
  
  // Determine and return wake reason
  if (g_gpio_wake) {
    Serial.println("Woke up from GPIO interrupt!");
    return 'G';
  } else if (g_wakeup_flag) {
    Serial.println("Woke up from timer interrupt!");
    return 'T';
  } else {
    Serial.println("Woke up from unknown source");
    return 'U';
  }
}

// Wake up from sleep (can be called from external interrupt or other context)
void wakeUp() {
  g_wakeup_flag = true;
  
  // Cancel any active alarm
  if (g_sleep_alarm >= 0) {
    cancel_alarm(g_sleep_alarm);
    g_sleep_alarm = -1;
  }
  
  Serial.println("Manual wake-up triggered!");
}

// Check if the device is currently sleeping
bool isSleeping() {
  return (g_sleep_alarm >= 0);
}

// Get the current wake pin
uint8_t getWakePin() {
  return g_current_wake_pin;
}

// Set a new wake pin (will take effect on next sleep cycle)
void setWakePin(uint8_t new_wake_pin) {
  g_current_wake_pin = new_wake_pin;
  pinMode(g_current_wake_pin, INPUT_PULLUP);
}

/*
 * Usage Examples:
 * 
 * Basic usage:
 *   initializeSleep();  // Use default wake pin (0)
 *   char reason = enterSleep(5000);  // Sleep for 5 seconds with GPIO wake enabled
 *   
 * Custom wake pin:
 *   initializeSleep(2);  // Use GPIO pin 2 for wake
 *   char reason = enterSleep(10000, true);  // Sleep for 10s with GPIO wake
 *   
 * Timer-only sleep:
 *   char reason = enterSleep(3000, false);  // Sleep for 3s, no GPIO wake
 *   
 * Manual wake from another function:
 *   wakeUp();  // Force wake from any context
 *   
 * Check sleep status:
 *   if (isSleeping()) {
 *     Serial.println("Device is currently sleeping");
 *   }
 */

void setup() {
	pinMode(LED_BUILTIN, OUTPUT);
	digitalWrite(LED_BUILTIN, LOW);

	Serial.begin(115200);
	delay(2000); // give USB time to enumerate
	Serial.println("Pico RP2350 SLEEP library demo");
	Serial.println("Connect button between GPIO0 and GND for manual wake");
	
	// Initialize sleep functionality with default wake pin
	initializeSleep(DEFAULT_WAKE_PIN);
}

void loop() {
  // Awake phase
  Serial.println("Awake: doing work for 5s...");
  digitalWrite(LED_BUILTIN, HIGH);
  delay(DEFAULT_ACTIVE_MS);

  // Sleep phase - use the new sleep function
  digitalWrite(LED_BUILTIN, LOW);
  delay(100); // small grace for Serial to flush
  
  char wake_reason = enterSleep(DEFAULT_SLEEP_MS, true);
  
  // You can now handle different wake reasons if needed
  switch(wake_reason) {
    case 'T':
      Serial.println("Continuing after timer wake...");
      break;
    case 'G':
      Serial.println("Continuing after GPIO wake...");
      break;
    default:
      Serial.println("Continuing after unknown wake...");
      break;
  }
}
