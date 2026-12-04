#if 1
#include <Arduino.h>

const int tPB0 = PB0;
const int tPB3 = PB3;
volatile bool Zustand = false;

void isr_tB0() {
    Zustand = Zustand ? false : true;
    digitalWrite(PC0, (Zustand == 0) ? 0 : 1);
    digitalWrite(PC1, (Zustand == 0) ? 1 : 0);
}
void isr_tB3() {
    Zustand = Zustand ? false : true;
    digitalWrite(PC0, (Zustand == 0) ? 1 : 0);
    digitalWrite(PC1, (Zustand == 0) ? 0 : 1);
}

void setup() {
    pinMode(PC0, OUTPUT);
    pinMode(PC1, OUTPUT);
    pinMode(tPB0, INPUT_PULLDOWN);
    pinMode(tPB3, INPUT_PULLDOWN);
    attachInterrupt(digitalPinToInterrupt(tPB0), isr_tB0, RISING);
    attachInterrupt(digitalPinToInterrupt(tPB3), isr_tB3, RISING);

}

void loop() {

}
#endif
