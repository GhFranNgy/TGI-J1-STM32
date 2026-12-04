#if 0
#include <Arduino.h>

const int tPB0 = PB0;
volatile int Zustand = 0;

void isr_tB0() {
    Zustand = (Zustand == 0) ? 1 : 0;
    digitalWrite(PC0, (Zustand == 0) ? 0 : 1);
    digitalWrite(PC1, (Zustand == 0) ? 1 : 0);
}

void setup() {
    pinMode(PC0, OUTPUT);
    pinMode(PC1, OUTPUT);
    pinMode(tPB0, INPUT_PULLDOWN);
    attachInterrupt(digitalPinToInterrupt(tPB0), isr_tB0, FALLING);
}

void loop() {

}
#endif
