#include <DHT.h>
DHT dht(2, DHT11); // DHT11 an Pin 2

void setup() {
    Serial.begin(115200);
    dht.begin();
}

void loop() {
    float t = dht.readTemperature(); // Temperatur lesen
    float h = dht.readHumidity();
    Serial.print("Temperatur: ");
    Serial.print(t);
    Serial.print(" °C");
    Serial.print(" | ");
    Serial.print("Humidity: ");
    Serial.print(h);
    Serial.println(" %");
    delay(2000); // 2 Sekunden Pause
}

