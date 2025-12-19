#ifndef ELECTRONICLOAD_H
#define ELECTRONICLOAD_H
#include <Arduino.h>
#include "ElectronicLoadModel.hh"
#include "MovingAverageFilter.hh"
#include "Configuration.hh"
#include "Menu.hh"
#include "CurrentDriver.h"
#include "Menu.hh"
#include "Display.h"
#include "Measure.hh"
#include "FunDriver.hh"
#include "CurrentDriver.h"

#define DELTA_MIN 1   // Minimum delta in mA
#define DELTA_MAX 1000 // Maximum delta in mA













class ElectronicLoad 
{
public:
    ElectronicLoad(

        ElectronicLoadModel * model, 
        ElectronicLoadSettings * settings,
        CurrentDriver * currentDriver,
        Measure * measure,
        Display * display,
        FunDriver * funDriver,
        Menu * menu

    ) : _model(model), 
        _settings(settings),
        _currentDriver(currentDriver),
        _measure(measure),
        _display(display),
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
    ElectronicLoadSettings * _settings;
    CurrentDriver * _currentDriver;
    Measure * _measure;
    Display * _display;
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
    void menuOff();

    
};

#endif // ELECTRONICLOAD_H