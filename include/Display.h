#ifndef DISPLAY_H
#define DISPLAY_H

#include <Arduino.h>
#include <Adafruit_GFX.h>    // Core graphics library
#include <Adafruit_ST7735.h> // Hardware-specific library
#include "ElectronicLoad.h"
#include "Configuration.hh"
#include "Menu.hh"

// Color definitions
#define BLACK 0x0000
#define BLUE 0x001F
#define RED 0xF800
#define GREEN 0x07E0
#define CYAN 0x07FF
#define MAGENTA 0xF81F
#define YELLOW 0xFFE0
#define WHITE 0xFFFF
#define GRAY 0x7BEF
#define DARKGRAY 0x8410
#define DARKESTGRAY 0x4208
#define LIGHTGRAY 0xC618

#define MENU_X 9
#define MENU_Y 9
#define MENU_WIDTH 152
#define MENU_HEIGHT 120

class Display {
public:
    Display(ElectronicLoadModel *model, Menu* menu);
    void begin();
    void update();

private:
    Adafruit_ST7735 _tft;
    ElectronicLoadModel *_model;
    Menu* _menu;
    int _prevDeltaIndex = -1;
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
    void displayMenu();
    void displaySelectMenuItem(int index, const char* title, const char* value, bool selected);
    void displayNumberMenuItem(int index, const char* title, int value, int minValue, int maxValue, bool selected);
    unsigned long _lastUpdateTime = 0;
    void displayValueWithUnit(uint32_t value, const char* unit, int x, int y, uint16_t color, int textSize);

};

#endif // DISPLAY_H