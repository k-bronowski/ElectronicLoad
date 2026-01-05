#ifndef ELECTRONIC_LOAD_VIEW_H
#define ELECTRONIC_LOAD_VIEW_H

#include <Arduino.h>
#include <Adafruit_GFX.h>    // Core graphics library
#include <Adafruit_ST7735.h> // Hardware-specific library
#include "ElectronicLoadModel.hh"
#include "Configuration.hh"
#include "Menu.hh"

#define UPDATE_LAYOUT (1 << 0)
#define UPDATE_CURSOR (1 << 1)
#define UPDATE_VALUE (1 << 2)
#define UPDATE_PROTECTION (1 << 3)
#define UPDATE_ON_OFF (1 << 4)
#define UPDATE_MODE_STATUS (1 << 5)
#define UPDATE_ALL_FLAGS 0b11111

class ElectronicLoadView
{
public:
    ElectronicLoadView(ElectronicLoadModel *model, Adafruit_ST7735 *tft) : _tft(tft), _model(model)
    {
    }
    void updateLayout()
    {
        toUpdateFlags |= UPDATE_LAYOUT;
    };
    void updateCursor()
    {
        toUpdateFlags |= UPDATE_CURSOR;
    };
    void updateValue()
    {
        toUpdateFlags |= UPDATE_VALUE;
    };
    void updateProtectionStatus()
    {
        toUpdateFlags |= UPDATE_PROTECTION;
    };
    void updateOnOffStatus()
    {
        toUpdateFlags |= UPDATE_ON_OFF;
    };
    void updateModeStatus()
    {
        toUpdateFlags |= UPDATE_MODE_STATUS;
    };
    void updateAll()
    {
        toUpdateFlags = UPDATE_ALL_FLAGS;
    };
    void begin();
    void redraw();

private:
    Adafruit_ST7735 *_tft;
    ElectronicLoadModel *_model;
    uint8_t toUpdateFlags = UPDATE_ALL_FLAGS;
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
    void displayValueWithUnit(uint32_t value, const char *unit, int x, int y, uint16_t color, int textSize);
};

#endif // DISPLAY_H