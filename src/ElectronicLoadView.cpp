#include "Menu.hh"
#include "ElectronicLoadModel.hh"
#include "ElectronicLoadView.hh"

#define UPDATE_INTERVAL 500 // Update interval in milliseconds



void ElectronicLoadView::begin()
{
        
    redraw();
}

void ElectronicLoadView::redraw()
{

    if (toUpdateFlags && UPDATE_LAYOUT)
    {
        toUpdateFlags &= ~UPDATE_LAYOUT;
        drawLayout();
    }

    if (toUpdateFlags && UPDATE_CURSOR)
    {
        toUpdateFlags &= ~UPDATE_CURSOR;
        displayCursor();
    }

    if (toUpdateFlags && UPDATE_VALUE)
    {
        toUpdateFlags &= ~UPDATE_VALUE;
        displaySetCurrentValue();
    }

    if (toUpdateFlags && UPDATE_PROTECTION)
    {
        toUpdateFlags &= ~UPDATE_PROTECTION;
        displayProtectionStatus();
    }

    if (toUpdateFlags && UPDATE_ON_OFF)
    {
        toUpdateFlags &= ~UPDATE_ON_OFF;
        displayOnOffStatus();
    }

    if (toUpdateFlags && UPDATE_MODE_STATUS)
    {
        toUpdateFlags &= ~UPDATE_MODE_STATUS;
        displayModeStatus();
    }

    if (millis() - _lastUpdateTime < UPDATE_INTERVAL)
    {
        return; // Not enough time has passed, skip update
    }
    _lastUpdateTime = millis();

    displayVoltageValue();
    displayCurrentValue();
    displayPowerValue();
    displayTemperatureValue();
    displayResistanceValue();
    displayTotalEnergyValue();
    displayRuntimeValue();

    // display the mAh value
    // _tft->setTextSize(1); // Set text size. Goes from 0 (the smallest) to 20 (very big)
    // _tft->setCursor(0, 65);
    // _tft->setTextColor(ST7735_WHITE, ST7735_BLACK); // Set color of text. We are using custom font so there is no background color supported
    // _tft->println("---");                           // tft.println(mAh_str);
    // _tft->setCursor(60, 65);
    // _tft->print(" mAh");

    // display the mWh value
    // _tft->setTextSize(1); // Set text size. Goes from 0 (the smallest) to 20 (very big)
    // _tft->setCursor(0, 80);
    // _tft->setTextColor(ST7735_WHITE, ST7735_BLACK); // Set color of text. We are using custom font so there is no background color supported
    // _tft->println("---");                           // tft.println(energy_mWh_str);
    // _tft->setCursor(60, 80);
    // _tft->print(" mWh");
}

void ElectronicLoadView::drawLayout()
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
}

void ElectronicLoadView::displayProtectionStatus()
{
    _tft->setTextSize(1);
    _tft->setCursor(115, 85);
    _tft->setTextColor(ST7735_WHITE, ST7735_RED);
    switch (_model->protection)
    {
    case OVER_CURRENT_PROTECTION:
        _tft->print("OCP");
        break;
    case OVER_TEMPERATURE_PROTECTION:
        _tft->print("OTP");
        break;
    case OVER_VOLTAGE_PROTECTION:
        _tft->print("OVP");
        break;
    case OVER_POWER_PROTECTION:
        _tft->print("OPP");
        break;
    case PROTECTION_NONE:
        _tft->setTextColor(ST7735_WHITE, ST7735_BLACK);
        _tft->print("   ");
        break;
    }
}

void ElectronicLoadView::displayModeStatus()
{
    _tft->setTextSize(2);
    _tft->setCursor(115, 60);
    _tft->setTextColor(ST7735_WHITE, ST7735_BLACK);
    switch (_model->mode)
    {
    case CC_MODE:
        _tft->print("CC");
        break;
    case CP_MODE:
        _tft->print("CP");
        break;
    case CR_MODE:
        _tft->print("CR");
        break;
    }
}

void ElectronicLoadView::displayVoltageValue()
{
    displayValueWithUnit(_model->voltageInMills, "V", 0, 0, ST7735_YELLOW, 2);
}

void ElectronicLoadView::displayCurrentValue()
{
    displayValueWithUnit(_model->currentInMills, "A", 0, 20, ST7735_CYAN, 2);
}

void ElectronicLoadView::displayPowerValue()
{
    // Zakładając, że power jest w mW
    displayValueWithUnit(_model->power, "W", 0, 40, ST7735_MAGENTA, 2);
}

void ElectronicLoadView::displayResistanceValue()
{
    // Zakładając, że resistance jest w mΩ
    if (_model->currentInMills > 0)
    {
        displayValueWithUnit(_model->resistance, "\xEA", 0, 65, ST7735_WHITE, 1);
    }
    else
    {
        _tft->setCursor(0, 65);
        _tft->setTextColor(ST7735_WHITE, ST7735_BLACK);
        _tft->setTextSize(1);
        _tft->print("  ----  \xEA");
    }
}

void ElectronicLoadView::displayTotalEnergyValue()
{
    displayValueWithUnit(_model->totalEnergyInMilliwatMillis / 3600, "Wh", 0, 80, ST7735_ORANGE, 1);
}

void ElectronicLoadView::displayRuntimeValue()
{
    // Wyświetlanie czasu w formacie HH:MM:SS
    uint32_t seconds = _model->runtimeInMillis / 1000;
    uint32_t minutes = seconds / 60;
    uint32_t hours = minutes / 60;
    seconds %= 60;
    minutes %= 60;

    _tft->setTextSize(1);
    _tft->setCursor(0, 95);
    _tft->setTextColor(ST7735_WHITE, ST7735_BLACK);
    if (hours < 10)
        _tft->print("0");
    _tft->print(hours);
    _tft->print(":");
    if (minutes < 10)
        _tft->print("0");
    _tft->print(minutes);
    _tft->print(":");
    if (seconds < 10)
        _tft->print("0");
    _tft->print(seconds);
}

void ElectronicLoadView::displayTemperatureValue()
{
    _tft->setTextSize(1); // Set text size. Goes from 0 (the smallest) to 20 (very big)
    _tft->setCursor(127, 40);
    _tft->setTextColor(ST7735_WHITE, ST7735_BLACK); // Set color of text. We are using custom font so there is no background color supported
    _tft->println(_model->temperature);
    _tft->setCursor(115, 40);
    _tft->print("T ");
}

void ElectronicLoadView::displaySetCurrentValue()
{
    if (_model->mode == CC_MODE)
        displayValueWithUnit(_model->value, "A", 0, 110, ST7735_WHITE, 2);
    else if (_model->mode == CP_MODE)
        displayValueWithUnit(_model->value, "W", 0, 110, ST7735_WHITE, 2);
    else if (_model->mode == CR_MODE)
    {
        displayValueWithUnit(_model->value, "\xEA", 0, 110, ST7735_WHITE, 2);
    }
}

void ElectronicLoadView::displayCursor()
{
#define DELTA_LINE_Y 126
#define CHAR_WIDTH 10
#define GAP_BETWEEN_CHARS 2
#define LEFT_MARGIN 24

    // Calculate index of current delta position (0..4)
    int index = 0;
    if (_model->delta == 1000)
        index = 0;
    else if (_model->delta == 100)
        index = 2;
    else if (_model->delta == 10)
        index = 3;
    else if (_model->delta == 1)
        index = 4;

    // If previous index is different, erase previous cursor and draw new one
    if (_prevDeltaIndex != index)
    {
        // Erase previous cursor (only if valid)
        if (_prevDeltaIndex >= 0)
        {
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

void ElectronicLoadView::displayOnOffStatus()
{
    _tft->setTextSize(2); // Set text size. Goes from 0 (the smallest) to 20 (very big)
    _tft->setCursor(115, 110);
    if (_model->on)
    {
        _tft->setTextColor(ST7735_WHITE, ST7735_GREEN);
        _tft->println("ON ");
    }
    else
    {
        _tft->setTextColor(ST7735_WHITE, ST7735_RED);
        _tft->println("OFF");
    }
}

void ElectronicLoadView::displayValueWithUnit(uint32_t value, const char *unit, int x, int y, uint16_t color, int textSize)
{
    uint32_t whole = value / 1000;   // Część całkowita
    uint32_t decimal = value % 1000; // Część dziesiętna

    _tft->setTextSize(textSize);
    _tft->setCursor(x, y);
    _tft->setTextColor(color, ST7735_BLACK);

    // Dodaj odpowiednią liczbę spacji w zależności od wielkości liczby
    if (whole < 10)
    {
        _tft->print("  "); // Dwie spacje dla liczb < 10
    }
    else if (whole < 100)
    {
        _tft->print(" "); // Jedna spacja dla liczb < 100
    }

    // Wyświetl część całkowitą
    _tft->print(whole);
    _tft->print(".");

    // Wyświetl część dziesiętną z wiodącymi zerami
    if (decimal < 10)
    {
        _tft->print("00");
    }
    else if (decimal < 100)
    {
        _tft->print("0");
    }
    _tft->print(decimal);

    _tft->print(" ");
    _tft->print(unit);
}


