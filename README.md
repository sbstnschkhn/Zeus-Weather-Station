# Zeus-Weather-Station

## Overview
Zeus Weather Station is an Arduino-based application for Raspberry Pi Pico W/2W that reads environmental data (DHT11 and thermistor), displays it on an LCD, supports IR remote control, and uploads measurements to ThingSpeak for visualization. Pulls hourly and daily weather forecasts from Open‑Meteo and displays them on the LCD

## Getting Started

## Prerequisites
- Arduino IDE 2.x (or arduino-cli)
- Raspberry Pi Pico W/2W and USB cable
- Libraries (vendored in repo):
  - [src/libraries/DHT_sensor_library](src/libraries/DHT_sensor_library)
  - [src/libraries/Adafruit_Unified_Sensor](src/libraries/Adafruit_Unified_Sensor)
  - [src/libraries/Arduino_JSON](src/libraries/Arduino_JSON)
  - [src/libraries/LiquidCrystal_I2C](src/libraries/LiquidCrystal_I2C)
  - [src/libraries/NTPClient](src/libraries/NTPClient)
  - [src/libraries/ThingSpeak](src/libraries/ThingSpeak)
- Hardware:
  - DHT11
  - NTC thermistor + 10k series resistor 
  - 16x2 I2C LCD1602
  - IR receiver and IR remote
  

## Installation
1) Clone the repository:
````sh
git clone <repository-url>
cd Zeus-Weather-Station
````
## Run
1. Connect Raspberry Pi Pico W/2W via USB cable

2. Open the sketch:
-Arduino IDE: File → Open → Zeus-Weather-Station/src/prototype/prototype.ino
-Select your Pico W/2W board and correct serial port.

3. Configure credentials:
- Edit Zeus-Weather-Station/src/prototype/secrets.h and add Wi‑Fi and ThingSpeak settings.
````
// WiFi-Zugangsdaten
const char* ssid = "YourWifiSSID";
const char* password = "YourWifiPassword";

// ThingSpeak-Zugang
const char* apiKey = "Your_THINGSPEAK_Write_Key"; // Write key
const int channelID = YourChannelID;
````
4. Flash the firmware to the Pico and open the serial monitor
- Arduino IDE: Upload
- Tools → Serial Monitor 115200 baud (for internal code output). 





