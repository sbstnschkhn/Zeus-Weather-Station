# Zeus Weather Station

## Overview
Zeus Weather Station is an Arduino-based application for the Raspberry Pi Pico 2W that reads environmental data (DHT11 and thermistor), displays it on an LCD, supports IR remote control, and uploads measurements to ThingSpeak for visualization. Pulls hourly and daily weather forecasts from Open‑Meteo and displays them on the LCD.

## Prerequisites
- Arduino IDE >=2.3.6 (or arduino-cli)
- Raspberry Pi Pico 2W and USB cable
- Libraries (vendored in repo):
  - [src/libraries/DHT_sensor_library](src/libraries/DHT_sensor_library)
  - [src/libraries/Adafruit_Unified_Sensor](src/libraries/Adafruit_Unified_Sensor)
  - [src/libraries/Arduino_JSON](src/libraries/Arduino_JSON)
  - [src/libraries/LiquidCrystal_I2C](src/libraries/LiquidCrystal_I2C)
  - [src/libraries/NTPClient](src/libraries/NTPClient)
  - [src/libraries/ThingSpeak](src/libraries/ThingSpeak)
- Hardware components:
  - DHT11
  - NTC thermistor + 10k series resistor 
  - 16x2 I2C LCD1602
  - IR receiver and IR remote
  

## Installation
1) Clone the repository:
````sh
git clone https://github.com/trisselino/Zeus-Weather-Station
cd Zeus-Weather-Station
````
2. Setup all components according to this schematic diagram:
![Diagramm](assets/zeus-weather-station-schematic-design.png)

## Run
1. Build the Connect Raspberry Pi Pico 2W via USB cable

2. Open the sketch:
- Arduino IDE: File → Open → Zeus-Weather-Station/src/prototype/prototype.ino
- Select your Pico 2W board and correct serial port.

3. Configure credentials:
- Edit Zeus-Weather-Station/src/prototype/secrets.h and add Wi‑Fi and ThingSpeak settings.
```
// WiFi-Zugangsdaten
const char* ssid = "YourWifiSSID";
const char* password = "YourWifiPassword";

// ThingSpeak-Zugang
const char* apiKey = "Your_THINGSPEAK_Write_Key"; // Write key
const int channelID = YourChannelID;
```
4. Flash the firmware to the Pico and open the serial monitor
- Arduino IDE: Upload
- Tools → Serial Monitor 115200 baud (for internal code output). 

## Testing
- ```cd /test/forecast_tests/``` or ```cd /test/thingspeak_tests/```
- ```./run_tests.sh```
