#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Pins
const int sensorPin = A0;
const int ledPin = 6;   // PWM pin

// LCD address 0x27, 16 columns, 2 rows
LiquidCrystal_I2C lcd(0x27, 16, 2);

int sensorValue = 0;
int moisturePercent = 0;
int ledBrightness = 0;

void setup() {

  Serial.begin(9600);

  pinMode(ledPin, OUTPUT);

  // Start LCD
  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("Soil Moisture");
  lcd.setCursor(0, 1);
  lcd.print("Starting...");

  delay(2000);

  lcd.clear();
}

void loop() {

  // Read soil sensor
  sensorValue = analogRead(sensorPin);

  // Convert sensor value to percentage
  // 1023 = dry
  // 0 = wet
  moisturePercent = map(sensorValue, 1023, 0, 0, 100);

  // Keep percentage between 0 and 100
  moisturePercent = constrain(moisturePercent, 0, 100);

  // Dry = bright LED
  // Wet = dim LED
  ledBrightness = map(moisturePercent, 0, 100, 255, 0);

  // Control LED brightness
  analogWrite(ledPin, ledBrightness);

  // Display on LCD
  lcd.setCursor(0, 0);
  lcd.print("Moisture:       ");

  lcd.setCursor(0, 1);
  lcd.print(moisturePercent);
  lcd.print("% ");

  // Show soil condition
  if (moisturePercent < 30) {

    lcd.print("DRY   ");

  } 
  else if (moisturePercent < 70) {

    lcd.print("GOOD  ");

  } 
  else {

    lcd.print("WET   ");
  }

  // Serial Monitor
  Serial.print("Sensor: ");
  Serial.print(sensorValue);

  Serial.print(" | Moisture: ");
  Serial.print(moisturePercent);

  Serial.println("%");

  delay(500);
}