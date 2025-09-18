#include "mock_arduino.h"
#include "thingspeak/dht.h"
#include "fakes/fake_dht.h"
#include <iostream>

using namespace std;

static void dht_fake_returns_configured_values() {
  cout << "[dht] test start" << endl;

  fakeDHTSet(22.5f, 55.0f);
  float t = readDHTTemperature();
  float h = readDHTHumidity();
  cout << "DHT temp=" << t << " °C, hum=" << h << " %" << endl;

  fakeDHTSet(28.0f, 35.5f);
  t = readDHTTemperature();
  h = readDHTHumidity();
  cout << "DHT temp=" << t << " °C, hum=" << h << " %" << endl;

  cout << "[dht] test end" << endl;
}

void run_dht_tests() {
  dht_fake_returns_configured_values();
}

