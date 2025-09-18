#include <Arduino.h>
#include <DHT.h>
#include "dht.h"

static DHT dht(DHT_PIN, DHT_TYPE);

void initDHT() {
    static bool initialized = false;
    if (initialized) return;
    dht.begin();
    initialized = true;
}

float readDHTTemperature() {
    return dht.readTemperature();
}

float readDHTHumidity() {
    return dht.readHumidity();
}
w
