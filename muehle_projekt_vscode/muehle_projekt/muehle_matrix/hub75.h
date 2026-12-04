/*
 * hub75.h  -  Treiber fuer Waveshare 64x64 RGB LED Matrix (HUB75, 1/32 Scan)
 *             am STM32 Nucleo L152RE (SYSCLK 32 MHz)
 *
 * Verkabelung (Buchsenleisten am Lernboard, siehe verkabelung.png):
 *   linke Stiftreihe Matrix  -> Port C 0..7 : R1 B1 R2 B2 A C CLK OE
 *   rechte Stiftreihe Matrix -> Port B 0..5 : G1 G2 E B D LAT
 *   (die zwei GND-Adern der rechten Reihe auf GND)
 *
 * Fuer Arduino IDE mit STM32duino-Core (Board: Nucleo-64 / Nucleo L152RE).
 * Belegte Ressourcen: PC0..PC7, PB0..PB5, Timer TIM6.
 */
#ifndef HUB75_DRIVER_H
#define HUB75_DRIVER_H

#include <stdint.h>

#define HUB75_W     64
#define HUB75_H     64
#define HUB75_BITS  4      /* Farbtiefe je Kanal: 4 Bit = 16 Stufen = 4096 Farben */

void hub75_init(void);                     /* Pins, Panel-Init, Timer starten   */
void hub75_clear(void);                    /* alles schwarz                      */
void hub75_pixel(int x, int y, uint8_t r, uint8_t g, uint8_t b);   /* 0..255    */
void hub75_rect(int x0, int y0, int x1, int y1, uint8_t r, uint8_t g, uint8_t b); /* gefuellt, inkl. Ecken */
void hub75_fill(uint8_t r, uint8_t g, uint8_t b);

#endif
