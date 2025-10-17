#ifndef ELECTRONICLOAD_H
#define ELECTRONICLOAD_H
#include <Arduino.h>
#include "MovingAverageFilter.hh"

#define I_MAX 8   // Maximum current in A
#define U_MAX 30  // Maximum voltage in V
#define P_MAX 120 // Maximum power in W
#define DELTA_MIN 1   // Minimum delta in mA
#define DELTA_MAX 1000 // Maximum delta in mA
#define NUM_VOLTAGE_READINGS 10
#define NUM_CURRENT_READINGS 10

struct ElectronicLoadModel
{
    float voltage;
    float current;
    float averageCurrent;
    float averageVoltage;
    float power;
    float resistance;
    uint8_t temperature;
    int16_t setCurrent;
    int16_t delta;
    boolean on;
    
};

class ElectronicLoad
{
public:
    ElectronicLoad(ElectronicLoadModel *model);
    void setVoltage(float voltage);
    void setCurrent(float current);
    void setTemperature(float temperature);

    void onRotateLeft();
    void onRotateRight();
    void onButtonLeft();
    void onButtonRight();
    void onButtonOnOff();

private:
    ElectronicLoadModel *_model;
    void computePower();
    void computeResistance();
    MovingAverageFilter<float, NUM_CURRENT_READINGS> currentFilter;
    MovingAverageFilter<float, NUM_VOLTAGE_READINGS> voltageFilter;
};

#endif // ELECTRONICLOAD_H