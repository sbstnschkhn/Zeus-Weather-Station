#include "mocks/mock_arduino.h"

// Declarations from tests
void run_time_tests();
void run_thermometer_tests();
void run_dht_tests();

int main(int, char**) {
  initialize_mock_arduino();
  run_time_tests();
  run_thermometer_tests();
  run_dht_tests();
  return 0;
}

