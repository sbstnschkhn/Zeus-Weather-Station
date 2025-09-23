// Sends data to tristan thingspeak page (https://thingspeak.mathworks.com/channels/3007157)
// TODO: (Maybe) use MQTT protocol instead of http
// Use readInternalTemperature, readThermometer or readDHTTemperature  

#include <functional>
#include <WiFi.h>
#include "ThingSpeak.h"
#include "pico/stdlib.h"
#include "hardware/adc.h"
#include "secrets.h"
#include "thermometer.h"
#include "dht.h"
#include "lcd.hpp"
#include "forecast.hpp"
#include "IR.h"

#define IR_PIN 17

WiFiClient client;

void blink_led() {
  digitalWrite(LED_BUILTIN, HIGH);   
  delay(100);                  
  digitalWrite(LED_BUILTIN, LOW);
}

float readInternalTemperature() {
  adc_select_input(4);
  uint16_t raw = adc_read();
  float voltage = raw * 3.3f / (1 << 12);
  float temperature = 27.0f - (voltage - 0.706f) / 0.001721f;
  return temperature;
}

std::function<void (void)> activeMode;
unsigned long lastModeSwitch = 0;
const unsigned long MODE_SWITCH_DEBOUNCE = 200; // 500ms debounce

// Function to check for IR remote input and handle mode switching
void checkRemoteInput() {
  if (flagCode) {
    unsigned long irValue = IR_Decode(flagCode);
    RemoteButton button = IR_GetButton(irValue);
    
    // Only process if enough time has passed since last switch (debounce)
    if (millis() - lastModeSwitch > MODE_SWITCH_DEBOUNCE) {
      switch (button) {
        case BTN_1:
          if (activeMode.target<void()>() != tempHumMode) {
            activeMode = tempHumMode;
            lastModeSwitch = millis();
            Serial.println("Switched to Temperature/Humidity Mode");
            lcd::clear();
            blink_led();
          }
          break;
          
        case BTN_2:
          if (activeMode.target<void()>() != forecastMode) {
            activeMode = forecastMode;
            lastModeSwitch = millis();
            Serial.println("Switched to Forecast Mode");
            lcd::clear();
            blink_led();
          }
          break;
          
        default:
          // Ignore other buttons
          break;
      }
    }
    
    IR_Release();
  }
}

void tempHumMode() {
  float temp = readDHTTemperature();
  float hum = readDHTHumidity();
  Serial.print("Temperature: ");
  Serial.print(temp);
  Serial.print(" | Humidity: ");
  Serial.print(hum);
  Serial.println(" %");

  lcd::displayTemperatureHumidity(temp, hum);

  ThingSpeak.setField(1, temp);
  ThingSpeak.setField(2, hum);

  int result = ThingSpeak.writeFields(channelID, apiKey);

  if (result == 200) {
    Serial.println("Daten gesendet.");
    blink_led();
  } else {
    Serial.print("Fehler: ");
    Serial.println(result);
  }

  delay(1000);
}

forecast::DailyForecast dailyForecast;

void forecastMode() {
  static bool forecastInitialized = false;
  static unsigned long lastUpdate = 0;
  const unsigned long UPDATE_INTERVAL = 300000; // Update every 5 minutes
  
  // Update forecast data periodically
  if (!forecastInitialized || (millis() - lastUpdate > UPDATE_INTERVAL)) {
    Serial.println("Updating weather forecast...");
    dailyForecast.update();
    forecastInitialized = true;
    lastUpdate = millis();
  }
  
  // Display today's forecast (first day)
  if (forecastInitialized) {
    Serial.println("Displaying weather forecast...");
    dailyForecast.days[0].displayWeatherName();
  } else {
    Serial.println("Fehler beim Abrufen der Wettervorhersage");
    lcd::clear();
    lcd::printStringCentered("Forecast Error", 0);
  }

  delay(1000);
}

void setup() {
  Serial.begin(115200);
  lcd::init(4, 5); // LCD is connected to GP4 (SDA), GP5 (SCL)
  adc_init();
  adc_set_temp_sensor_enabled(true);

  initDHT();               // initialize DHT once
  delay(1500);             // allow sensor to stabilize

  while (WiFi.status() != WL_CONNECTED) {
    WiFi.begin(ssid, password);
    for (int i = 0; i < 10; i++) { // Try for 10 seconds
      if (WiFi.status() == WL_CONNECTED) break;
      Serial.println("Warte auf WLAN...");
      delay(1000);
    }
  }

  Serial.println("Verbunden!");
  ThingSpeak.begin(client);

  // Initialize IR remote
  IR_Init(IR_PIN);
  Serial.println("IR remote initialized");

  activeMode = tempHumMode;
}


void loop() {
  checkRemoteInput();
  activeMode();
}
