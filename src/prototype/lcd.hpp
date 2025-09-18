#ifndef LCD_HPP_INCLUDED
#define LCD_HPP_INCLUDED

#include <string>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <cstdio>
#include "forecast.hpp"

namespace lcd {
  LiquidCrystal_I2C lcd(0x27, 16, 2);
  // Temp buffer to write formatted strings to
  static char buf[32];
  // degrees celsius string
  static const char celsiusChars[2] = { 223, 'C' }; // code 223 roughly looks like the degree symbol, for some reason

  void init(uint8_t sdaPin, uint8_t sclPin) {
    Wire.setSDA(sdaPin);   // Pico W default SDA
    Wire.setSCL(sclPin);   // Pico W default SCL
    Wire.begin();
    lcd.backlight();
    lcd.init();        // initialize LCD
  }

  void clear() {
    lcd.clear();
  }

  template<class... ArgTypes>
  void print(ArgTypes... args) {
    lcd.print(args...);
  }

  void setCursor(uint8_t x, uint8_t y) {
    lcd.setCursor(x, y);
  }

  void setBacklight(bool on) {
    if (on) {
      lcd.backlight();
    } else {
      lcd.noBacklight();
    }
  }

  void displayTemperatureHumidity(float temperature_celsius, float humidity) {
    clear();
    lcd.setCursor(3, 0);
    lcd.print(celsiusChars);
    lcd.setCursor(1, 1);
    std::snprintf(buf, 32, "% 05.1f", temperature_celsius);
    lcd.print(buf);

    lcd.setCursor(11, 0);
    lcd.print("%H");
    lcd.setCursor(10, 1);
    std::snprintf(buf, 32, "%04.1f", humidity);
    lcd.print(buf);
  }

  void displayForecastEntry(const ForecastEntry& forecast) {
    clear();
    lcd.setCursor(3, 0);
    lcd.print(forecast.date);
    lcd.setCursor(0, 1);
    std::snprintf(buf, 32, "% 05.1f", forecast.tempMax);
    lcd.print(buf);
    lcd.print(" - ");
    std::snprintf(buf, 32, "% 05.1f", forecast.tempMin);
    lcd.print(buf);
    lcd.print(celsiusChars);
  }

  void displayString(String str) {
    clear();
    int newlineIndex = str.indexOf('\n');
    if (newlineIndex != -1) {
      lcd.setCursor(0, 0);
      lcd.print(str.substring(0, newlineIndex));
      lcd.setCursor(0, 1);
      lcd.print(str.substring(newlineIndex + 1));
    } else {
      lcd.setCursor(0, 0);
      lcd.print(str);
    }
  }
}

#endif