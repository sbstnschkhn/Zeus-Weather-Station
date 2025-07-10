// Makes the pico 2 w appear as a connectable wifi network
// website shows temperature and controls led

#include <WiFi.h>
#include "pico/stdlib.h"
#include "hardware/adc.h"

// Access Point credentials
const char* ssid = "RP2350";
const char* password = "12345678";

// set static IP
IPAddress local_IP(192, 168, 4, 1);
IPAddress gateway(192, 168, 4, 1);
IPAddress subnet(255, 255, 255, 0);
IPAddress IP;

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

  WiFi.mode(WIFI_AP);
  WiFi.softAPConfig(local_IP, gateway, subnet);

  // Start AP mode
  if (WiFi.softAP(ssid, password, 0)){
    IPAddress IP = WiFi.softAPIP();
    Serial.print("AP IP address: ");
    Serial.println(IP);

    server.begin();
  } else {
    Serial.print("No working");
  }
}

int led_state;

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

    if (request.indexOf("GET /switch") != -1) {
      led_state = !led_state;  // Toggle the state
      digitalWrite(ledPin, led_state ? LOW : HIGH); // Active-low LED
      Serial.printf("Got Request, Lamp is Now: %d\n", led_state);
    }

    float temp = readTemperature();
    String response = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n";
    response += "<html><head><meta charset='UTF-8'><title>Pico W</title></head><body>";
    response += "<h1>LED Steuerung</h1>";
    response += "<p><a href=\"/switch\"><button>LED SWITCH</button></a></p>";
    response += "<p>Temperatur: " + String(temp, 2) + " &deg;C</p>";
    response += "</body></html>";

    client.print(response);
    delay(1);
    client.stop();
  }
}
