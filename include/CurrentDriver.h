#ifndef CURRENT_DRIVER_H
#define CURRENT_DRIVER_H
#include <Arduino.h>
#include <Adafruit_MCP4725.h> // DAC library
#include "ElectronicLoadModel.hh"


class CurrentDriver {
public:
    CurrentDriver(Adafruit_MCP4725* dac, ElectronicLoadModel* model);
    void begin(int8_t address = 0x60);
    void setCurrent(int32_t current_mA);
    void off();
    void process();
private:
    Adafruit_MCP4725* _dac;
    ElectronicLoadModel* _model;
    int16_t _current_mA;
    int16_t _last_set_current_mA;
};

#endif // CURRENT_DRIVER_H
