// Example: HTTP GET request using Arduino HTTPClient
#include <WiFi.h>
#include <HTTPClient.h>
#include "forecast.hpp"
#include "lcd.hpp"

void setup() {
  Serial.begin(9600);

  lcd::init();
  lcd::clear();
  lcd::setBacklight(true);

  lcd::displayString("Connecting to\nWifi...");
  while (WiFi.status() != WL_CONNECTED) {
    WiFi.begin("Pixel_9151", "nice1000");
    for (int i = 0; i < 10; i++) { // Try for 10 seconds
      if (WiFi.status() == WL_CONNECTED) {
        Serial.println("Connected to Wifi!");
        lcd::displayString("Connected to\nWifi!");
        delay(3000);
        break;
      };
      Serial.println("Trying to connect to Wifi");
      delay(500);
    }
  }

  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("Failed to connect to Wifi");
  }
}

forecast::DailyForecast dailyForecast;
forecast::HourlyForecast hourlyForecast;
unsigned hour, minute;

void loop() {
  forecast::detail::getTime(hour, minute);
  Serial.printf("%u:%u\n", hour, minute);
  lcd::displayString("  DailyForecast  ");
  dailyForecast.update();
  dailyForecast.serialPrint();
  delay(3000);
  
  for (unsigned i = 0; i < 5; i++) {
    lcd::clear();
    dailyForecast.days[i].displayWeatherName();
    delay(2000);
    dailyForecast.days[i].displayLoHi();
    delay(2000);
    dailyForecast.days[i].displaySuntime();
    delay(2000);
  }

  lcd::displayString("  HourlyForecast  ");
  hourlyForecast.update();
  hourlyForecast.serialPrint();
  delay(3000);
  for (unsigned i = hourlyForecast.startHour; i < 24; i++) {
    hourlyForecast.hours[i].display();
    delay(3000);
  }
}