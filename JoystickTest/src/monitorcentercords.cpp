#include "monitorcentercords.h"// already includes Arduino.h

void center_cords(int m1x, int m1y, int m2x, int m2y) {
  Serial.print("Mitte1x: ");
  Serial.print(m1x);
  Serial.print(" Mitte1y: ");
  Serial.print(m1y);
  Serial.print(" Mitte2x: ");
  Serial.print(m2x);
  Serial.print(" Mitte2y: ");
  Serial.println(m2y);
}