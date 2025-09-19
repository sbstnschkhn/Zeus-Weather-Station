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

  void init() {
    Wire.setSDA(4);   // Pico W default SDA
    Wire.setSCL(5);   // Pico W default SCL
    Wire.begin();
    lcd.noBacklight();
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
    lcd.print("H%");
    lcd.setCursor(10, 1);
    std::snprintf(buf, 32, "%04.1f", humidity);
    lcd.print(buf);
  }

  void displayForecastDayWeather(const ForecastDay& forecast) {
    clear();
    lcd.setCursor(3, 0);
    lcd.print(forecast.date);
    lcd.setCursor(0, 1);
    lcd.print(wmoCodeLookup(forecast.weatherCode));
  }

  void displayForecastDayLoHi(const ForecastDay& forecast) {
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

  void displayForecastDaySuntime(const ForecastDay& day) {
    clear();
    lcd.setCursor(2, 0);
    lcd.print("Rise");
    lcd.setCursor(10, 0);
    lcd.print("Down");
    lcd.setCursor(2, 1);
    lcd.print(day.sunrise);
    lcd.setCursor(10, 1);
    lcd.print(day.sundown);
  }

  void displayForecastHour(const ForecastHour& hour) {
    clear();
    lcd.setCursor(0, 0);
    std::snprintf(buf, 32, "%02u:00", hour.hour);
    lcd.print(buf);
    lcd.setCursor(7, 0);
    lcd.print(wmoCodeLookup(hour.weatherCode));
    lcd.setCursor(3, 1);
    std::snprintf(buf, 32, "% 5.1f", hour.temperatureCelsius);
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