#include "led_control.h"

void led_on(int pin) {
    digitalWrite(pin, HIGH);
}

void led_off(int pin) {
    digitalWrite(pin, LOW);
}

void led_blink(int pin, unsigned long delay_ms) {
    led_on(pin);
    delay(delay_ms);
    led_off(pin);
    delay(delay_ms);
}