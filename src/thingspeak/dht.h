#pragma once

// DHT wrapper API for this project
// Configure the pin and sensor type here or via build flags.
#ifndef DHT_PIN
#define DHT_PIN 2
#endif

#ifndef DHT_TYPE
#define DHT_TYPE DHT11
#endif

// Initialize the sensor (call once in setup)
void initDHT();

// Read temperature in Celsius. May return NAN on failure.
float readDHTTemperature();

// Read relative humidity in percent. May return NAN on failure.
float readDHTHumidity();
