#include "FunDriver.hh"

void FunDriver::begin() {
    pinMode(FUN_PIN, OUTPUT);
    analogWrite(FUN_PIN, 0); // Start with fan off
}

void FunDriver::setTemperature(uint8_t temperature) {
    if(temperature > 80) {
        setSpeeed(255);
    } else if(temperature >= (40 + FUN_HISTERESIS)) {
        setSpeeed(map(temperature, 40, 80, 128, 255));
    } else if(temperature < (40 - FUN_HISTERESIS)) {
        setSpeeed(0);
    }
}

void FunDriver::setSpeeed(uint8_t speed) {
    analogWrite(FUN_PIN, speed);
}

void FunDriver::testFun() {
    setSpeeed(128);
    delay(2000);
    setSpeeed(0);
}