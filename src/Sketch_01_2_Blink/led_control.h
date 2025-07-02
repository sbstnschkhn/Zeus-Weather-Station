#pragma once

#include <Arduino.h>

void led_on(int pin);
void led_off(int pin);
void led_blink(int pin, unsigned long delay_ms);