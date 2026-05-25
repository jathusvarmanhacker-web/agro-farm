#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

// Sensors
#define SOIL A0
#define WATER A1

void setup() {

  Serial.begin(9600);

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0,0);
  lcd.print("SMART FARM");
  delay(2000);
}

void loop() {

  int soilValue = analogRead(SOIL);
  int waterValue = analogRead(WATER);

  // Show on LCD
  lcd.clear();

  lcd.setCursor(0,0);
  lcd.print("Soil:");
  lcd.print(soilValue);

  lcd.setCursor(0,1);
  lcd.print("Water:");
  lcd.print(waterValue);

  // Send to laptop (Python / Streamlit)
  Serial.print("SOIL:");
  Serial.print(soilValue);

  Serial.print(",WATER:");
  Serial.println(waterValue);

  delay(1000);
}
