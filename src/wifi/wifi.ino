#include <WiFi.h>
#include "pico/stdlib.h"
#include "hardware/adc.h"

// Access Point credentials
const char* ssid = "RP2350";
const char* password = "12345678";

// WiFi server on port 80
WiFiServer server(80);

// LED pin
const int ledPin = LED_BUILTIN;

float readTemperature() {
  adc_select_input(4);
  uint16_t raw = adc_read();
  float voltage = raw * 3.3f / (1 << 12);
  float temperature = 27.0f - (voltage - 0.706f) / 0.001721f;
  return temperature;
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, HIGH); // Active low = LED off

  adc_init();
  adc_set_temp_sensor_enabled(true);

  // Start AP mode
  WiFi.softAP(ssid, password);
  IPAddress IP = WiFi.softAPIP();
  Serial.print("AP IP address: ");
  Serial.println(IP);

  server.begin();
}

void loop() {
  WiFiClient client = server.accept();
  if (client) {
    String request = "";
    while (client.connected()) {
      if (client.available()) {
        char c = client.read();
        request += c;
        if (c == '\n' && request.endsWith("\r\n\r\n")) break;
      }
    }

    if (request.indexOf("GET /on") != -1) {
      digitalWrite(ledPin, LOW); // LED on
    } else if (request.indexOf("GET /off") != -1) {
      digitalWrite(ledPin, HIGH); // LED off
    }

    float temp = readTemperature();
    String response = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n";
    response += "<html><head><meta charset='UTF-8'><title>Pico W</title></head><body>";
    response += "<h1>LED Steuerung</h1>";
    response += "<p><a href=\"/on\"><button>LED AN</button></a></p>";
    response += "<p><a href=\"/off\"><button>LED AUS</button></a></p>";
    response += "<p>Temperatur: " + String(temp, 2) + " &deg;C</p>";
    response += "</body></html>";

    client.print(response);
    delay(1);
    client.stop();
  }
}
