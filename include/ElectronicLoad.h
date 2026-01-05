#ifndef ELECTRONICLOAD_H
#define ELECTRONICLOAD_H
#include <Arduino.h>
#include "ElectronicLoadModel.hh"
#include "MovingAverageFilter.hh"
#include "Configuration.hh"
#include "Menu.hh"
#include "CurrentDriver.h"
#include "Menu.hh"
#include "Measure.hh"
#include "FunDriver.hh"
#include "CurrentDriver.h"
#include "ElectronicLoadView.hh"

#define DELTA_MIN 1   // Minimum delta in mA
#define DELTA_MAX 1000 // Maximum delta in mA













class ElectronicLoad 
{
public:
    ElectronicLoad(

        ElectronicLoadModel * model, 
        CurrentDriver * currentDriver,
        Measure * measure,
        ElectronicLoadView * view,
        FunDriver * funDriver,
        Menu * menu

    ) : _model(model), 
        _currentDriver(currentDriver),
        _measure(measure),
        _view(view),
        _funDriver(funDriver),
        _menu(menu)

    {
        pinMode(OFF_PIN, OUTPUT);
        digitalWrite(OFF_PIN, LOW);
    }
    void setVoltageAndCurrent(uint16_t voltageInMillis, uint16_t currentInMillis);
    void setTemperature(uint8_t temperature);

    typedef void (*MenuOpenCallback)();

    void onRotateLeft();
    void onRotateRight();
    void onButtonLeft();
    void onButtonRight();
    void onButtonOnOff();
    void onEncoderPress();
    void on();
    void off();
    void toggle();
    void onProtection(uint8_t protection);
    void offProtection();
    void process();

private:
    ElectronicLoadModel *_model;
    CurrentDriver * _currentDriver;
    Measure * _measure;
    ElectronicLoadView * _view;
    FunDriver * _funDriver;
    Menu * _menu;




    uint32_t _startTimeinMillis = 0;
    MenuOpenCallback onMenuOpenCallback = nullptr;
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
};

#endif // ELECTRONICLOAD_H