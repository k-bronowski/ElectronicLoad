#ifndef ELECTRONICLOADMODEL_HH
#define ELECTRONICLOADMODEL_HH

#include <Arduino.h>
#include "Configuration.hh"

#define PROTECTION_NONE 0
#define OVER_CURRENT_PROTECTION 1
#define OVER_TEMPERATURE_PROTECTION 2
#define OVER_VOLTAGE_PROTECTION 3
#define OVER_POWER_PROTECTION 4

#define CC_MODE 0
#define CP_MODE 1
#define CR_MODE 2

struct ElectronicLoadModel
{
    uint16_t voltageInMills = 0;
    uint16_t currentInMills = 0;
    uint32_t power = 0;
    uint16_t resistance = 0;
    uint8_t temperature = 0;
    int32_t value = 0;
    uint16_t setCurrentInMills = 0;
    uint32_t maxValue = MAX_CURRENT_MILLS;
    int16_t delta = 100;
    bool on = false;
    uint8_t protection = PROTECTION_NONE;
    uint8_t mode = CC_MODE;
    uint16_t runtimeInMillis = 0;
    uint32_t totalEnergyInMilliwatMillis = 0;   
};

extern ElectronicLoadModel electronicLoadModel;

#endif // ELECTRONICLOADMODEL_HH