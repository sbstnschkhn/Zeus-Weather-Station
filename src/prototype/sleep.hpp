#ifndef SLEEP_HPP
#define SLEEP_HPP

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

class SleepManager {
private:
    // Default configurations
    static const uint8_t DEFAULT_WAKE_PIN = 0;
    
    // Sleep state variables
    volatile bool wakeup_flag = false;
    volatile bool gpio_wake = false;
    alarm_id_t sleep_alarm = -1;
    uint8_t current_wake_pin = DEFAULT_WAKE_PIN;
    bool initialized = false;
    
    // GPIO interrupt for external wake
    static SleepManager* instance;
    static void gpio_wake_isr() {
        if (instance) {
            instance->gpio_wake = true;
            instance->wakeup_flag = true;
        }
    }
    
    // Timer interrupt callback to wake from SLEEP state
    static int64_t wakeup_callback(alarm_id_t id, void *user_data) {
        if (instance) {
            instance->wakeup_flag = true;
        }
        return 0; // Don't reschedule
    }

public:
    SleepManager() {
        instance = this;
    }
    
    // Initialize sleep functionality
    void initialize(uint8_t wake_pin = DEFAULT_WAKE_PIN) {
        current_wake_pin = wake_pin;
        pinMode(current_wake_pin, INPUT_PULLUP);
        wakeup_flag = false;
        gpio_wake = false;
        sleep_alarm = -1;
        initialized = true;
    }
    
    // Enter sleep mode for specified duration (ms) with optional GPIO wake
    // Returns the wake reason: 'T' for timer, 'G' for GPIO, 'U' for unknown
    char enterSleep(uint32_t sleep_duration_ms, bool enable_gpio_wake = true) {
        if (!initialized) {
            Serial.println("Error: Sleep manager not initialized!");
            return 'U';
        }
        
        Serial.println("Entering RP2350 SLEEP state...");
        Serial.print("Sleep duration: ");
        Serial.print(sleep_duration_ms);
        Serial.println("ms");
        
        if (enable_gpio_wake) {
            Serial.print("GPIO wake enabled on pin ");
            Serial.println(current_wake_pin);
        }
        
        // Flush serial before sleep
        delay(100);
        
        // Reset flags
        wakeup_flag = false;
        gpio_wake = false;
        
        // Set up GPIO wake interrupt if enabled
        if (enable_gpio_wake) {
            pinMode(current_wake_pin, INPUT_PULLUP);
            attachInterrupt(digitalPinToInterrupt(current_wake_pin), gpio_wake_isr, FALLING);
        }
        
        // Set up timer alarm to wake us
        sleep_alarm = add_alarm_in_ms(sleep_duration_ms, wakeup_callback, nullptr, true);
        
        Serial.println("Entering WFI loop...");
        delay(10);
        
        // Simple WFI loop - let RP2350 handle SLEEP state automatically
        while (!wakeup_flag) {
            __asm__ volatile ("wfi");
        }
        
        // Cleanup
        if (enable_gpio_wake) {
            detachInterrupt(digitalPinToInterrupt(current_wake_pin));
        }
        
        // Cancel alarm if it hasn't fired yet
        if (sleep_alarm >= 0) {
            cancel_alarm(sleep_alarm);
            sleep_alarm = -1;
        }
        
        // Small delay for stability
        delay(10);
        
        // Determine and return wake reason
        if (gpio_wake) {
            Serial.println("Woke up from GPIO interrupt!");
            return 'G';
        } else if (wakeup_flag) {
            Serial.println("Woke up from timer interrupt!");
            return 'T';
        } else {
            Serial.println("Woke up from unknown source");
            return 'U';
        }
    }
    
    // Wake up from sleep (can be called from external interrupt or other context)
    void wakeUp() {
        wakeup_flag = true;
        
        // Cancel any active alarm
        if (sleep_alarm >= 0) {
            cancel_alarm(sleep_alarm);
            sleep_alarm = -1;
        }
        
        Serial.println("Manual wake-up triggered!");
    }
    
    // Check if the device is currently sleeping
    bool isSleeping() {
        return (sleep_alarm >= 0);
    }
    
    // Get the current wake pin
    uint8_t getWakePin() {
        return current_wake_pin;
    }
    
    // Set a new wake pin (will take effect on next sleep cycle)
    void setWakePin(uint8_t new_wake_pin) {
        current_wake_pin = new_wake_pin;
        pinMode(current_wake_pin, INPUT_PULLUP);
    }
    
    // Check if sleep manager is initialized
    bool isInitialized() {
        return initialized;
    }
};

// Static member definition
SleepManager* SleepManager::instance = nullptr;

// Global instance for easy access (optional - you can also create your own instance)
extern SleepManager sleepManager;

/*
 * Usage Examples:
 * 
 * Include in your main file:
 *   #include "sleep.hpp"
 * 
 * In setup():
 *   sleepManager.initialize();  // Use default wake pin (0)
 *   // or
 *   sleepManager.initialize(2);  // Use GPIO pin 2 for wake
 * 
 * Basic sleep:
 *   char reason = sleepManager.enterSleep(5000);  // Sleep for 5 seconds
 * 
 * Custom sleep options:
 *   char reason = sleepManager.enterSleep(10000, true);   // 10s with GPIO wake
 *   char reason = sleepManager.enterSleep(3000, false);   // 3s timer only
 * 
 * Manual wake from interrupt:
 *   sleepManager.wakeUp();  // Force wake from any context
 * 
 * Check sleep status:
 *   if (sleepManager.isSleeping()) {
 *     Serial.println("Device is sleeping");
 *   }
 * 
 * Handle wake reasons:
 *   char wake_reason = sleepManager.enterSleep(5000);
 *   switch(wake_reason) {
 *     case 'T': // Timer wake
 *       handleTimerWake();
 *       break;
 *     case 'G': // GPIO wake
 *       handleButtonPress();
 *       break;
 *     default:
 *       handleUnknownWake();
 *       break;
 *   }
 */

#endif // SLEEP_HPP