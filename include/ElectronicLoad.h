#ifndef ELECTRONICLOAD_H
#define ELECTRONICLOAD_H
#include <Arduino.h>
#include "MovingAverageFilter.hh"
#include "Configuration.hh"
#include "Menu.hh"

#define DELTA_MIN 1   // Minimum delta in mA
#define DELTA_MAX 1000 // Maximum delta in mA

#define PROTECTION_NONE 0
#define OVER_CURRENT_PROTECTION 1
#define OVER_TEMPERATURE_PROTECTION 2
#define OVER_VOLTAGE_PROTECTION 3
#define OVER_POWER_PROTECTION 4





#define UPDATED_LAYOUT (1 << 0)
#define UPDATED_CURSOR (1 << 1)
#define UPDATED_VALUE (1 << 2)
#define UPDATED_PROTECTION (1 << 3)
#define UPDATED_ON_OFF (1 << 4)
#define UPDATED_MODE_STATUS (1 << 5)
#define UPDATED_ALL_FLAGS 0b11111

struct ElectronicLoadModel
{
    uint16_t voltageInMills;
    uint16_t currentInMills;
    uint32_t power;
    uint16_t resistance;
    uint8_t temperature;
    uint32_t value;
    uint16_t setCurrentInMills;
    uint32_t maxValue;
    int16_t delta;
    boolean on;
    uint8_t protection = PROTECTION_NONE;
    uint8_t updatedFlags;
    //uint8_t mode = CC_MODE;
    uint16_t runtimeInMillis = 0;
    uint32_t totalEnergyInMilliwatMillis = 0;
    boolean menuActive = false;    
};

class ElectronicLoad : public UserInputHandler
{
public:
    ElectronicLoad(ElectronicLoadModel * model, ElectronicLoadSettings * settings);
    void setVoltageAndCurrent(uint16_t voltageInMillis, uint16_t currentInMillis);
    void setTemperature(uint8_t temperature);

    // void onRotateLeft();
    // void onRotateRight();
    // void onButtonLeft();
    // void onButtonRight();
    // void onButtonOnOff();
    // void onEncoderPress();
    void on();
    void off();
    void toggle();
    void onProtection(uint8_t protection);
    void offProtection();

private:
    ElectronicLoadModel *_model;
    ElectronicLoadSettings * _settings;
    uint32_t _startTimeinMillis = 0;
    void computePower();
    void computeResistance();
    void computeSetCurrent();
    void toggelMode();
    void setConstantCurrentMode();
    void setConstantPowerMode();
    void setConstantResistanceMode();
    void computeRuntime();
    void computeTotalEnergy();
    void menuOn();
    void menuOff();

    
};

#endif // ELECTRONICLOAD_H