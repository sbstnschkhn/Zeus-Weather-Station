#include <Wire.h>
#include "lcd.hpp"


void setup() {
  lcd::init(6, 7);
  lcd::setBacklight(true);
}

uint8_t i = 0;

void loop() {
  i+=1;

  lcd::displayTemperatureHumidity((float) i * 1.23, (float) i * 0.32);

  delay(500);
}