#include <Arduino.h>
#include <LiquidCrystal_PCF8574.h>
#include "getRichtung.h"

LiquidCrystal_PCF8574 lcd(0x27);

// Joystick 1
const int J1_VRX = PA4; // L/R
const int J1_VRY = PA6; // U/D
const int J1_SW = PA7;  // Btn

// Joystick 2
const int J2_VRX = PA0; // L/R
const int J2_VRY = PA1; // U/D
const int J2_SW = PB0;  // Btn

int mitte1X = 512, mitte1Y = 512, mitte2X = 512, mitte2Y = 512;
const int MITTE = 250; // Alles im bereich 250 +- ist mitte

void setup()
{
  Serial.begin(115200);
  lcd.begin(16, 2);
  lcd.setBacklight(255);
  pinMode(J1_SW, INPUT_PULLUP);
  pinMode(J2_SW, INPUT_PULLUP);
}

void loop()
{
  int x1 = analogRead(J1_VRX);
  int y1 = analogRead(J1_VRY);
  int x2 = analogRead(J2_VRX);
  int y2 = analogRead(J2_VRY);

  lcd.setCursor(0, 0);
  lcd.print("J1: ");
  lcd.print(getRichtung(x1, y1, mitte1X, mitte1Y, MITTE));// print return richtung
  lcd.print((digitalRead(J1_SW) == LOW) ? " Btn" : "");
  lcd.setCursor(0, 1);
  lcd.print("J2: ");
  lcd.print(getRichtung(x2, y2, mitte2X, mitte2Y, MITTE));// print return richtung
  lcd.print((digitalRead(J2_SW) == LOW) ? " Btn" : "");

  delay(150);// zeitinterval der nächsten messung
  lcd.clear();
}