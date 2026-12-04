#include <Arduino.h>

// Joystick 1
const int J1_VRX = PA4; // L/R
const int J1_VRY = PA6; // U/D
const int J1_SW = PA7;  // Btn

// Joystick 2
const int J2_VRX = PA0; // L/R
const int J2_VRY = PA1; // U/D
const int J2_SW = PB0;  // Btn

int mitte1X, mitte1Y, mitte2X, mitte2Y = 512; //mitte
const int MITTE = 250; // Alles im bereich 250 +- ist mitte

String getRichtung(int xVal, int yVal, int mitteX, int mitteY) {
  int diffX = xVal - mitteX;
  int diffY = yVal - mitteY;

  if (abs(diffX) > abs(diffY)) {
    if (diffX < -MITTE) return "LINKS";
    if (diffX > MITTE) return "RECHTS";
  } else {
    if (diffY < -MITTE) return "OBEN";
    if (diffY > MITTE) return "UNTEN";
  }
  return "MITTE";
}

void setup()
{
  Serial.begin(115200);
  pinMode(J1_SW, INPUT_PULLUP);
  pinMode(J2_SW, INPUT_PULLUP);
  delay(500);

  // Joystick kalibr do not touch
  long s1x = 0, s1y = 0, s2x = 0, s2y = 0;
  for (int i = 0; i < 20; i++)
  {
    s1x += analogRead(J1_VRX);
    s1y += analogRead(J1_VRY);
    s2x += analogRead(J2_VRX);
    s2y += analogRead(J2_VRY);
    delay(10);
  }
  mitte1X = s1x / 20;
  mitte1Y = s1y / 20;
  mitte2X = s2x / 20;
  mitte2Y = s2y / 20;
}

void loop()
{
  int x1 = analogRead(J1_VRX);
  int y1 = analogRead(J1_VRY);
  int x2 = analogRead(J2_VRX);
  int y2 = analogRead(J2_VRY);

  Serial.print("J1: ");
  Serial.print(getRichtung(x1, y1, mitte1X, mitte1Y));
  Serial.print((digitalRead(J1_SW) == LOW) ? " Btn" : "");
  Serial.print("\tJ2: ");
  Serial.print(getRichtung(x2, y2, mitte2X, mitte2Y));
  Serial.println((digitalRead(J2_SW) == LOW) ? " Btn" : "");

  delay(150);// zeitinterval der nächsten messung
}