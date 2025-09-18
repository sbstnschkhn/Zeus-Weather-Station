#include "mock_arduino.h"
#include <iostream>
#include <thread>

using namespace std;

static void millis_test() {
  unsigned long start = millis();
  cout << "millis() test start: " << start << endl;
  while (millis() - start < 1000UL) {
    cout << millis() << endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
  }
  unsigned long end = millis();
  cout << "End of test - duration: " << (end - start) << "ms" << endl;
}

static void delay_test() {
  unsigned long start = millis();
  cout << "delay() test start: " << start << endl;
  for (int i = 0; i < 8; ++i) {
    cout << millis() << endl;
    delay(125);
  }
  unsigned long end = millis();
  cout << "End of test - duration: " << (end - start) << "ms" << endl;
}

void run_time_tests() {
  millis_test();
  delay_test();
}

