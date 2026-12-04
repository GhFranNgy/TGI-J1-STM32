#include <Arduino.h>

// Joystick 1 (linke Joystick-Buchse)
const int J1_VRX = PA4; // Links / Rechts
const int J1_VRY = PA6; // Oben / Unten
const int J1_SW  = PA7; // Taster

// Joystick 2 (Port A0, A1 und Port B0)
const int J2_VRX = PA0; // Links / Rechts
const int J2_VRY = PA1; // Oben / Unten
const int J2_SW  = PB0; // Taster

int mitte1X = 512, mitte1Y = 512;
int mitte2X = 512, mitte2Y = 512;
const int DEADZONE = 250;

int readStableAnalog(int pin) {
  analogRead(pin);
  delayMicroseconds(100);
  return analogRead(pin);
}

String getRichtung(int xVal, int yVal, int mX, int mY) {
  int diffX = xVal - mX;
  int diffY = yVal - mY;

  if (abs(diffX) > abs(diffY)) {
    if (diffX < -DEADZONE) return "LINKS";
    if (diffX > DEADZONE)  return "RECHTS";
  } else {
    if (diffY < -DEADZONE) return "OBEN";
    if (diffY > DEADZONE)  return "UNTEN";
  }
  return "MITTE";
}

void setup() {
  Serial.begin(115200);
  pinMode(J1_SW, INPUT_PULLUP);
  pinMode(J2_SW, INPUT_PULLUP);
  delay(500);

  // Beide Joysticks beim Start kalibrieren (Sticks nicht berühren)
  long s1x = 0, s1y = 0, s2x = 0, s2y = 0;
  for (int i = 0; i < 20; i++) {
    s1x += readStableAnalog(J1_VRX);
    s1y += readStableAnalog(J1_VRY);
    s2x += readStableAnalog(J2_VRX);
    s2y += readStableAnalog(J2_VRY);
    delay(10);
  }
  mitte1X = s1x / 20; mitte1Y = s1y / 20;
  mitte2X = s2x / 20; mitte2Y = s2y / 20;

  Serial.println("--- 2-Joystick Test gestartet ---");
  Serial.print("J1 Mitte -> X: "); Serial.print(mitte1X); Serial.print(" Y: "); Serial.println(mitte1Y);
  Serial.print("J2 Mitte -> X: "); Serial.print(mitte2X); Serial.print(" Y: "); Serial.println(mitte2Y);
}

void loop() {
  int x1 = readStableAnalog(J1_VRX);
  int y1 = readStableAnalog(J1_VRY);
  int x2 = readStableAnalog(J2_VRX);
  int y2 = readStableAnalog(J2_VRY);

  String r1 = getRichtung(x1, y1, mitte1X, mitte1Y);
  String r2 = getRichtung(x2, y2, mitte2X, mitte2Y);

  String k1 = (digitalRead(J1_SW) == LOW) ? " [KLICK]" : "";
  String k2 = (digitalRead(J2_SW) == LOW) ? " [KLICK]" : "";

  Serial.print("J1: "); Serial.print(r1); Serial.print(k1);
  Serial.print("\t| J2: "); Serial.print(r2); Serial.println(k2);

  delay(150);
}