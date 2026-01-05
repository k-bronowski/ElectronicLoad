#ifndef MEASURE_H
#define MEASURE_H
#include <Arduino.h>
#include <Adafruit_ADS1X15.h>
#include "Configuration.hh"

#define FOR_0V_VALUE 0
#define FOR_05_V_VALUE 295
#define FOR_2V_VALUE 1238
#define FOR_5V_VALUE 3126
#define FOR_10V_VALUE 6274
#define FOR_20V_VALUE 12561
#define FOR_30V_VALUE 18861

#define FOR_0A_VALUE 0
#define FOR_1A_VALUE 3250
#define FOR_2A_VALUE 6456
#define FOR_3A_VALUE 9715
#define FOR_4A_VALUE 13009
#define FOR_5A_VALUE 16295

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