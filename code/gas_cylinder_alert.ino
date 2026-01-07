#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

#define trigPin 9
#define echoPin 10
#define buzzer 7

float distance;
float gasLevel;

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(buzzer, OUTPUT);

  lcd.begin();
  lcd.backlight();
  lcd.setCursor(0,0);
  lcd.print("Gas Monitor");
  delay(2000);
  lcd.clear();
}

void loop() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH);
  distance = duration * 0.034 / 2;

  gasLevel = ((50 - distance) / 50) * 100;
  gasLevel = constrain(gasLevel, 0, 100);

  lcd.setCursor(0,0);
  lcd.print("Gas Level:");
  lcd.print(gasLevel);
  lcd.print("%  ");

  if (gasLevel < 20) {
    lcd.setCursor(0,1);
    lcd.print("LOW GAS ALERT ");
    digitalWrite(buzzer, HIGH);
  } else {
    lcd.setCursor(0,1);
    lcd.print("Gas Normal   ");
    digitalWrite(buzzer, LOW);
  }

  delay(2000);
}
