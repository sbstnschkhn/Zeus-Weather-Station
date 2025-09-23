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
#include "forecast.hpp"
#include "IR.h"

#define IR_PIN 17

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

unsigned long lastModeSwitch = 0;
const unsigned long MODE_SWITCH_DEBOUNCE = 200; // 500ms debounce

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
}

forecast::DailyForecast dailyForecast;

void forecastMode() {
  static bool forecastInitialized = false;
  static unsigned long lastUpdate = 0;
  const unsigned long UPDATE_INTERVAL = 300000; // Update every 5 minutes
  
  // Update forecast data periodically
  if (!forecastInitialized || (millis() - lastUpdate > UPDATE_INTERVAL)) {
    Serial.println("Updating weather forecast...");
    dailyForecast.update();
    forecastInitialized = true;
    lastUpdate = millis();
  }
  
  // Display today's forecast (first day)
  if (forecastInitialized) {
    Serial.println("Displaying weather forecast...");
    dailyForecast.days[0].displayWeatherName();
  } else {
    Serial.println("Fehler beim Abrufen der Wettervorhersage");
    lcd::clear();
    lcd::printStringCentered("Forecast Error", 0);
  }

  delay(1000);
}

enum Modes {
  TEMP_HUM_MODE = 0,
  DAILY_FORECAST_MODE = 1,
  HOURLY_FORECAST_MODE = 2
};

struct State {
  // Used for REPEAT presses
  RemoteButton lastButton;
  unsigned selectedDay;
  unsigned selectedDayDisplay;
  unsigned selectedHour;
  unsigned selectedMode;
  forecast::DailyForecast dailyForecast;
  forecast::HourlyForecast hourlyForecast;

  void selectNextDay() {
    selectedDay = (selectedDay + 1) % 5;
  }

  void selectNextHour() {
    selectedHour = (selectedHour + 1) % 24;
  }

  void selectNextMode() {
    selectedMode = (selectedMode + 1) % 3;
  }

  void display() {
    switch (selectedMode) {
      case TEMP_HUM_MODE: {
        float temp = readDHTTemperature();
        float hum = readDHTHumidity();
        lcd::displayTemperatureHumidity(temp, hum);
        ThingSpeak.setField(1, temp);
        ThingSpeak.setField(2, hum);
        int result = ThingSpeak.writeFields(channelID, apiKey);
        break;
      }
      case DAILY_FORECAST_MODE: {
        dailyForecast.update();
        switch (selectedDayDisplay) {
          case 0:
            dailyForecast.days[selectedDay].displayWeatherName(); break;
          case 1:
            dailyForecast.days[selectedDay].displayLoHi(); break;
          case 2:
            dailyForecast.days[selectedDay].displaySuntime(); break;
        }
        break;
      }
      case HOURLY_FORECAST_MODE: {
        hourlyForecast.update();
        hourlyForecast.hours[selectedHour].display();
        break;
      }
    }
  }

  static State create() {
    return State{BTN_1, 0, 0, 0, 0};
  }
};

static State state;

// Function to check for IR remote input and handle mode switching
void checkRemoteInput() {
  if (flagCode) {
    unsigned long irValue = IR_Decode(flagCode);
    RemoteButton button = IR_GetButton(irValue);

    if(button == REPEAT) {
      button = state.lastButton;
    } else {
      state.lastButton = button;
    }
    
    // Only process if enough time has passed since last switch (debounce)
    if (millis() - lastModeSwitch > MODE_SWITCH_DEBOUNCE) {
      switch (button) {
        case BTN_1:
          state.selectedMode = TEMP_HUM_MODE;
          break;
        case BTN_2:
          state.selectedMode = DAILY_FORECAST_MODE;
          break;
        case BTN_3:
          state.selectedMode = HOURLY_FORECAST_MODE;
          break;
        default:
          break;
      }

      switch (state.selectedMode) {
        default: break;
        case DAILY_FORECAST_MODE: {
          switch (button) {
            case BTN_SKIP:
              state.selectedDay = (state.selectedDay + 1) % 5;
              break;
            case BTN_REWIND:
                state.selectedDay = (state.selectedDay == 0) ? 4 : (state.selectedDay - 1);
              break;
            case BTN_PLUS:
              state.selectedDayDisplay = (state.selectedDayDisplay + 1) % 3;
              break;
            case BTN_MINUS:
                state.selectedDayDisplay = (state.selectedDayDisplay == 0) ? 2 : (state.selectedDayDisplay - 1);
              break;
          }
          break;
        }
        case HOURLY_FORECAST_MODE: {
          switch (button) {
            case BTN_SKIP:
              state.selectedHour = (state.selectedHour + 1) % 24;
              break;
            case BTN_REWIND:
                state.selectedHour = (state.selectedHour == 0) ? 23 : (state.selectedHour - 1);
              break;
          }
          break;
        }
      }
    }

    state.display();
    
    IR_Release();
  }
}

void setup() {
  Serial.begin(115200);
  lcd::init(4, 5); // LCD is connected to GP4 (SDA), GP5 (SCL)
  adc_init();
  adc_set_temp_sensor_enabled(true);

  initDHT();               // initialize DHT once
  delay(1500);             // allow sensor to stabilize

  lcd::displayString("Connecting to\nWifi...");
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

  // Initialize IR remote
  IR_Init(IR_PIN);
  Serial.println("IR remote initialized");

  state = State::create();
  state.display();
}

void loop() {
  delay(100);
  checkRemoteInput();
}
