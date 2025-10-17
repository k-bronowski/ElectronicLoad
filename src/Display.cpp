#include "Display.h"

#define UPDATE_INTERVAL 500 // Update interval in milliseconds

Display::Display(Adafruit_ST7735 *tft, ElectronicLoadModel *model)
{
    _tft = tft;
    _model = model;
}

void Display::begin()
{
    _tft->initR(INITR_BLACKTAB); // Initialize a ST7735S chip, black tab
    _tft->fillScreen(ST77XX_BLACK);
    _tft->setRotation(1); // Set rotation to 1 (landscape mode)
    drawLayout();
}

void Display::update()
{
    if(millis() - _lastUpdateTime < UPDATE_INTERVAL) {
        return; // Not enough time has passed, skip update
    } 
    _lastUpdateTime = millis();

    displayVoltageValue();
    displayCurrentValue();
    displayPowerValue();
    displayTemperatureValue();
    displaySetCurrentValue();
    displayOnOffStatus();
    displayCursor();

    // display the mAh value
    _tft->setTextSize(1); // Set text size. Goes from 0 (the smallest) to 20 (very big)
    _tft->setCursor(0, 65);
    _tft->setTextColor(ST7735_WHITE, ST7735_BLACK); // Set color of text. We are using custom font so there is no background color supported
    _tft->println("---");                           // tft.println(mAh_str);
    _tft->setCursor(60, 65);
    _tft->print(" mAh");

    // display the mWh value
    _tft->setTextSize(1); // Set text size. Goes from 0 (the smallest) to 20 (very big)
    _tft->setCursor(0, 80);
    _tft->setTextColor(ST7735_WHITE, ST7735_BLACK); // Set color of text. We are using custom font so there is no background color supported
    _tft->println("---");                           // tft.println(energy_mWh_str);
    _tft->setCursor(60, 80);
    _tft->print(" mWh");

    // display the resistance value
    _tft->setTextSize(1); // Set text size. Goes from 0 (the smallest) to 20 (very big)
    _tft->setCursor(0, 95);
    _tft->setTextColor(ST7735_WHITE, ST7735_BLACK); // Set color of text. We are using custom font so there is no background color supported
    _tft->println("---");                           // tft.println(ohm_str);
    _tft->setCursor(65, 95);
    _tft->print("Ohm");
}

void Display::drawLayout()
{

    // Draw line:
    _tft->drawLine(110, 105, 0, 105, ST7735_GREEN); // Draw line (x0,y0,x1,y1,color)
    _tft->drawLine(110, 128, 110, 0, ST7735_GREEN); // Draw line (x0,y0,x1,y1,color)
    _tft->drawLine(110, 60, 0, 60, ST7735_GREEN);   // Draw line (x0,y0,x1,y1,color)
    _tft->drawLine(110, 106, 0, 106, ST7735_GREEN); // Draw line (x0,y0,x1,y1,color)
    _tft->drawLine(110, 61, 0, 61, ST7735_GREEN);   // Draw line (x0,y0,x1,y1,color)
    _tft->drawLine(110, 76, 0, 76, ST7735_GREEN);   // Draw line (x0,y0,x1,y1,color)
    _tft->drawLine(110, 91, 0, 91, ST7735_GREEN);   // Draw line (x0,y0,x1,y1,color)

    // Draw the thermometer symbol
    int x = 110;
    int y = 15;
    _tft->drawRect(x + 8, y - 10, 5, 20, ST7735_WHITE);
    _tft->fillRect(x + 9, y - 2, 3, 7, ST7735_RED);
    _tft->fillCircle(x + 10, y + 10, 4, ST7735_RED);
    _tft->drawCircle(x + 10, y + 10, 5, ST7735_WHITE);
    _tft->drawLine(124, 7, 126, 7, ST7735_WHITE);   // Draw line (x0,y0,x1,y1,color)
    _tft->drawLine(124, 10, 126, 10, ST7735_WHITE); // Draw line (x0,y0,x1,y1,color)
    _tft->drawLine(124, 13, 126, 13, ST7735_WHITE); // Draw line (x0,y0,x1,y1,color)
    _tft->drawLine(124, 16, 126, 16, ST7735_WHITE); // Draw line (x0,y0,x1,y1,color)

    // Draw the degree symbol
    _tft->fillCircle(x + 25, y - 3, 2, ST7735_WHITE);
    _tft->drawCircle(x + 25, y - 3, 1, ST7735_BLACK);

    _tft->setCursor(140, 17);
    _tft->setTextColor(ST7735_WHITE, ST7735_BLACK); // Set color of text. We are using custom font so there is no background color supported
    _tft->setTextSize(2);                           // Set text size. Goes from 0 (the smallest) to 20 (very big)
    _tft->print("C");

    _tft->setCursor(115, 85);
    _tft->setTextColor(ST7735_WHITE, ST7735_BLACK); // Set color of text. We are using custom font so there is no background color supported
    _tft->setTextSize(1);                           // Set text size. Goes from 0 (the smallest) to 20 (very big)
    _tft->print("OTP");
}

void Display::displayVoltageValue()
{
    displayValueWithUnit(_model->averageVoltage, "V", 0, 0, ST7735_YELLOW, 2);
}

//     _tft->setCursor(0, 0);
//     _tft->setTextColor(ST7735_YELLOW, ST7735_BLACK); // Set color of text. We are using custom font so there is no background color supported
//     _tft->setTextSize(2);
//     char voltage_str[10];
//     if (_model->averageVoltage > 10.0)
//     {
//         dtostrf(_model->averageVoltage, 5, 3, voltage_str); // Limit to 3 digits after the decimal point
//     }
//     else
//     {
//         _tft->print(" ");
//         dtostrf(_model->averageVoltage, 4, 3, voltage_str); // Keep 3 digits after the decimal point
//     }

//                                // Set text size. Goes from 0 (the smallest) to 20 (very big)
//     _tft->print(voltage_str);
//     _tft->print("  ");
//     _tft->setCursor(80, 0);
//     _tft->print(" V");
// }

void Display::displayCurrentValue()
{
    displayValueWithUnit(_model->averageCurrent, "A", 0, 20, ST7735_CYAN, 2);
    char current_str[10];
    // dtostrf(current / 1000.0, 4, 3, current_str);
    // dtostrf(_model->current, 4, 3, current_str);
    // _tft->setCursor(0, 20);
    // _tft->setTextColor(ST7735_CYAN, ST7735_BLACK); // Set color of text. We are using custom font so there is no background color supported
    // _tft->setTextSize(2);                          // Set text size. Goes from 0 (the smallest) to 20 (very big)
    // _tft->print(current_str);
    // _tft->print("  ");
    // _tft->setCursor(80, 20);
    // _tft->print(" A");
}

void Display::displayPowerValue()
{

    displayValueWithUnit(_model->power, "W", 0, 40, ST7735_MAGENTA, 2);
    // char power_str[10];
    // if (_model->power > 10.0)
    // {
    //     dtostrf(_model->power, 5, 2, power_str); // Limit to 2 digits after the decimal point
    // }
    // else
    // {
    //     dtostrf(_model->power, 4, 3, power_str); // Keep 3 digits after the decimal point
    // }
    // _tft->setTextSize(2); // Set text size. Goes from 0 (the smallest) to 20 (very big)
    // _tft->setCursor(0, 40);
    // _tft->setTextColor(ST7735_MAGENTA, ST7735_BLACK); // Set color of text. We are using custom font so there is no background color supported
    // _tft->println(power_str);
    // _tft->setCursor(80, 40);
    // _tft->print(" W");
}

void Display::displayTemperatureValue()
{
    _tft->setTextSize(1); // Set text size. Goes from 0 (the smallest) to 20 (very big)
    _tft->setCursor(127, 40);
    _tft->setTextColor(ST7735_WHITE, ST7735_BLACK); // Set color of text. We are using custom font so there is no background color supported
    _tft->println(_model->temperature);
    _tft->setCursor(115, 40);
    _tft->print("T ");
}

void Display::displaySetCurrentValue()
{
    displayValueWithUnit(_model->setCurrent / 1000.0, "A", 0, 110, ST7735_WHITE, 2);
}

void Display::displayCursor()
{
    #define DELTA_LINE_Y 126
    #define CHAR_WIDTH 10
    #define GAP_BETWEEN_CHARS 2
    #define LEFT_MARGIN 24

    // Calculate index of current delta position (0..4)
    int index = 0;
    if (_model->delta == 1000) index = 0;
    else if (_model->delta == 100) index = 2;
    else if (_model->delta == 10) index = 3;
    else if (_model->delta == 1) index = 4;

    // If previous index is different, erase previous cursor and draw new one
    if (_prevDeltaIndex != index) {
        // Erase previous cursor (only if valid)
        if (_prevDeltaIndex >= 0) {
            int prevX = _prevDeltaIndex * (CHAR_WIDTH + GAP_BETWEEN_CHARS) + LEFT_MARGIN;
            _tft->drawFastHLine(prevX, DELTA_LINE_Y, CHAR_WIDTH, ST7735_BLACK);
            _tft->drawFastHLine(prevX, DELTA_LINE_Y + 1, CHAR_WIDTH, ST7735_BLACK);
        }

        // Draw new cursor
        int x = index * (CHAR_WIDTH + GAP_BETWEEN_CHARS) + LEFT_MARGIN;
        _tft->drawFastHLine(x, DELTA_LINE_Y, CHAR_WIDTH, ST7735_WHITE);
        _tft->drawFastHLine(x, DELTA_LINE_Y + 1, CHAR_WIDTH, ST7735_WHITE);

        _prevDeltaIndex = index;
    }
}

void Display::displayOnOffStatus()
{
    _tft->setTextSize(2); // Set text size. Goes from 0 (the smallest) to 20 (very big)
    _tft->setCursor(115, 110);
    if (_model->on) {
        _tft->setTextColor(ST7735_WHITE, ST7735_GREEN);
        _tft->println("ON ");
    } else {
        _tft->setTextColor(ST7735_WHITE, ST7735_RED);
        _tft->println("OFF");
    }
}

void Display::displayValueWithUnit(float value, const char* unit, int x, int y, uint16_t color, int textSize) {
    char value_str[10];
    dtostrf(value, 5, 3, value_str); // Format the float value to string with 3 decimal places
    _tft->setTextSize(textSize); // Set text size. Goes from 0 (the smallest) to 20 (very big)
    _tft->setCursor(x, y);
    _tft->setTextColor(color, ST7735_BLACK); // Set color of text. We are using custom font so there is no background color supported
    
    // Dodaj odpowiednią liczbę spacji w zależności od wielkości liczby
    if (value < 10.0) {
        _tft->print("  "); // Dwie spacje dla liczb < 10
    } else if (value < 100.0) {
        _tft->print(" ");  // Jedna spacja dla liczb < 100
    }
    // Dla liczb >= 100 nie dodajemy spacji
    
    _tft->print(value_str);
    _tft->print(" ");
    _tft->print(unit);
}


