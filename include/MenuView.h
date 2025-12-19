#ifndef MENUVIEW_HH
#define MENUVIEW_HH

#include <Arduino.h>
#include <Adafruit_GFX.h>    // Core graphics library
#include <Adafruit_ST7735.h> // Hardware-specific librar
#include "Configuration.hh"
#include "MenuView.h"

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

class MenuView
{
public:
    MenuView(Adafruit_ST7735 * tft) : _tft(tft) {}
    void begin();
    void update();

private:
    Adafruit_ST7735 *_tft;
    void displayMenu();

    void refreschMenuContent();
    void clearMenuArea();
    void displaySelectMenuItem(int index, const char *title, const char *value, bool selected);
    void displayNumberMenuItem(int index, const char *title, int value, int minValue, int maxValue, bool selected);
};

#endif // MENUVIEW_HH