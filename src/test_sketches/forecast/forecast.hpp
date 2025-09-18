#ifndef FORECAST_HPP_INCLUDED
#define FORECAST_HPP_INCLUDED


// Example: HTTP GET request using Arduino HTTPClient
#include <WiFi.h>
#include <HTTPClient.h>
#include <Arduino_JSON.h>

const String weatherUrl = "http://api.open-meteo.com/v1/forecast?latitude=51.3396&longitude=12.3713&daily=temperature_2m_max,temperature_2m_min&models=icon_seamless&timezone=Europe%2FBerlin&forecast_days=5";

String makeRequest(String url) {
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

struct ForecastEntry {
  String date;
  String sunrise, sundown;
  float tempMin;
  float tempMax;
  int weatherCode;

  void serialPrint() const {
    Serial.printf("%s | min: %fC, max %fC\n", date.c_str(), tempMin, tempMax);
  }
};

struct DailyForecast {
  ForecastEntry entries[5];

  void serialPrint() const {
    for (const auto& entry : entries) {
      entry.serialPrint();
    }
  }
};

void writeForecast(DailyForecast& forecast) {
  String jsonString = makeRequest(weatherUrl);
  JSONVar json = JSON.parse(jsonString);

  JSONVar daily = json["daily"];
  JSONVar times = daily["time"];
  JSONVar tempMax = daily["temperature_2m_max"];
  JSONVar tempMin = daily["temperature_2m_min"];
  JSONVar weatherCode = daily["weather_code"];
  JSONVar sunrise = daily["sunrise"];
  JSONVar sunset = daily["sunset"];

  for (int i = 0; i < times.length(); i++) {
    forecast.entries[i].date = ((const char*)times[i]) + 5;
    forecast.entries[i].tempMax = (double)tempMax[i];
    forecast.entries[i].tempMin = (double)tempMin[i];
    forecast.entries[i].weatherCode = (int)weatherCode[i];
    // TODO: Bug!!!!
    forecast.entries[i].sunrise = ((const char*)sunrise[i]);
    forecast.entries[i].sundown = ((const char*)sunset[i]);
  }
}

#endif