/*
 * muehle_matrix.ino  -  Erster Test der Waveshare 64x64 Matrix am Nucleo L152RE
 * Arduino IDE + STM32duino. Verkabelung siehe hub75.h bzw. ANLEITUNG.md.
 */
#include "hub75.h"

#define LINE_C   180, 110, 20
#define P1_C     255,   0,  0
#define P2_C       0,  90, 255
#define CUR_C      0, 255,  0

const uint8_t punkte[24][2] = {   // {x, y} oberes linkes Pixel des 2x2-Felds
  {10,10},{31,10},{52,10},{52,31},{52,52},{31,52},{10,52},{10,31},
  {17,17},{31,17},{45,17},{45,31},{45,45},{31,45},{17,45},{17,31},
  {24,24},{31,24},{38,24},{38,31},{38,38},{31,38},{24,38},{24,31},
};

void brett() {
  const int ringe[3] = {10, 17, 24};
  for (int i = 0; i < 3; i++) {
    int a = ringe[i], b = 62 - a;
    hub75_rect(a, a, b + 1, a + 1, LINE_C);
    hub75_rect(a, b, b + 1, b + 1, LINE_C);
    hub75_rect(a, a, a + 1, b + 1, LINE_C);
    hub75_rect(b, a, b + 1, b + 1, LINE_C);
  }
  hub75_rect(31, 10, 32, 25, LINE_C); hub75_rect(31, 38, 32, 53, LINE_C);
  hub75_rect(10, 31, 25, 32, LINE_C); hub75_rect(38, 31, 53, 32, LINE_C);
}

void stein(int i, uint8_t r, uint8_t g, uint8_t b) {
  int x = punkte[i][0], y = punkte[i][1];
  hub75_rect(x - 1, y - 1, x + 2, y + 2, r, g, b);
}

void cursor(int i) {
  int x = punkte[i][0], y = punkte[i][1];
  hub75_rect(x - 2, y - 2, x + 3, y - 2, CUR_C); hub75_rect(x - 2, y + 3, x + 3, y + 3, CUR_C);
  hub75_rect(x - 2, y - 2, x - 2, y + 3, CUR_C); hub75_rect(x + 3, y - 2, x + 3, y + 3, CUR_C);
}

void setup() {
  hub75_init();
}

void loop() {
  // 1) Vollflaechen: gehen alle 3 Farben in beiden Haelften?
  hub75_fill(255, 0, 0);     delay(1000);
  hub75_fill(0, 255, 0);     delay(1000);
  hub75_fill(0, 0, 255);     delay(1000);
  hub75_fill(255, 255, 255); delay(1000);   // hoechster Strom!

  // 2) Rahmen + Ecken: stimmt die Ausrichtung? (rot = oben links)
  hub75_clear();
  hub75_rect(0, 0, 63, 0, 255, 255, 255);  hub75_rect(0, 63, 63, 63, 255, 255, 255);
  hub75_rect(0, 0, 0, 63, 255, 255, 255);  hub75_rect(63, 0, 63, 63, 255, 255, 255);
  hub75_rect(1, 1, 6, 6, 255, 0, 0);       // oben links  rot
  hub75_rect(57, 1, 62, 6, 0, 255, 0);     // oben rechts gruen
  hub75_rect(1, 57, 6, 62, 0, 0, 255);     // unten links blau
  delay(3000);

  // 3) Verlaeufe: gehen die Helligkeitsstufen?
  hub75_clear();
  for (int x = 0; x < 64; x++) {
    uint8_t v = x * 4 + 3;
    hub75_rect(x, 0, x, 15, v, 0, 0);
    hub75_rect(x, 16, x, 31, 0, v, 0);
    hub75_rect(x, 32, x, 47, 0, 0, v);
    hub75_rect(x, 48, x, 63, v, v, v);
  }
  delay(3000);

  // 4) Muehle-Brett mit Steinen und Cursor
  hub75_clear();
  brett();
  stein(0, P1_C); stein(9, P1_C); stein(18, P1_C);
  stein(2, P2_C); stein(10, P2_C); stein(19, P2_C);
  cursor(15);
  delay(5000);
}
