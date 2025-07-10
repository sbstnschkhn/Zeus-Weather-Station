#include <WiFi.h>
#include "ThingSpeak.h"



WiFiClient client;

void setup() {
  Serial.begin(115200);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Warte auf WLAN...");
  }

  Serial.println("Verbunden!");
  ThingSpeak.begin(client);
}

void loop() {
  float temp = random(200, 300) / 10.0;  // z. B. 20.0 - 30.0
  float hum = random(400, 600) / 10.0;   // z. B. 40.0 - 60.0

  ThingSpeak.setField(1, temp);
  ThingSpeak.setField(2, hum);

  int result = ThingSpeak.writeFields(channelID, apiKey);

  if (result == 200) {
    Serial.println("Daten gesendet.");
  } else {
    Serial.print("Fehler: ");
    Serial.println(result);
  }

  delay(20000);  // 20 Sekunden warten
}
