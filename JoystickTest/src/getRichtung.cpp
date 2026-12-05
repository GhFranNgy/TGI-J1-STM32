#include "getRichtung.h"

String getRichtung(int xVal, int yVal, int mitteX, int mitteY, int MITTE) {
  int diffX = xVal - mitteX;
  int diffY = yVal - mitteY;

  if (abs(diffX) > abs(diffY)) {
    if (diffX > MITTE) return "LINKS";
    if (diffX < -MITTE) return "RECHTS";
  } else {
    if (diffY < -MITTE) return "OBEN";
    if (diffY > MITTE) return "UNTEN";
  }
  return "MITTE";
}