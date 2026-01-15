#ifndef ELECTRONICLOADMODEL_HH
#define ELECTRONICLOADMODEL_HH

#include <Arduino.h>
#include "Configuration.hh"

// #define PROTECTION_NONE 0
// #define OVER_CURRENT_PROTECTION 1
// #define OVER_TEMPERATURE_PROTECTION 2
// #define OVER_VOLTAGE_PROTECTION 3
// #define OVER_POWER_PROTECTION 4

#define STATE_OFF 0
#define STATE_ON 1
#define STATE_PAUSE 2
#define STATE_OCP 3
#define STATE_OVP 4
#define STATE_OPP 5
#define STATE_OTP 6

#define CC_MODE 0
#define CP_MODE 1
#define CR_MODE 2
#define NUM_MODES 3

#define TRANSIENT_MODE_OFF 0
#define TRANSIENT_MODE_ON_INT 1
#define TRANSIENT_MODE_ON_EXT 2
#define NUM_TRANSIENT_MODES 3


#define VALUE_CHANGED (1 << 0)
#define CURSOR_CHANGED (1 << 1)
#define MEASURES_CHANGED (1 << 2)
#define STATE_CHANGED (1 << 3)
#define MODE_CHANGED (1 << 4)
//#define UPDATE_MODE_STATUS (1 << 5)
#define LAYOUT_CHANGED (1 << 7)
#define ALL_CHANGED 0xFF

struct ElectronicLoadModel
{
    int32_t voltageInMills = 0;
    int32_t currentInMills = 0;
    int32_t power = 0;
    int32_t resistance = 0;
    uint8_t temperature = 0;
    int32_t value = 0;
    int32_t maxValue = MAX_CURRENT_MILLS;
    int32_t minValue = 0;
    int32_t setCurrentInMills = 0;    
    int16_t delta = 100;
    uint8_t mode = CC_MODE;
    uint8_t state = STATE_OFF;
    uint8_t transientMode = TRANSIENT_MODE_OFF;
    uint32_t runtimeInMillis = 0;
    uint32_t totalEnergyInMilliwatMillis = 0;  
    uint8_t changes = ALL_CHANGED; 
};

extern ElectronicLoadModel electronicLoadModel;

#endif // ELECTRONICLOADMODEL_HH