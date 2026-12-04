/*
 * hub75.cpp  -  siehe hub75.h
 *
 * Prinzip:
 *  - Das Panel zeigt immer nur 2 Zeilen gleichzeitig (y und y+32). Ueber A..E
 *    wird die Zeile 0..31 gewaehlt -> Multiplexing, 32 Zeilen reihum.
 *  - Jede LED kann nur AN/AUS. Helligkeitsstufen entstehen durch Binary Code
 *    Modulation (BCM): Bitebene k wird 2^k mal so lange angezeigt wie Ebene 0.
 *  - TIM6 (HardwareTimer) erzeugt Interrupts. Im Interrupt wird die vorher hineingeschobene
 *    Ebene angezeigt und sofort die naechste Ebene hineingeschoben, waehrend
 *    die aktuelle leuchtet.
 */
#pragma GCC optimize("O2")          /* Schiebeschleife auch im Debug-Build schnell */

#include <Arduino.h>
#include "hub75.h"

static HardwareTimer *tim;

/* Dauer der Bitebene 0 in Mikrosekunden. Kleiner = heller/schnellere
 * Bildwiederholung, aber mehr CPU-Last. 8..16 ist sinnvoll. */
#define BASE_US     12
/* Manche 64x64-Panels haben FM6126A-Treiberchips, die ohne Init-Sequenz
 * dunkel bleiben. Auf normalen Panels schadet die Sequenz nicht. */
#define HUB75_FM6126A_INIT 0       /* deine Matrix hat FM6124 -> nicht noetig */

#define ROWS        (HUB75_H / 2)

/* Pinbelegung "gerade Streifen" (siehe verkabelung.png):
 *   linke Stiftreihe der Matrix  -> Port C 0..7 :  R1 B1 R2 B2 A C CLK OE
 *   rechte Stiftreihe der Matrix -> Port B 0..5 :  G1 G2 E B D LAT
 *   (die beiden GND-Adern der rechten Reihe gehen auf GND)                  */
#define C_DATA      0x0Fu           /* PC0 R1, PC1 B1, PC2 R2, PC3 B2 */
#define B_DATA      0x03u           /* PB0 G1, PB1 G2                 */
#define CLK         (1u << 6)       /* PC6 */
#define OE          (1u << 7)       /* PC7, low-aktiv: 1 = dunkel     */
#define LAT         (1u << 5)       /* PB5 */
#define C_ADDR      0x30u           /* PC4 A, PC5 C                   */
#define B_ADDR      0x1Cu           /* PB2 E, PB3 B, PB4 D            */
#define C_OUT       0xFFu           /* PC0..PC7 Ausgaenge             */
#define B_OUT       0x3Fu           /* PB0..PB5 Ausgaenge             */

/* Bildspeicher: fb[Ebene][Zeile 0..31][Spalte], Bits:
 *   0 R1  1 B1  2 R2  3 B2  (= PC0..PC3 direkt)   4 G1  5 G2 (-> PB0/PB1)   8 KB RAM */
static uint8_t fb[HUB75_BITS][ROWS][HUB75_W];

static volatile uint8_t cur_row, cur_plane;

/* Gamma-Korrektur 8 Bit -> HUB75_BITS Bit, sonst wirkt alles zu hell/blass */
static uint8_t gamma_tab[256];

static void build_gamma(void)
{
    const uint32_t maxv = (1u << HUB75_BITS) - 1u;
    for (uint32_t i = 0; i < 256; i++) {
        /* Gamma 2.2 ohne math.h: (i/255)^2.2 ~ (i/255)^2 * (i/255)^0.2,
         * hier einfach (i^2 * i^0.2) per Naeherung durch i^2 und i^3 Mischung */
        uint32_t v2 = i * i;                 /* 0..65025 */
        uint32_t v3 = v2 * i / 255u;         /* 0..65025 */
        uint32_t v  = (v2 * 4u + v3 * 1u) / 5u;   /* ~ Exponent 2.2 */
        gamma_tab[i] = (uint8_t)((v * maxv + 32512u) / 65025u);
    }
}

static inline void shift_row(const uint8_t *p)
{
    GPIO_TypeDef *gc = GPIOC, *gb = GPIOB;
    for (int x = 0; x < HUB75_W; x++) {
        uint32_t v = p[x];
        gc->BSRR = ((C_DATA | CLK) << 16) | (v & C_DATA);   /* R/B setzen, CLK low */
        gb->BSRR = (B_DATA << 16) | (v >> 4);                /* G1/G2 -> PB0/PB1    */
        gc->BSRR = CLK;                                      /* steigende Flanke    */
    }
}

static inline void set_addr(uint32_t r)
{
    GPIOC->BSRR = (C_ADDR << 16) | ((r & 1u) << 4) | (((r >> 2) & 1u) << 5);
    GPIOB->BSRR = (B_ADDR << 16) | (((r >> 1) & 1u) << 3) | (((r >> 3) & 1u) << 4) | (((r >> 4) & 1u) << 2);
}

static void hub75_isr(void)          /* wird von HardwareTimer (TIM6) aufgerufen */
{
    GPIOC->BSRR = OE;                                       /* dunkel        */
    GPIOB->BSRR = LAT;                                      /* uebernehmen   */
    set_addr(cur_row);
    GPIOB->BSRR = LAT << 16;
    GPIOC->BSRR = OE << 16;                                 /* leuchten      */

    TIM6->ARR = (BASE_US << cur_plane) - 1u;                /* BCM-Gewicht   */
    TIM6->CNT = 0;

    /* naechste Ebene vorbereiten, waehrend diese leuchtet */
    if (++cur_plane >= HUB75_BITS) {
        cur_plane = 0;
        cur_row = (cur_row + 1u) & (ROWS - 1u);
    }
    shift_row(fb[cur_plane][cur_row]);
}

static void delay_short(void) { for (volatile int i = 0; i < 4; i++) { } }
static void clk_pulse(void)   { GPIOC->BSRR = CLK; delay_short(); GPIOC->BSRR = CLK << 16; }

static void fm6126a_init(void)
{
    static const uint16_t REG1 = 0x7FFF;   /* Bits 15..0 = {0,1,1,...,1}  */
    static const uint16_t REG2 = 0x0040;   /* Bits 15..0 = {0,...,0,1,0,..}: Ausgang an */
    uint16_t regs[2] = { REG1, REG2 };
    int lat_from[2]  = { HUB75_W - 12, HUB75_W - 13 };

    GPIOC->BSRR = OE;
    for (int r = 0; r < 2; r++) {
        for (int l = 0; l < HUB75_W; l++) {
            uint32_t bit = (regs[r] >> (15 - (l % 16))) & 1u;
            GPIOC->BSRR = (C_DATA << 16) | (bit ? C_DATA : 0u);
            GPIOB->BSRR = (B_DATA << 16) | (bit ? B_DATA : 0u);
            if (l > lat_from[r]) GPIOB->BSRR = LAT;
            clk_pulse();
        }
        GPIOB->BSRR = LAT << 16;
    }
    GPIOC->BSRR = C_DATA << 16; GPIOB->BSRR = B_DATA << 16;
    for (int l = 0; l < HUB75_W; l++) clk_pulse();
    GPIOB->BSRR = LAT; clk_pulse(); GPIOB->BSRR = LAT << 16;
}

void hub75_init(void)
{
    RCC->AHBENR  |= RCC_AHBENR_GPIOBEN | RCC_AHBENR_GPIOCEN;
    RCC->APB1ENR |= RCC_APB1ENR_TIM6EN;
    (void)RCC->APB1ENR;

    /* Ausgaenge: Push-Pull, Speed "high" */
    for (int p = 0; p < 16; p++) {
        if (C_OUT & (1u << p)) {
            GPIOC->MODER   = (GPIOC->MODER & ~(3u << (2 * p))) | (1u << (2 * p));
            GPIOC->OSPEEDR |= (3u << (2 * p));
            GPIOC->OTYPER  &= ~(1u << p);
        }
        if (B_OUT & (1u << p)) {
            GPIOB->MODER   = (GPIOB->MODER & ~(3u << (2 * p))) | (1u << (2 * p));
            GPIOB->OSPEEDR |= (3u << (2 * p));
            GPIOB->OTYPER  &= ~(1u << p);
        }
    }
    GPIOC->BSRR = OE | ((C_DATA | CLK | C_ADDR) << 16);
    GPIOB->BSRR = (B_DATA | LAT | B_ADDR) << 16;

    build_gamma();
    hub75_clear();
#if HUB75_FM6126A_INIT
    fm6126a_init();
#endif

    /* TIM6 ueber die STM32duino-Klasse HardwareTimer: 1 Tick = 1 us */
    tim = new HardwareTimer(TIM6);
    tim->setPrescaleFactor(SystemCoreClock / 1000000u);
    tim->setOverflow(BASE_US, TICK_FORMAT);
    tim->attachInterrupt(hub75_isr);
    tim->resume();
}

void hub75_pixel(int x, int y, uint8_t r, uint8_t g, uint8_t b)
{
    if ((unsigned)x >= HUB75_W || (unsigned)y >= HUB75_H) return;
    uint8_t R = gamma_tab[r], G = gamma_tab[g], B = gamma_tab[b];
    int row = y & (ROWS - 1);
    int lo  = (y >= ROWS);                    /* untere Haelfte -> R2 G2 B2 */
    uint8_t rb = lo ? 2 : 0, bb = lo ? 3 : 1, gb = lo ? 5 : 4;
    uint8_t clr = (uint8_t)~((1u << rb) | (1u << bb) | (1u << gb));
    for (int k = 0; k < HUB75_BITS; k++) {
        uint8_t v = (uint8_t)((((R >> k) & 1u) << rb) | (((G >> k) & 1u) << gb) | (((B >> k) & 1u) << bb));
        uint8_t *p = &fb[k][row][x];
        *p = (uint8_t)((*p & clr) | v);       /* Byte-Zugriff ist atomar */
    }
}

void hub75_rect(int x0, int y0, int x1, int y1, uint8_t r, uint8_t g, uint8_t b)
{
    for (int y = y0; y <= y1; y++)
        for (int x = x0; x <= x1; x++)
            hub75_pixel(x, y, r, g, b);
}

void hub75_fill(uint8_t r, uint8_t g, uint8_t b) { hub75_rect(0, 0, HUB75_W - 1, HUB75_H - 1, r, g, b); }

void hub75_clear(void)
{
    uint8_t *p = &fb[0][0][0];
    for (unsigned i = 0; i < sizeof fb; i++) p[i] = 0;
}
