#include "Configuration.hh"

#ifndef ELECTRONIC_LOAD_VIEW_H
#define ELECTRONIC_LOAD_VIEW_H

#include <Arduino.h>
#include <Adafruit_GFX.h>    // Core graphics library
#include <Adafruit_ST7735.h> // Hardware-specific library
#include "ElectronicLoadModel.hh"
#include "Configuration.hh"
#include "Menu.hh"

// #define UPDATE_LAYOUT (1 << 0)
// #define UPDATE_CURSOR (1 << 1)
// #define UPDATE_VALUE (1 << 2)
// #define UPDATE_PROTECTION (1 << 3)
// #define UPDATE_ON_OFF (1 << 4)
// #define UPDATE_MODE_STATUS (1 << 5)
// #define UPDATE_ALL_FLAGS 0b111111

#define CHAR_WIDTH 5
#define CHAR_HEIGHT 7
#define CHAR_GAP 1
#define CHAR_BOTTOM_GAP 1
#define CHAR_BLOCK_WIDTH (CHAR_WIDTH + CHAR_GAP)
#define CHAR_BLOCK_HEIGHT (CHAR_HEIGHT + CHAR_BOTTOM_GAP)
#define TEXT_SIZE_SMALL 1
#define TEXT_SIZE_LARGE 2

/* Layout */
#define HEADER_HEIGHT 22
#define FOOTER_HEIGHT 23
#define MEASURE_PANEL_WIDTH 115
#define MEASURE_PANEL_HEIGHT DISPLAY_HEIGHT - HEADER_HEIGHT - FOOTER_HEIGHT

#define GRID_LINE_COLOR GRAY

#define STATUS_INDICATOR_WIDTH 41
#define STATUS_INDICATOR_HEIGHT 20

#define MODE_VALUE_X 0
#define MODE_VALUE_Y 0

#define ON_OFF_STATUS_X 119
#define ON_OFF_STATUS_Y 26

#define PROTECTON_STATUS_X 119
#define PROTECTON_STATUS_Y 48



#define INPUT_VALUE_X 50
#define INPUT_VALUE_Y 2
#define INPUT_VALUE_TEXT_SIZE TEXT_SIZE_LARGE
#define INPUT_VALUE_COLOR ST7735_WHITE

#define VOLTAGE_VALUE_X 0
#define VOLTAGE_VALUE_Y 27
#define VOLTAGE_VALUE_TEXT_SIZE TEXT_SIZE_LARGE
#define VOLTAGE_VALUE_COLOR RED

#define CURRENT_VALUE_X 0
#define CURRENT_VALUE_Y 47
#define CURRENT_VALUE_TEXT_SIZE TEXT_SIZE_LARGE
#define CURRENT_VALUE_COLOR ST7735_CYAN

#define POWER_VALUE_X 0
#define POWER_VALUE_Y 67
#define POWER_VALUE_TEXT_SIZE TEXT_SIZE_LARGE
#define POWER_VALUE_COLOR GREEN

#define RESISTANCE_VALUE_X 0
#define RESISTANCE_VALUE_Y 87
#define RESISTANCE_VALUE_TEXT_SIZE TEXT_SIZE_LARGE
#define RESISTANCE_VALUE_COLOR YELLOW

#define TOTAL_ENERGY_VALUE_X 0
#define TOTAL_ENERGY_VALUE_Y 115
#define TOTAL_ENERGY_VALUE_TEXT_SIZE TEXT_SIZE_SMALL
#define TOTALENERGY_VALUE_COLOR ST7735_ORANGE

#define CAPACITY_VALUE_X 0
#define CAPACITY_VALUE_Y 110
#define CAPACITY_VALUE_COLOR ST7735_ORANGE

#define RUNTIME_VALUE_X (DISPALY_WIDTH - (8 * CHAR_BLOCK_WIDTH))
#define RUNTIME_VALUE_Y 115
#define RUNTIME_VALUE_TEXT_SIZE TEXT_SIZE_SMALL
#define RUNTIME_VALUE_COLOR ST7735_WHITE

#define TEMPERATURE_VALUE_X 117
#define TEMPERATURE_VALUE_Y 74  
#define TEMPERATURE_VALUE_TEXT_SIZE TEXT_SIZE_SMALL
#define TEMPERATURE_VALUE_COLOR ST7735_WHITE

class ElectronicLoadView
{
public:
    ElectronicLoadView(ElectronicLoadModel *model, Adafruit_ST7735 *tft) : _tft(tft), _model(model)
    {
    }
    void begin();
    void redraw();
    void redrawAll();

private:
    Adafruit_ST7735 *_tft;
    ElectronicLoadModel *_model;
    int _prevDeltaIndex = -1;
    boolean _menuVisible = true;
    void drawLayout();
    void displaySetCurrentValue();
    void displayVoltageValue();
    void displayCurrentValue();
    void displayPowerValue();
    void displayResistanceValue();
    void displayTemperatureValue();
    void drawStateStatus();
    void displayCursor(uint8_t textStartX, uint8_t textStartY, uint8_t textSize);
    void drawModeStatus();
    void displayTotalEnergyValue();
    void displayRuntimeValue();

    unsigned long _lastUpdateTime = 0;
    void displayValueWithUnit(uint32_t value, const char *unit, int x, int y, int textSize, uint16_t color);
    void drawStatusIndycator(int x, int y, uint16_t fgColor,  uint16_t bgColor, const char *label);
};

#endif // DISPLAY_H