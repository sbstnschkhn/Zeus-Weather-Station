#include "mock_arduino.h"
#include "thingspeak/thermometer.h"
#include <iostream>

using namespace std;

static void thermometer_givenAnalogReads_producesTemperatures() {
  cout << "[thermometer] test start" << endl;

  int samples[] = {100, 512, 900};
  for (int v : samples) {
    mockSetAnalogReadValue(v);
    float c = readThermometer();
    cout << "analogRead=" << v << " => " << c << " °C" << endl;
    if (!(c == c)) { // NaN check
      cout << "ERROR: readThermometer returned NaN" << endl;
    }
  }
  cout << "[thermometer] test end" << endl;
}

void run_thermometer_tests() {
  thermometer_givenAnalogReads_producesTemperatures();
}

