#ifndef LCD_HPP_INCLUDED
#define LCD_HPP_INCLUDED

#include <string>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <cstdio>

namespace lcd {
  LiquidCrystal_I2C lcd(0x27, 16, 2);
  bool backlight = false;

  void init(uint8_t sdaPin, uint8_t sclPin) {
    Wire.setSDA(sdaPin);   // Pico W default SDA
    Wire.setSCL(sclPin);   // Pico W default SCL
    Wire.begin();
    lcd.init();        // initialize LCD
    lcd.noBacklight();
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
    static char buf[32];

    lcd.setCursor(3, 0);
    const char celsius_str[2] = { 223, 'C' }; // code 223 roughly looks like the degree symbol, for some reason
    lcd.print(celsius_str);
    lcd.setCursor(1, 1);
    std::snprintf(buf, 32, "% 05.1f", temperature_celsius);
    lcd.print(buf);

    lcd.setCursor(11, 0);
    lcd.print("H%");
    lcd.setCursor(10, 1);
    std::snprintf(buf, 32, "%04.1f", humidity);
    lcd.print(buf);
  }

  void clear() {
    lcd.clear();
  }
}

#endif