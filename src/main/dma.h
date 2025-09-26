#pragma once

#include <Arduino.h>
#include "hardware/adc.h"
#include "hardware/dma.h"
#include "pico/time.h"
#include "ThingSpeak.h"


#define PIN_ADC0               26
#define ADC_CHANNEL            0

#define SAMPLES_PER_BURST      10
#define BURSTS_PER_MINUTE      10
#define TOTAL_SAMPLES          (SAMPLES_PER_BURST * BURSTS_PER_MINUTE)
#define BURST_INTERVAL_MS      6000

// Thermistor constants (shared)
#define V_SUPPLY               3.3
#define RESISTOR                10000.0
#define T0_K                   (273.15 + 25.0)
#define BETA                   3950.0

// Sample buffer
extern uint16_t allSamples[TOTAL_SAMPLES];

// DMA
void dmaSetup();
void startMinuteCycle();
bool minuteReady();
bool burstActive();
void stopSampling();

// Provided by thermometer.cpp
float processMinute();
double rawToTempC(uint16_t raw12);
