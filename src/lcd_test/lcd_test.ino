#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Adjust address if needed (0x27 or 0x3F are common)
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  Wire.setSDA(4);   // Pico W default SDA
  Wire.setSCL(5);   // Pico W default SCL
  Wire.begin();

  lcd.init();        // initialize LCD
  lcd.backlight();   // turn on backlight

  lcd.setCursor(0, 0);
  lcd.print("Hello, Pico W!");
  lcd.setCursor(0, 1);
  lcd.print("1602 I2C Ready");
}

uint8_t contrast = 0x0;

void loop() {
  // Just for demo, scroll text
  lcd.scrollDisplayLeft();
  lcd.setContrast(contrast);
  contrast += 50;

  delay(500);
}