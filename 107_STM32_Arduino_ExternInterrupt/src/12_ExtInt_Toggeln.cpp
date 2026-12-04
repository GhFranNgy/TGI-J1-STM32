#if 0
#include <Arduino.h>

const int tPC13 = PC13;
volatile bool ledZustand = LOW;

void isr_tC13(){
    bool ledZustand = digitalRead(PC0);
    digitalWrite(PC0, ledZustand ? LOW : HIGH);
}

void setup() {
    pinMode(PC0, OUTPUT);
    pinMode(tPC13, INPUT);
    attachInterrupt(digitalPinToInterrupt(tPC13), isr_tC13, FALLING);
}

void loop() {

}

#endif
