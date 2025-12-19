#include <Arduino.h>
#include <Adafruit_GFX.h>    // Core graphics library
#include <Adafruit_ST7735.h> // Hardware-specific librar
#include "Configuration.hh"
#include "MenuView.h"


void MenuView::displayMenu()
{
    _tft->drawRect(MENU_FRAME_X, MENU_FRAME_Y, MENU_FRAME_WIDTH, MENU_FRAME_HEIGHT, MENU_FRAME_COLOR);
    _tft->fillRect(MENU_X, MENU_Y, MENU_WIDTH, MENU_HEIGHT, MENU_BACKGROUND_COLOR);

    refreschMenuContent();
}

void MenuView::clearMenuArea()
{
    _tft->fillRect(MENU_FRAME_X, MENU_FRAME_Y, MENU_FRAME_WIDTH, MENU_FRAME_HEIGHT, MENU_BACKGROUND_COLOR);
}

void MenuView::refreschMenuContent()
{
    
        // for (int i = 0; i < MENU_NUM_ITEMS; i++)
        // {
        //     MenuItem *item = _menu->menuItems[i];
        //     int selectedIndex = _menu->selectedIndex;
        //     if (item->type == MENU_ITEM_TYPE_SELECT)
        //     {
        //         MenuItemSelect *selectItem = static_cast<MenuItemSelect *>(item);
        //         //const char *valueStr = selectItem->options[selectItem->currentValue].text;
        //         displaySelectMenuItem(i, selectItem->title, selectItem->valueString(), (i == selectedIndex));
        //     }
        //     else if (item->type == MENU_ITEM_TYPE_NUMBER)
        //     {
        //         MenuItemNumber *numberItem = static_cast<MenuItemNumber *>(item);
        //         displayNumberMenuItem(i, numberItem->title, numberItem->currentValue, numberItem->minValue, numberItem->maxValue, (i == selectedIndex));
        //     }
        // }
    }

void MenuView::displaySelectMenuItem(int index, const char *title, const char *value, bool selected)
{
    _tft->setCursor(MENU_ITEM_X, MENU_ITEM_Y + index * 15);
    _tft->setTextSize(1);
    _tft->setTextColor(selected ? MENU_ITEM_COLOR_ACTIVE : MENU_ITEM_COLOR_INACTIVE, MENU_BACKGROUND_COLOR);
    _tft->print(title);
    _tft->print(": ");
    _tft->print(value);
}

void MenuView::displayNumberMenuItem(int index, const char *title, int value, int minValue, int maxValue, bool selected)
{
    _tft->setCursor(MENU_ITEM_X, MENU_ITEM_Y + index * 15);
    _tft->setTextSize(1);
    _tft->setTextColor(selected ? MENU_ITEM_COLOR_ACTIVE : MENU_ITEM_COLOR_INACTIVE, MENU_BACKGROUND_COLOR);
    _tft->print(title);
    _tft->print(": ");
    _tft->print(value);
}