#ifndef MEASURE_H
#define MEASURE_H
#include <Arduino.h>
#include <Adafruit_ADS1X15.h>
#include "Configuration.hh"

class Measure {
public:
    Measure(Adafruit_ADS1115 *ads);
    void begin(int8_t address = 0x48);
    uint16_t getVoltageInMills();
    uint16_t getCurrentInMills();
    int getTemperature();

private:
    Adafruit_ADS1115 * _adc;    
};

#endif