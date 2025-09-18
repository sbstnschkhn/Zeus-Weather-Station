#pragma once

#ifndef UNIT_TEST
#include <Arduino.h>
#else
#include "mock_arduino.h"
#endif
#include <math.h>

#define PIN_ADC0   26

float readThermometer();
