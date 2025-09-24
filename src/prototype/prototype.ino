// Sends data to tristan thingspeak page (https://thingspeak.mathworks.com/channels/3007157)
// TODO: (Maybe) use MQTT protocol instead of http
// Use readInternalTemperature, readThermometer or readDHTTemperature  

#include <functional>
#include <WiFi.h>
#include "ThingSpeak.h"
#include "pico/stdlib.h"
#include "hardware/adc.h"
#include "secrets.h"
#include "dht.h"
#include "lcd.hpp"
#include "forecast.hpp"
#include "IR.h"
#include "dma.h"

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
  unsigned long lastModeSwitch;
  unsigned long modeSwitchDebounce;
  forecast::DailyForecast dailyForecast;
  forecast::HourlyForecast hourlyForecast;

  float temperature = 0.0, humidity = 0.0, dma_temp = 0.0;
  // periodic refresh timing
  unsigned long lastRefresh;
  unsigned long tempRefreshInterval; // ms

  // Display state management
  bool displayOn = true;

  void selectNextDay() {
    selectedDay = (selectedDay + 1) % 5;
  }

  void selectNextHour() {
    selectedHour = (selectedHour + 1) % 24;
  }

  void selectNextMode() {
    selectedMode = (selectedMode + 1) % 3;
  }

  void toggleDisplay() {
    displayOn = !displayOn;
    if (displayOn) {
      lcd::setBacklight(true);  // Turn backlight ON
      // Display current state immediately
      display();
    } else {
      lcd::clear();
      lcd::setBacklight(false); // Turn backlight OFF
    }
  }

  void display() {
    // Only update display if it's turned on
    if (!displayOn) {
      return;
    }
    
    switch (selectedMode) {
      case TEMP_HUM_MODE: {
        lcd::displayTemperatureHumidity(temperature, humidity);
        break;
      }
      case DAILY_FORECAST_MODE: {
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
        hourlyForecast.hours[selectedHour].display();
        break;
      }
    }
  }

  void update() {
    // Periodic temp/humidity refresh when in TEMP_HUM_MODE (regardless of button presses)
    if (millis() - lastRefresh >= tempRefreshInterval) {
      temperature = readDHTTemperature();
      humidity = readDHTHumidity();
      lastRefresh = millis();
      // Additionally, if we are currently displaying temp/hum, update (only if display is on)
      if (selectedMode == TEMP_HUM_MODE && displayOn) {
        lcd::displayTemperatureHumidity(temperature, humidity);
      }
    }
    
    if (flagCode) {
      unsigned long irValue = IR_Decode(flagCode);
      RemoteButton button = IR_GetButton(irValue);

      if(button == REPEAT) {
        button = lastButton;
      } else {
        lastButton = button;
      }
      
      // Handle POWER button first - can be pressed anytime to toggle display
      if (button == BTN_POWER && (millis() - lastModeSwitch > modeSwitchDebounce)) {
        toggleDisplay();
        lastModeSwitch = millis();
        IR_Release();
        return; // Exit early after handling power
      }
      
      // Only process other buttons if enough time has passed since last switch (debounce)
      if (millis() - lastModeSwitch > modeSwitchDebounce) {
        switch (button) {
          case BTN_1:
            selectedMode = TEMP_HUM_MODE;
            break;
          case BTN_2:
            selectedMode = DAILY_FORECAST_MODE;
            dailyForecast.update();
            break;
          case BTN_3:
            selectedMode = HOURLY_FORECAST_MODE;
            hourlyForecast.update();
            break;
          default:
            break;
        }

        switch (selectedMode) {
          case TEMP_HUM_MODE: {
            temperature = readDHTTemperature();
            humidity = readDHTHumidity();
          }
          case DAILY_FORECAST_MODE: {
            switch (button) {
              case BTN_SKIP:
                selectedDay = (selectedDay + 1) % 5;
                break;
              case BTN_REWIND:
                  selectedDay = (selectedDay == 0) ? 4 : (selectedDay - 1);
                break;
              case BTN_PLUS:
                selectedDayDisplay = (selectedDayDisplay + 1) % 3;
                break;
              case BTN_MINUS:
                  selectedDayDisplay = (selectedDayDisplay == 0) ? 2 : (selectedDayDisplay - 1);
                break;
            }
            break;
          }
          case HOURLY_FORECAST_MODE: {
            switch (button) {
              case BTN_SKIP:
                selectedHour = (selectedHour + 1) % 24;
                break;
              case BTN_REWIND:
                  selectedHour = (selectedHour == 0) ? 23 : (selectedHour - 1);
                break;
            }
            break;
          }
        }
        lastModeSwitch = millis();
      }

      display();
      
      IR_Release();
    }
  }

  static State create() {
    State s;
    s.lastButton = BTN_1;
    s.selectedDay = 0;
    s.selectedDayDisplay = 0;
    s.selectedHour = 0;
    s.selectedMode = 0;
    s.lastModeSwitch = 0;
    s.modeSwitchDebounce = 200;
    s.lastRefresh = 0;
    s.tempRefreshInterval = 20000; // 20 seconds
    s.displayOn = true; // Display starts ON
    s.dailyForecast.update();
    s.hourlyForecast.update();
    s.temperature = readDHTTemperature();
    s.humidity = readDHTHumidity();
    return s;
  }
};

static State state;

void setup() {
  Serial.begin(115200);
  lcd::init(4, 5); // LCD is connected to GP4 (SDA), GP5 (SCL)
  adc_init();
  adc_set_temp_sensor_enabled(true);
  
  dmaSetup();
  startMinuteCycle();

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
  Serial.println("Press POWER button to toggle display on/off");

  state = State::create();
  // 
  state.update();
  state.display();
}

void loop() {
  delay(100);
  state.update();
  
   if (minuteReady()) {
    state.dma_temp = processMinute();
    state.temperature = readDHTTemperature();
    state.humidity = readDHTHumidity();
    ThingSpeak.setField(1, state.temperature);
    ThingSpeak.setField(2, state.humidity);
    ThingSpeak.setField(3, state.dma_temp);
    int result = ThingSpeak.writeFields(channelID, apiKey);
    if (result == 200) {
      Serial.print("SUCCESS (200)");
      blink_led();
    } else {
      Serial.print("ERROR (");
      Serial.print(result);
      Serial.print(")");
    }
    startMinuteCycle();   // continuous cycles
  }
}
