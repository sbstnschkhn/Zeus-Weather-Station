#ifndef FORECAST_TEST_HPP
#define FORECAST_TEST_HPP

// Test version of forecast.hpp with mocked dependencies
#ifdef UNIT_TEST
    #include "mock_arduino.h"
    #include "mock_wifi.h"
    #include "mock_http.h"
    #include "mock_json.h"
    #include "mock_lcd.h"
    #include "fake_ntp.h"
    
    // Redefine Arduino types to use our mocks
    #define Arduino_JSON_h
    #define WiFi_h
    #define HTTPClient_h
    #define NTPClient_h
    #define WIFI_H
    #define _WIFI_UDP_H_
#endif

// Now include the actual forecast header
#ifndef FORECAST_HPP_INCLUDED
#define FORECAST_HPP_INCLUDED

// Copy the forecast namespace content here to avoid include issues
namespace forecast {

namespace detail {
  // Function declarations
  String makeGETRequest(String url);
  void getTime(unsigned &hour, unsigned &minute);
  const char* wmoCodeLookup(uint8_t code);
  
  // Small helpers to safely extract values from JSONVar without unsafe casts
  static inline String jsonGetString(const JSONVar &v, const String &fallback = "") {
    String t = JSON::typeOf(v);
    if (t == String("string")) return String((const char*)v);
    if (t == String("number")) return String((double)v);
    return fallback;
  }

  static inline int jsonGetInt(const JSONVar &v, int fallback = 0) {
    String t = JSON::typeOf(v);
    if (t == String("number")) return (int)(double)v;
    if (t == String("string")) {
      String str = String((const char*)v);
      if (str.length() > 0) {
        try {
          return str.toInt();
        } catch (...) {
          return fallback;
        }
      }
    }
    return fallback;
  }

  static inline float jsonGetFloat(const JSONVar &v, float fallback = 0.0f) {
    String t = JSON::typeOf(v);
    if (t == String("number")) return (float)(double)v;
    if (t == String("string")) {
      String str = String((const char*)v);
      if (str.length() > 0) {
        try {
          return str.toFloat();
        } catch (...) {
          return fallback;
        }
      }
    }
    return fallback;
  }

  extern const char celsiusChars[2];
  extern char buf[32];
}

struct ForecastDay {
  String date;
  String sunrise, sundown;
  float tempMin;
  float tempMax;
  int weatherCode;

  void serialPrint() const {
    Serial.printf("%s | min: %fC, max %fC, rise: %s, set: %s, code: %d\n",
            date.c_str(), tempMin, tempMax, sunrise.c_str(), sundown.c_str(), weatherCode);
  }

  void displayWeatherName() const {
    lcd::clear();
    lcd::printStringCentered(date, 0);
    lcd::setCursor(0, 1);
    lcd::printStringCentered(String(detail::wmoCodeLookup(weatherCode)), 1);
  }

  void displayLoHi() const {
    lcd::clear();
    lcd::printStringCentered(date, 0);
    lcd::setCursor(0, 1);
    std::snprintf(detail::buf, 32, "%.1f/%.1f", tempMax, tempMin);
    lcd::print(detail::buf);
    lcd::print(detail::celsiusChars);
  }

  void displaySuntime() const {
    lcd::clear();
    std::snprintf(detail::buf, 32, "Sun  %s-%s", sunrise.c_str(), sundown.c_str());
    lcd::printStringCentered(date, 0);
    lcd::setCursor(0, 1);
    lcd::print(String(detail::buf));
  }
};

struct DailyForecast {
  ForecastDay days[5];

  void serialPrint() const {
    for (const auto& day : days) {
      day.serialPrint();
    }
  }

  void update() {
    static const String dailyForecastUrl =
      "http://api.open-meteo.com/v1/forecast?latitude=51.3396&longitude=12.3713&daily=temperature_2m_max,temperature_2m_min,weather_code,sunrise,sunset&models=icon_seamless&timezone=Europe%2FBerlin&forecast_days=5";
    String jsonString = detail::makeGETRequest(dailyForecastUrl);
    JSONVar json = JSON::parse(jsonString);

    JSONVar daily = json["daily"];
    JSONVar times = daily["time"];
    JSONVar tempMax = daily["temperature_2m_max"];
    JSONVar tempMin = daily["temperature_2m_min"];
    JSONVar weatherCode = daily["weather_code"];
    JSONVar sunrise = daily["sunrise"];
    JSONVar sunset = daily["sunset"];

    int n = times.length();
    if (n > 5) n = 5;
    for (int i = 0; i < n; i++) {
      String dateStr = detail::jsonGetString(times[i]);
      days[i].date = dateStr;
      days[i].tempMax = detail::jsonGetFloat(tempMax[i]);
      days[i].tempMin = detail::jsonGetFloat(tempMin[i]);
      days[i].weatherCode = detail::jsonGetInt(weatherCode[i]);
      days[i].sunrise = detail::jsonGetString(sunrise[i]).substring(11);
      days[i].sundown = detail::jsonGetString(sunset[i]).substring(11);
    }
  }
};

struct ForecastHour {
  unsigned hour;
  int weatherCode;
  float temperatureCelsius;

  void serialPrint() const {
    Serial.printf("%2u | temp: %f | %s", hour, temperatureCelsius, detail::wmoCodeLookup(weatherCode));
  }

  void display() const {
    using namespace detail;
    lcd::clear();
    lcd::setCursor(0, 0);
    std::snprintf(buf, 32, "%02u:00", hour);
    lcd::print(buf);
    lcd::setCursor(9, 0);
    std::snprintf(buf, 32, "% 5.1f", temperatureCelsius);
    lcd::print(buf);
    lcd::print(celsiusChars);
    lcd::setCursor(0, 1);
    lcd::printStringCentered(String(detail::wmoCodeLookup(weatherCode)), 1);
  }
};

struct HourlyForecast {
  ForecastHour hours[24];

  void update() {
    using namespace detail;
    static const String hourlyForecastUrl = "http://api.open-meteo.com/v1/forecast?latitude=51.3396&longitude=12.3713&hourly=temperature_2m,weather_code&models=icon_seamless&timezone=Europe%2FBerlin&forecast_days=1";
    String jsonString = makeGETRequest(hourlyForecastUrl);
    JSONVar json = JSON::parse(jsonString);
    JSONVar hourly = json["hourly"];
    JSONVar temperature = hourly["temperature_2m"];
    JSONVar weatherCode = hourly["weather_code"];

    for (unsigned i = 0; i < 24; i++) {
      hours[i].temperatureCelsius = jsonGetFloat(temperature[i]);
      hours[i].weatherCode = jsonGetInt(weatherCode[i]);
      hours[i].hour = i;
    }
  }

  void serialPrint() const {
    for (int i = 0; i < 24; i++) {
      hours[i].serialPrint();
      Serial.println();
    }
  }
};

} // namespace forecast

#endif // FORECAST_HPP_INCLUDED

#endif // FORECAST_TEST_HPP