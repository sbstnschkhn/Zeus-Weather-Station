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

struct ForecastEntry {
  String date;
  float tempMin;
  float tempMax;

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

  for (int i = 0; i < times.length(); i++) {
    forecast.entries[i].date = (const char*)times[i];
    forecast.entries[i].tempMax = (double)tempMax[i];
    forecast.entries[i].tempMin = (double)tempMin[i];
  }
}

#endif