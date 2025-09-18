#include "fake_dht.h"
#include "thingspeak/dht.h"

static float g_temp = 25.0f;
static float g_hum = 50.0f;

void fakeDHTSet(float temperatureC, float humidityPct) {
  g_temp = temperatureC;
  g_hum = humidityPct;
}

// Override the production DHT functions for host tests
float readDHTTemperature() { return g_temp; }
float readDHTHumidity() { return g_hum; }
