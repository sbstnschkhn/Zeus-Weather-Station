# Zeus Weather Station
Stand: 26.09.2025 für das Modul Systemnahe Programmierung (Assemblerprogrammierung), HTWK Leipzig

**Autoren**: 
- Hans Schreiter
- Sebastian Schekahn
- Tristan Sopauschke

## 1. Einleitung
- **Motivation**: Entwicklung einer Wetterstation mit IoT-Anbindung
- **Ziel**: Praktisches Tool zur leichten Visualisierung und Auswertung von Umweltdaten, sowohl sowohl für Innen- als auch Außenumgebung.
- vgl. _Projektidee 2: IoT-Umweltsensor mit Cloud-Anbindung_

## 2. Technischer Hintergrund
- **Relevante Technologien**: 
    - C++ Programmierung auf dem **Raspberry Pico 2W** in der Arduino IDE(RP2350)
    - Umweltdatenauslese mittels **DHT11**-Sensor
    - Langzeitmessungen und Visualisierung mittels IoT-Plattform **ThingSpeak**
    - Anzeige via **LCD-Display**
    - Steuerung mittels **IR-Fernbedienung**
    - Wettervorhersage mittels OSS Wetter-API (**Open-Meteo**)

## 3. Projektidee und Anforderungen
- **Konzeptbeschreibung**: 
    - automatische Verbindung mit einem vorkonfiguriertem Wifi-AP
    - State-Machine mit 3 Modi: 
        1. aktuelle Temperatur und Luftfeuchtigkeit
        2. Wettervorschau für die nächsten 5 Tage inklusive Höchst-und Niedrigsttemperatur sowie Sonnenaufgang und Untergang
        3. Stündliche Wettervorhersage für alle Stunden des aktuellen Tages
    - Visualisierung mittels IoT-Plattform 
- **Zielgruppe**: nützlich für alle, die Wert auf Innentemperatur und Luftfeuchtigkeit legen, z.B. in Räumen, die schimmelgefährdet sind.
- **Anforderungen**: responsiver Wechsel zwischen den Modi, 

## 4. Architektur und Umsetzung
- **Systemarchitektur**: 
    - State-Machine zum Übergang der Modi
![State-Machine](../assets/State-Machine.drawio.png)
    - **Module**:
        - main-Loop mit State-Machine zur Programmorchestrierung
        - DHT Komponente zur Kommunikation zum DHT11-Sensor
        - DMA Komponente mit Thermistor-Sensor
        - Forecast-Komponente mit Fetching der Wetterdaten über Open-Meteo API
        - IR Komponente für die Fernbedienung
        - LCD Komponente zur Darstellung auf dem Display
    - **wichtige Schnittstellen**:
        - main (`src/main/main.ino`): `setup()`, `loop()`, `State::update()`, `State::display()`, `State::toggleDisplay()`; Modes `TEMP_HUM_MODE`, `DAILY_FORECAST_MODE`, `HOURLY_FORECAST_MODE`
        - DHT (`dht.h`): `initDHT()`, `readDHTTemperature()`, `readDHTHumidity()`
        - DMA/Thermistor (`dma.h`): `dmaSetup()`, `startMinuteCycle()`, `minuteReady()`, `processMinute()`
        - Forecast (`forecast.hpp`): `forecast::DailyForecast::update()`, `forecast::HourlyForecast::update()`, `ForecastDay::displayWeatherName()`, `ForecastDay::displayLoHi()`, `ForecastDay::displaySuntime()`, `ForecastHour::display()`
        - IR (`IR.h`): `IR_Init(pin)`, `IR_Decode(raw)`, `IR_GetButton(value)`, `IR_Release()`; Buttons: `BTN_POWER`, `BTN_1/2/3`, `BTN_SKIP`, `BTN_REWIND`, `BTN_PLUS`, `BTN_MINUS`, `REPEAT`
        - LCD (`lcd.hpp`): `lcd::init(sda,scl)`, `lcd::displayString()`, `lcd::displayTemperatureHumidity()`, `lcd::setBacklight()`, `lcd::clear()`
        - IoT/Cloud: `ThingSpeak.setField()`, `ThingSpeak.writeFields(channelID, apiKey)`; WiFi-Setup via `WiFi.begin()`

## 5. Implementierung
- **Zentrale Programmteile**:
    - State-Machine (in `main.ino`): Zustandsverwaltung über `State`-Struktur (aktiver Modus, ausgewählter Tag/Stunde, Debounce, Display an/aus). Button-Events der IR-Fernbedienung steuern Moduswechsel und Navigation; POWER toggelt Display sofort, weitere Tasten sind entprellt.
    - Sensorik: Periodische Aktualisierung von Temperatur/Luftfeuchte (DHT11) im Anzeige-Modus, zusätzliche Temperaturmessung über Thermistor mit DMA-Minutenzyklus (`startMinuteCycle()` → `minuteReady()` → `processMinute()`).
    - Anzeige (LCD): Kontextsensitives Rendering – im Temp/Hum-Modus numerische Werte; im Daily-Mode zyklisch Name, Min/Max, Sonnenauf-/untergang; im Hourly-Mode detaillierte Anzeige je Stunde. Hintergrundbeleuchtung schaltbar zur Energieersparnis.
    - Vorhersage (Forecast): Strukturen `DailyForecast` und `HourlyForecast` kapseln das Parsen und die Aktualisierung der Open‑Meteo-Daten. Darstellung erfolgt über `display*()`-Methoden der jeweiligen Objekte.
    - IR-Eingabe: Dekodierung der empfangenen Codes und Mapping auf `RemoteButton`. Wiederhol-Events (`REPEAT`) übernehmen den letzten Befehl für flüssige Navigation.
    - Konnektivität/Cloud: WLAN-Autokonfiguration; regelmäßiges Senden an ThingSpeak (Felder: Temp, Humidity, DMA-Temp) mit Status-Feedback über LED/Serial.
- **Tools und Sprachen**:
    - C++ in der Arduino-IDE
    - Ensprechende Libraries für die Komponenten (s. ```/src/libraries/```)

## 6. Tests und Ergebnisse
- **Test**:
    - Unit-Tests für die Forecast-Api Calls und Thingspeak-API
    - Mock der Hardware-Komponenten, um nur Funktionslogik zu testen
    - Output-Beispiel für die Forecast Tests:
```
===============================================
          FORECAST FUNCTIONALITY TESTS        
===============================================

=== Running Forecast Structure Tests ===
Testing ForecastDay creation...
✓ ForecastDay creation test passed
Testing DailyForecast creation...
✓ DailyForecast creation test passed
Testing ForecastHour creation...
✓ ForecastHour creation test passed
Testing HourlyForecast creation...
✓ HourlyForecast creation test passed
=== All Forecast Structure Tests Passed ===


=== Running Weather Code Tests ===
Testing weather code lookup...
✓ Weather code lookup test passed
Testing JSON helper functions...
String result: 'test_string'
Type detected: 'string'
Number as string: '42.500000'
Int result: 42
Float result for 3.14: 3.14
Empty var type: 'string'
Fallback result: ''
Int fallback: 999, Float fallback: 1.23
✓ JSON helper functions test passed
=== All Weather Code Tests Passed ===


=== Running JSON Parsing Tests ===
Testing JSON parsing...
✓ JSON parsing test passed
Testing daily forecast update...
✓ Daily forecast update test passed
Testing hourly forecast update...
✓ Hourly forecast update test passed
=== All JSON Parsing Tests Passed ===


=== Running LCD Display Tests ===
Testing ForecastDay displayWeatherName...
✓ ForecastDay displayWeatherName test passed
Testing ForecastDay displayLoHi...
✓ ForecastDay displayLoHi test passed
Testing ForecastDay displaySuntime...
✓ ForecastDay displaySuntime test passed
Testing ForecastHour display...
✓ ForecastHour display test passed
Testing LCD basic functions...
✓ LCD basic functions test passed
=== All LCD Display Tests Passed ===

===============================================
              ALL TESTS PASSED!               
=============================================== 
```

## 7. Fazit und Ausblick
- alle angestrebten Funktionen umgesetzt
- Unsere gesammelten Temperaturdaten sind einsehbar auf unserer [Thingspeak Seite](https://thingspeak.mathworks.com/channels/3007157)
- Neuheit des Pico 2W's führte zu kleineren Problemen, da z.B. Sleepmodus noch nicht per Funkionsaufruf ansteuerbar
- einfache Erweiterbarkeit, da viele Buttons noch ungenutzt
- weitere Sensoren in Zukunft einfach anschließbar

## 8. Respository-Überblick
- **Aufbau des Repos**:
    - `assets/`: Grafiken und Schemata (State-Machine, Schaltplan)
    - `docs/`: Dokumentation (Abschlussbericht)
    - `res/`: Ressourcen und Hilfsdaten (z. B. `wmo_code_descriptions.json`)
    - `src/`:
        - `libraries/`: eingebundene Arduino/Plattform-Libraries (Adafruit, Arduino_JSON, DHT, LCD I2C, NTP, ThingSpeak, …)
        - `main/`: Projektcode (z. B. `main.ino`, `dht.*`, `dma.*`, `lcd.hpp`, `forecast.hpp`, `IR.*`, `secrets.h`)
        - `test_sketches/`: kleine Sketches zum Hardware‑Test (DHT, LCD, IR, Sleep, Thermometer, WiFi, …)
    - `test/`:
        - `forecast_tests/`: Host‑seitige Unit‑Tests für Forecast‑Logik (CMake‑basierter Build, Runner‑Script)
        - `thingspeak_tests/`: Host‑seitige Tests/Mocks für ThingSpeak‑Kommunikation
    - Root‑Dateien: `README.md`, Thingspeak‑Notizen, Build/Run‑Scripts für Tests
- **Setup**: s. README für eine ausführliche Erklärung zum Starten des Projektes


## 9. Lizenz und Danksagung
- MIT-Lizenz
- Vielen Dank an die Autoren der von uns genutzten Libraries (s. README) sowie [Open-Meteo](https://open-meteo.com/)!
