#include <Arduino.h>
#include <Adafruit_GFX.h>    // Core graphics library
#include <Adafruit_ST7735.h> // Hardware-specific librar
#include "Configuration.hh"
#include "MenuView.h"
#include "Menu.hh"


void MenuView::displayMenu()
{
    _tft->drawRect(MENU_FRAME_X, MENU_FRAME_Y, MENU_FRAME_WIDTH, MENU_FRAME_HEIGHT, MENU_FRAME_COLOR);
    _tft->fillRect(MENU_X, MENU_Y, MENU_WIDTH, MENU_HEIGHT, MENU_BACKGROUND_COLOR);
    _tft->drawFastHLine(MENU_X, MENU_FRAME_HEIGHT - 12, MENU_WIDTH, MENU_FRAME_COLOR);

    _tft->setTextSize(1);
    _tft->setTextColor(ST7735_CYAN, MENU_BACKGROUND_COLOR);
    _tft->setCursor(MENU_ITEM_X, MENU_FRAME_HEIGHT - 8);
    _tft->print("START/STOP to exit");

    refreschMenuContent();
}

void MenuView::clearMenuArea()
{
    _tft->fillRect(MENU_FRAME_X, MENU_FRAME_Y, MENU_FRAME_WIDTH, MENU_FRAME_HEIGHT, MENU_BACKGROUND_COLOR);
}

void MenuView::refreschMenuContent()
{
        _tft->setTextSize(1);
       for(int i = 0, lineIndex = 0; i < NUM_SETTINGS; i++) {
            MenuModelItem item = _menuModel->items[i];
            if(item.active) {
                drawMenuItem(lineIndex, item, _menuModel->selectedIndex == i);
                lineIndex++;
            } 
        }
    }
void MenuView::drawMenuItem(uint8_t lineNumber, MenuModelItem &item, bool selected)
{
    _tft->setCursor(MENU_ITEM_X, MENU_ITEM_Y + lineNumber * 15);
    _tft->setTextColor(selected ? MENU_ITEM_COLOR_ACTIVE : MENU_ITEM_COLOR_INACTIVE, MENU_BACKGROUND_COLOR);
    _tft->print(item.label);
    _tft->print(": ");
    _tft->print(item.value);
}