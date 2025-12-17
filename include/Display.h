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

#define DISPALY_WIDTH 160
#define DISPLAY_HEIGHT 128


#define MENU_WIDTH 150
#define MENU_HEIGHT 118
#define MENU_FRAME_THICKNESS 1
#define MENU_FRAME_COLOR ST77XX_WHITE
#define MENU_BACKGROUND_COLOR ST77XX_BLACK
#define MENU_LEFT_PADDING 5
#define MENU_TOP_PADDING 5
#define MENU_ITEM_COLOR_ACTIVE ST7735_WHITE
#define MENU_ITEM_COLOR_INACTIVE GRAY


#define MENU_X ((DISPALY_WIDTH - MENU_WIDTH) / 2)
#define MENU_Y ((DISPLAY_HEIGHT - MENU_HEIGHT) / 2)
#define MENU_FRAME_X (MENU_X - MENU_FRAME_THICKNESS)
#define MENU_FRAME_Y (MENU_Y - MENU_FRAME_THICKNESS)
#define MENU_FRAME_WIDTH (MENU_WIDTH + 2 * MENU_FRAME_THICKNESS)
#define MENU_FRAME_HEIGHT (MENU_HEIGHT + 2 * MENU_FRAME_THICKNESS)
#define MENU_ITEM_X (MENU_X + MENU_LEFT_PADDING)
#define MENU_ITEM_Y (MENU_Y + MENU_TOP_PADDING)

class Display {
public:
    Display(ElectronicLoadModel *model, Menu* menu, ElectronicLoadSettings* settings);
    void begin();
    void update();

private:
    Adafruit_ST7735 _tft;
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
    void displayMenu();
    void refreschMenuContent();
    void clearMenuArea();
    void displaySelectMenuItem(int index, const char* title, const char* value, bool selected);
    void displayNumberMenuItem(int index, const char* title, int value, int minValue, int maxValue, bool selected);
    unsigned long _lastUpdateTime = 0;
    void displayValueWithUnit(uint32_t value, const char* unit, int x, int y, uint16_t color, int textSize);

};

#endif // DISPLAY_H