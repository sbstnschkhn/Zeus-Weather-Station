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
#include "dma.h"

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

  // TODO: Switch state with IR
}

Forecast forecast;

void forecastMode() {
  writeForecast(forecast);
  for (const auto& entry : forecast.entries) {
    lcd::displayForecastEntry(entry);
    delay(1500);
  }
  // TODO: Switch state with IR
}

void setup() {
  Serial.begin(115200);
  lcd::init(4, 5); // LCD is connected to GP4 (SDA), GP5 (SCL)
  adc_init();
  adc_set_temp_sensor_enabled(true);
  
  dmaSetup();
  startMinuteCycle();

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

  activeMode = tempHumMode;
}


void loop() {
  activeMode();
  
   if (minuteReady()) {
    processMinute();
    startMinuteCycle();   // continuous cycles
  }
  __wfi();
}
