#pragma once
#include "dht.h"
float readDHTTemperature();
float readDHTHumidity();
void initDHT();
#include <DHT.h>

DHT dht(2, DHT11); // Initialize DHT sensor on pin 2

void initDHT() {
    dht.begin();
}

float readDHTTemperature() {
    return dht.readTemperature();
}

float readDHTHumidity() {
    return dht.readHumidity();
}
