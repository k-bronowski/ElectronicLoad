#include "CurrentDriver.h"
#include "ElectronicLoad.h"

CurrentDriver::CurrentDriver(Adafruit_MCP4725* dac, ElectronicLoadModel* model) {
    _dac = dac;
    _model = model;
    _last_set_current_mA = 0;
}

void CurrentDriver::begin(int8_t address) { 
    _dac->begin(address);
    _dac->setVoltage(0, false); // Initialize DAC to 0V
}

void CurrentDriver::setCurrent(int32_t current_mA) {
    int16_t dac_value = map(current_mA, 0, 8000, 95, 4095);
        _last_set_current_mA = current_mA;
        _dac->setVoltage(dac_value, false);
}

void CurrentDriver::off() {
    setCurrent(0); // Set to 0 voltage
}

void CurrentDriver::process() {
    if(_model->state == STATE_ON) {
        setCurrent(_model->setCurrentInMills);
    } else {
        off();
    }
}
