# Zeus Weather Station
**Autoren**: 
- Hans Schreiter
- Sebastian Schekahn
- Tristan Sopauschke
- 26.09.2025, Systemnahe Programmierung (Assemblerprogrammierung), HTWK Leipzig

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
    - automatische Verbindung mit einem vorkonfiguriertem Wlan-AP
    - State-Machine mit 3 Modi: 
        1. aktuelle Temperatur und Luftfeuchtigkeit
        2. Wettervorschau für die nächsten 5 Tage inklusive Höchst-und Niedrigsttemperatur sowie Sonnenaufgang und Untergang
        3. Stündliche Wettervorhersage für alle Stunden des aktuellen Tages
    - Visualisierung mittels IoT-Plattform 
- **Zielgruppe**: nützlich für alle, die Wert auf Innentemperatur und Luftfeuchtigkeit legen, z.B. in Räumen, die Schimmelgefährdet sind.
- **Anforderungen**: responsiver Wechsel zwischen den Modi, 

## 4. Architektur und Umsetzung
- **Systemarchitektur**: 
    - State-Machine zum Übergang der Modi
![State-Machine](../assets/State-Machine.drawio.png)
    - **Module**:
        - main-Loop mit State-Machine und Orchstrierung
        - DHT Komponente zur Kommunikation zum DHT11-Sensor
        - DMA Komponente mit Thermistor-Sensor
        - Forecast-Komponente mit Fetching der Wetterdaten über Open-Meteo API
        - IR Komponente für die Fernbedienung
        - LCD Komponente zur Darstellung auf dem Display
    - **wichtige Schnittstellen**: TODO
    - **Begründung der Entscheidungen**

## 5. Implementierung
- **Zentrale Programmteile**: TODO
- **Tools und Sprachen**:
    - C++ in der Arduino-IDE
    - Ensprechende Libraries für die Komponenten (s. ```/src/libraries/```)

## 6. Tests und Ergebnisse
- **Test**:
    - Unit-Tests für die Forecast-Api Calls und Thingspeak-API
    - Mock der Hardware-Komponenten, um nur Funktionslogik zu testen

## 7. Fazit und Ausblick

## 8. Respository-Überblick

## 9. Lizenz und Danksagung


