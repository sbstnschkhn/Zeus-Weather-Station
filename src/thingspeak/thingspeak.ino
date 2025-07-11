// Sends data to tristan thingspeak page (https://thingspeak.mathworks.com/channels/3007157)
// TODO: Use MQTT protocol instead of http

#include <WiFi.h>
#include "ThingSpeak.h"
#include "pico/stdlib.h"
#include "hardware/adc.h"
#include "secrets.h"

WiFiClient client;

void blink_led() {
  digitalWrite(LED_BUILTIN, HIGH);   
  delay(100);                  
  digitalWrite(LED_BUILTIN, LOW);
}

float readTemperature() {
  adc_select_input(4);
  uint16_t raw = adc_read();
  float voltage = raw * 3.3f / (1 << 12);
  float temperature = 27.0f - (voltage - 0.706f) / 0.001721f;
  return temperature;
}

void setup() {
  Serial.begin(115200);
  adc_init();
  adc_set_temp_sensor_enabled(true);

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
}

void loop() {
  float temp = readTemperature();
  float hum = random(400, 600) / 10.0;   // z. B. 40.0 - 60.0

  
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

  delay(20000);  // sending every 20s
}
