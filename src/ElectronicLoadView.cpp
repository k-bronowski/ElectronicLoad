#include "Menu.hh"
#include "ElectronicLoadModel.hh"
#include "ElectronicLoadView.hh"

#define UPDATE_INTERVAL 500 // Update interval in milliseconds

void ElectronicLoadView::begin()
{
    redrawAll();
}

void ElectronicLoadView::redrawAll()
{
    _model->changes = ALL_CHANGED;
    redraw();
}

void ElectronicLoadView::redraw()
{
    if(_model->changes & LAYOUT_CHANGED) {
        drawLayout();
        _model->changes &= ~LAYOUT_CHANGED;

    }

    if (_model->changes & VALUE_CHANGED)
    {
        displaySetCurrentValue();
        _model->changes &= ~VALUE_CHANGED;
    }
    if (_model->changes & CURSOR_CHANGED)
    {
        displayCursor(INPUT_VALUE_X, INPUT_VALUE_Y, INPUT_VALUE_TEXT_SIZE);
        _model->changes &= ~CURSOR_CHANGED;
    }
    if (_model->changes & STATE_CHANGED)
    {
        drawStateStatus();
        _model->changes &= ~STATE_CHANGED;
    }
    if (_model->changes & MODE_CHANGED)
    {
        drawModeStatus();
        _model->changes &= ~MODE_CHANGED;
    }

    if (millis() - _lastUpdateTime > UPDATE_INTERVAL)
    {
        _lastUpdateTime = millis();
        displayVoltageValue();
        displayCurrentValue();
        displayPowerValue();
        displayTemperatureValue();
        displayResistanceValue();
        displayTotalEnergyValue();
        displayRuntimeValue();
        _model->changes &= ~MEASURES_CHANGED;
    }
}

void ElectronicLoadView::drawLayout()
{
    // Draw grid lines
    _tft->drawFastHLine(0, HEADER_HEIGHT, DISPALY_WIDTH, GRID_LINE_COLOR);                                    // Draw line (x0,y0,width,color)
    _tft->drawFastHLine(0, HEADER_HEIGHT + 1, DISPALY_WIDTH, GRID_LINE_COLOR);                                // Draw line (x0,y0,width,color)
    _tft->drawFastHLine(0, DISPLAY_HEIGHT - FOOTER_HEIGHT - 1, DISPALY_WIDTH, GRID_LINE_COLOR);               // Draw line (x0,y0,width,color)
    _tft->drawFastHLine(0, DISPLAY_HEIGHT - FOOTER_HEIGHT, DISPALY_WIDTH, GRID_LINE_COLOR);                   // Draw line (x0,y0,width,color)
    _tft->drawFastVLine(MEASURE_PANEL_WIDTH, HEADER_HEIGHT, MEASURE_PANEL_HEIGHT, GRID_LINE_COLOR);           // Draw line (x0,y0,height,color)
    _tft->drawFastVLine(MEASURE_PANEL_WIDTH - 1, HEADER_HEIGHT, MEASURE_PANEL_HEIGHT, GRID_LINE_COLOR);       // Draw line (x0,y0,height,color)
    _tft->drawFastVLine(RUNTIME_VALUE_X - 4, DISPLAY_HEIGHT - FOOTER_HEIGHT, FOOTER_HEIGHT, GRID_LINE_COLOR); // Draw line (x0,y0,height,color)
    _tft->drawFastVLine(RUNTIME_VALUE_X - 5, DISPLAY_HEIGHT - FOOTER_HEIGHT, FOOTER_HEIGHT, GRID_LINE_COLOR);

    // Draw the thermometer symbol
    _tft->drawRect(TEMPERATURE_VALUE_X + 8, TEMPERATURE_VALUE_Y, 5, 20, ST7735_WHITE);
    _tft->fillRect(TEMPERATURE_VALUE_X + 9, TEMPERATURE_VALUE_Y + 8, 3, 7, ST7735_RED);
    _tft->fillCircle(TEMPERATURE_VALUE_X + 10, TEMPERATURE_VALUE_Y + 20, 4, ST7735_RED);
    _tft->drawCircle(TEMPERATURE_VALUE_X + 10, TEMPERATURE_VALUE_Y + 20, 5, ST7735_WHITE);
    _tft->drawFastHLine(TEMPERATURE_VALUE_X + 14, TEMPERATURE_VALUE_Y + 2, 3, ST7735_WHITE);  // Draw line (x0,y0,width,color)
    _tft->drawFastHLine(TEMPERATURE_VALUE_X + 14, TEMPERATURE_VALUE_Y + 5, 3, ST7735_WHITE);  // Draw line (x0,y0,width,color)
    _tft->drawFastHLine(TEMPERATURE_VALUE_X + 14, TEMPERATURE_VALUE_Y + 8, 3, ST7735_WHITE);  // Draw line (x0,y0,width,color)
    _tft->drawFastHLine(TEMPERATURE_VALUE_X + 14, TEMPERATURE_VALUE_Y + 11, 3, ST7735_WHITE); // Draw line (x0,y0,width,color)

    // Draw the degree symbol
    _tft->fillCircle(TEMPERATURE_VALUE_X + 23, TEMPERATURE_VALUE_Y + 16, 3, ST7735_WHITE);
    _tft->fillCircle(TEMPERATURE_VALUE_X + 23, TEMPERATURE_VALUE_Y + 16, 1, ST7735_BLACK);

    _tft->setCursor(TEMPERATURE_VALUE_X + 30, TEMPERATURE_VALUE_Y + 12);
    _tft->setTextColor(ST7735_WHITE, ST7735_BLACK); // Set color of text. We are using custom font so there is no background color supported
    _tft->setTextSize(2);
    _tft->print("C");

    _tft->setTextColor(CAPACITY_VALUE_COLOR, ST7735_BLACK);
    _tft->setCursor(0, DISPLAY_HEIGHT - FOOTER_HEIGHT + 6);
    _tft->print("\xE4");
    _tft->print("E");
}

void ElectronicLoadView::drawStatusIndycator(int x, int y, uint16_t fgColor, uint16_t bgColor, const char *label)
{
    _tft->fillRoundRect(x, y, STATUS_INDICATOR_WIDTH, STATUS_INDICATOR_HEIGHT, 3, bgColor);
    _tft->drawRoundRect(x, y, STATUS_INDICATOR_WIDTH, STATUS_INDICATOR_HEIGHT, 3, fgColor);
    _tft->setTextSize(TEXT_SIZE_LARGE);
    _tft->setTextColor(fgColor, bgColor);
    if (strlen(label) == 2)
    {
        _tft->setCursor(x + 9, y + 3);
    }
    else
    {
        _tft->setCursor(x + 3, y + 3);
    }
    _tft->println(label);
}

void ElectronicLoadView::drawModeStatus()
{

    switch (_model->mode)
    {

    case CC_MODE:
        drawStatusIndycator(MODE_VALUE_X, MODE_VALUE_Y, WHITE, DARKESTGRAY, "CC");
        break;
    case CP_MODE:
        drawStatusIndycator(MODE_VALUE_X, MODE_VALUE_Y, WHITE, DARKESTGRAY, "CP");
        break;
    case CR_MODE:
        drawStatusIndycator(MODE_VALUE_X, MODE_VALUE_Y, WHITE, DARKESTGRAY, "CR");
        break;
    }
}

void ElectronicLoadView::drawStateStatus()
{
    switch (_model->state)
    {
    case STATE_ON:
        this->drawStatusIndycator(ON_OFF_STATUS_X, ON_OFF_STATUS_Y, GREEN, DARKESTGRAY, "ON");
        break;
    case STATE_OFF:
        this->drawStatusIndycator(ON_OFF_STATUS_X, ON_OFF_STATUS_Y, RED, DARKESTGRAY, "OFF");
        break;
    case STATE_PAUSE:
        this->drawStatusIndycator(ON_OFF_STATUS_X, ON_OFF_STATUS_Y, ST7735_CYAN, DARKESTGRAY, "II");
        break;
    case STATE_OCP:
        this->drawStatusIndycator(ON_OFF_STATUS_X, ON_OFF_STATUS_Y, WHITE, RED, "OCP");
        break;
    case STATE_OTP:
        this->drawStatusIndycator(ON_OFF_STATUS_X, ON_OFF_STATUS_Y, WHITE, RED, "OTP");
        break;
    case STATE_OVP:
        this->drawStatusIndycator(ON_OFF_STATUS_X, ON_OFF_STATUS_Y, WHITE, RED, "OVP");
        break;
    case STATE_OPP:
        this->drawStatusIndycator(ON_OFF_STATUS_X, ON_OFF_STATUS_Y, WHITE, RED, "OPP");
        break;
    }
}


void ElectronicLoadView::displayVoltageValue()
{
    displayValueWithUnit(
        _model->voltageInMills,
        "V",
        VOLTAGE_VALUE_X,
        VOLTAGE_VALUE_Y,
        VOLTAGE_VALUE_TEXT_SIZE,
        VOLTAGE_VALUE_COLOR);
}

void ElectronicLoadView::displayCurrentValue()
{
    displayValueWithUnit(
        _model->currentInMills,
        "A",
        CURRENT_VALUE_X,
        CURRENT_VALUE_Y,
        CURRENT_VALUE_TEXT_SIZE,
        CURRENT_VALUE_COLOR);
}

void ElectronicLoadView::displayPowerValue()
{
    // Zakładając, że power jest w mW
    displayValueWithUnit(
        _model->power,
        "W",
        POWER_VALUE_X,
        POWER_VALUE_Y,
        POWER_VALUE_TEXT_SIZE,
        POWER_VALUE_COLOR);
}

void ElectronicLoadView::displayResistanceValue()
{
    // Zakładając, że resistance jest w mΩ
    if (_model->currentInMills == 0)
    {
        _tft->setCursor(RESISTANCE_VALUE_X, RESISTANCE_VALUE_Y);
        _tft->setTextColor(RESISTANCE_VALUE_COLOR, ST7735_BLACK);
        _tft->setTextSize(2);
        _tft->print("  ----- \xEA");
    }
    else if (_model->resistance < 1000000)
    {
        displayValueWithUnit(
            _model->resistance,
            "\xEA",
            RESISTANCE_VALUE_X,
            RESISTANCE_VALUE_Y,
            RESISTANCE_VALUE_TEXT_SIZE,
            RESISTANCE_VALUE_COLOR);
    }
    else
    {
        displayValueWithUnit(
            _model->resistance / 1000,
            "k",
            RESISTANCE_VALUE_X,
            RESISTANCE_VALUE_Y,
            RESISTANCE_VALUE_TEXT_SIZE,
            RESISTANCE_VALUE_COLOR);
    }
}

void ElectronicLoadView::displayTotalEnergyValue()
{
    displayValueWithUnit(
        _model->totalEnergyInMilliwatMillis / 3600,
        "Wh",
        TOTAL_ENERGY_VALUE_X + 30,
        TOTAL_ENERGY_VALUE_Y,
        TOTAL_ENERGY_VALUE_TEXT_SIZE,
        TOTALENERGY_VALUE_COLOR);
}

void ElectronicLoadView::displayRuntimeValue()
{
    // Wyświetlanie czasu w formacie HH:MM:SS
    uint32_t seconds = _model->runtimeInMillis / 1000;
    uint32_t minutes = seconds / 60;
    uint32_t hours = minutes / 60;
    seconds %= 60;
    minutes %= 60;

    _tft->setTextSize(RUNTIME_VALUE_TEXT_SIZE);
    _tft->setCursor(RUNTIME_VALUE_X, RUNTIME_VALUE_Y);
    _tft->setTextColor(RUNTIME_VALUE_COLOR, ST7735_BLACK);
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
    _tft->setTextSize(TEMPERATURE_VALUE_TEXT_SIZE); // Set text size. Goes from 0 (the smallest) to 20 (very big)
    _tft->setCursor(TEMPERATURE_VALUE_X + 22, TEMPERATURE_VALUE_Y);
    _tft->setTextColor(TEMPERATURE_VALUE_COLOR, ST7735_BLACK); // Set color of text. We are using custom font so there is no background color supported

    if (_model->temperature < 10)
    {
        _tft->print("  "); // Dwie spacje dla liczb < 10
    }
    else if (_model->temperature < 100)
    {
        _tft->print(" "); // Jedna spacja dla liczb < 100
    }
    _tft->print(_model->temperature);
}

void ElectronicLoadView::displaySetCurrentValue()
{
    // Use null-terminated strings for units to avoid narrowing and ensure safe printing.
    static const char *units[] = {"A", "W", "k"};
    size_t modeIndex = (size_t)_model->mode;
    if (modeIndex >= (sizeof(units) / sizeof(units[0])))
        modeIndex = 0;
    displayValueWithUnit(
        _model->value,
        units[modeIndex],
        INPUT_VALUE_X,
        INPUT_VALUE_Y,
        INPUT_VALUE_TEXT_SIZE,
        INPUT_VALUE_COLOR);
}

void ElectronicLoadView::displayCursor(uint8_t textStartX, uint8_t textStartY, uint8_t textSize)
{
#define DELTA_LINE_Y (textStartY + CHAR_BLOCK_HEIGHT * textSize)
#define LEFT_MARGIN (textStartX + 2 * CHAR_BLOCK_WIDTH * textSize)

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
            int prevX = _prevDeltaIndex * (CHAR_BLOCK_WIDTH * textSize) + LEFT_MARGIN;
            _tft->drawFastHLine(prevX, DELTA_LINE_Y, CHAR_WIDTH * textSize, ST7735_BLACK);
            _tft->drawFastHLine(prevX, DELTA_LINE_Y + 1, CHAR_WIDTH * textSize, ST7735_BLACK);
        }

        // Draw new cursor
        int x = index * (CHAR_BLOCK_WIDTH * textSize) + LEFT_MARGIN;
        _tft->drawFastHLine(x, DELTA_LINE_Y, CHAR_WIDTH * textSize, ST7735_WHITE);
        _tft->drawFastHLine(x, DELTA_LINE_Y + 1, CHAR_WIDTH * textSize, ST7735_WHITE);

        _prevDeltaIndex = index;
    }
}

void ElectronicLoadView::displayValueWithUnit(uint32_t value, const char *unit, int x, int y, int textSize, uint16_t color)
{
    uint32_t whole = value / 1000;   // Część całkowita
    uint32_t decimal = value % 1000; // Część dziesiętna

    _tft->setTextSize(textSize);
    _tft->setCursor(x, y);
    _tft->setTextColor(color, BLACK);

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
