#ifndef DISPLAY_H
#define DISPLAY_H

#include <Arduino.h>
#include <Adafruit_GFX.h>    // Core graphics library
#include <Adafruit_ST7735.h> // Hardware-specific library
#include "ElectronicLoadModel.hh"
#include "Configuration.hh"
#include "Menu.hh"

#define UPDATED_LAYOUT (1 << 0)
#define UPDATED_CURSOR (1 << 1)
#define UPDATED_VALUE (1 << 2)
#define UPDATED_PROTECTION (1 << 3)
#define UPDATED_ON_OFF (1 << 4)
#define UPDATED_MODE_STATUS (1 << 5)
#define UPDATED_ALL_FLAGS 0b11111






class Display {
public:
    Display(ElectronicLoadModel *model, Menu* menu, ElectronicLoadSettings* settings, Adafruit_ST7735* tft) : _tft(tft), _model(model), _menu(menu), _settings(settings)
    {}
    void begin();
    void update();

private:
    Adafruit_ST7735 * _tft;
    ElectronicLoadModel *_model;
    ElectronicLoadSettings * _settings;
    Menu* _menu;
    int _prevDeltaIndex = -1;
    boolean _menuVisible = true;
    void drawLayout();
    void displaySetCurrentValue();
    void displayVoltageValue();
    void displayCurrentValue();
    void displayPowerValue();
    void displayResistanceValue();
    void displayTemperatureValue();
    void displayOnOffStatus();
    void displayCursor();
    void displayProtectionStatus();
    void displayModeStatus();
    void displayTotalEnergyValue();
    void displayRuntimeValue();
    
    unsigned long _lastUpdateTime = 0;
    void displayValueWithUnit(uint32_t value, const char* unit, int x, int y, uint16_t color, int textSize);

};

#endif // DISPLAY_H