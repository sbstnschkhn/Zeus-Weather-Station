#ifndef FORECAST_HPP_INCLUDED
#define FORECAST_HPP_INCLUDED

// Example: HTTP GET request using Arduino HTTPClient
#include <WiFi.h>
#include <HTTPClient.h>
#include <Arduino_JSON.h>
#include <WiFiUdp.h>
#include <NTPClient.h>

#include "lcd.hpp"

namespace forecast {

namespace detail {
  // Small helpers to safely extract values from JSONVar without unsafe casts
  static inline String jsonGetString(const JSONVar &v, const String &fallback = "") {
    String t = JSON.typeof(v);
    if (t == String("string")) return String((const char*)v);
    if (t == String("number")) return String((double)v);
    return fallback;
  }

  static inline int jsonGetInt(const JSONVar &v, int fallback = 0) {
    String t = JSON.typeof(v);
    if (t == String("number")) return (int)(double)v; // JSON numbers are doubles internally
    if (t == String("string")) return String((const char*)v).toInt();
    return fallback;
  }

  static inline float jsonGetFloat(const JSONVar &v, float fallback = 0.0f) {
    String t = JSON.typeof(v);
    if (t == String("number")) return (float)(double)v;
    if (t == String("string")) return String((const char*)v).toFloat();
    return fallback;
  }

  String makeGETRequest(String url) {
    HTTPClient http;
    http.begin(url);
    int httpCode = http.GET();
    if (httpCode > 0) {
      String payload = http.getString();
      return payload;
    } else {
      return "HTTP Request failed: " + httpCode;
    }
    http.end();
  }

  void getTime(unsigned &hour, unsigned &minute) {
    static WiFiUDP ntpUDP;
    static NTPClient timeClient(ntpUDP, "pool.ntp.org", 7200, 60000); // GMT+2 (7200 seconds offset), update every 60 seconds
    static bool ntpInitialized = false;
    
    if (!ntpInitialized) {
      timeClient.begin();
      ntpInitialized = true;
    }
    
    if (timeClient.update()) {
      hour = timeClient.getHours();
      minute = timeClient.getMinutes();
    }
    // If update fails, hour and minute remain unchanged (previous values)
  }

  const char* wmoCodeLookup(uint8_t code) {
    switch (code) {
      case 0:  return "Sunny";
      case 1:  return "Mainly Sunny";
      case 2:  return "Partly Cloudy";
      case 3:  return "Cloudy";
      case 45: return "Foggy";
      case 48: return "Rime Fog";
      case 51: return "Light Drizzle";
      case 53: return "Drizzle";
      case 55: return "Heavy Drizzle";
      case 56: return "Light Freezing Drizzle";
      case 57: return "Freezing Drizzle";
      case 61: return "Light Rain";
      case 63: return "Rain";
      case 65: return "Heavy Rain";
      case 66: return "Light Freezing Rain";
      case 67: return "Freezing Rain";
      case 71: return "Light Snow";
      case 73: return "Snow";
      case 75: return "Heavy Snow";
      case 77: return "Snow Grains";
      case 80: return "Light Showers";
      case 81: return "Showers";
      case 82: return "Heavy Showers";
      case 85: return "Light Snow Showers";
      case 86: return "Snow Showers";
      case 95: return "Thunderstorm";
      case 96: return "Light Thunderstorms With Hail";
      case 99: return "Thunderstorm With Hail";
      default: return "--------";
    }
  }

  // degrees celsius string
  static const char celsiusChars[2] = { 223, 'C' }; // code 223 roughly looks like the degree symbol, for some reason
  static char buf[32];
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

  void displayWeatherName() {
    lcd::clear();
    lcd::setCursor(3, 0);
    lcd::print(date);
    lcd::setCursor(0, 1);
    lcd::print(detail::wmoCodeLookup(weatherCode));
  }

  void displayLoHi() {
    lcd::clear();
    lcd::setCursor(3, 0);
    lcd::print(date);
    lcd::setCursor(0, 1);
    std::snprintf(detail::buf, 32, "% 05.1f", tempMax);
    lcd::print(detail::buf);
    lcd::print(" - ");
    std::snprintf(detail::buf, 32, "% 05.1f", tempMin);
    lcd::print(detail::buf);
    lcd::print(detail::celsiusChars);
  }

  void displaySuntime() {
    lcd::clear();
    lcd::setCursor(2, 0);
    lcd::print("Rise");
    lcd::setCursor(10, 0);
    lcd::print("Down");
    lcd::setCursor(2, 1);
    lcd::print(sunrise);
    lcd::setCursor(10, 1);
    lcd::print(sundown);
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
    JSONVar json = JSON.parse(jsonString);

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
      // Keep as-is; if you want to drop the year: if (dateStr.length() > 5) dateStr = dateStr.substring(5);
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


  void display() {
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
    lcd::print(detail::wmoCodeLookup(weatherCode));
  }
};

struct HourlyForecast {
  ForecastHour hours[24];
  unsigned startHour;

  void update() {
    using namespace detail;
    static const String hourlyForecastUrl = "http://api.open-meteo.com/v1/forecast?latitude=51.3396&longitude=12.3713&hourly=temperature_2m,weather_code&models=icon_seamless&timezone=Europe%2FBerlin&forecast_days=1";
    String jsonString = makeGETRequest(hourlyForecastUrl);
    JSONVar json = JSON.parse(jsonString);
    JSONVar hourly = json["hourly"];
    JSONVar temperature = hourly["temperature_2m"];
    JSONVar weatherCode = hourly["weather_code"];

    unsigned currentHour, currentMinute;
    getTime(currentHour, currentMinute);

    startHour = currentHour;

    for (unsigned i = startHour; i < 24; i++) {
      hours[i].temperatureCelsius = jsonGetFloat(temperature[i]);
      hours[i].weatherCode = jsonGetInt(weatherCode[i]);
      hours[i].hour = i;
    }
  }

  void serialPrint() const {
    for (int i = startHour; i < 24; i++) {
      hours[i].serialPrint();
      Serial.println();
    }
  }
};

} // namespace forecast

#endif