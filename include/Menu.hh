#ifndef MENU_HH
#define MENU_HH

#include <Arduino.h>
#include "Configuration.hh"

// Operating modes
#define CC_MODE 1
#define CP_MODE 2
#define CR_MODE 3

#define TRANSIENT_MODE_ON 1
#define TRANSIENT_MODE_OFF 0

#define MENU_ITEM_TYPE_SELECT 0
#define MENU_ITEM_TYPE_NUMBER 1

class MenuOption
{
public:
    MenuOption(int val, const char *txt) : value(val), text(txt) {}
    const int value;
    const char *text;
};

 class MenuItem
{
public:
    MenuItem(const char *t);
    const char *title;
    const boolean type;
    boolean selected = false;
    boolean disabled = false;
};

class MenuItemSelect extends MenuItem
{

public:
    MenuItemSelect(const char *t, int cvi, int no, const MenuOption *op)
    {
        title = t;
        currentValueIndex = cvi;
        numOptions = no;
        options = op;
    }
    const boolean type = MENU_ITEM_TYPE_SELECT;
    uint8_t currentValueIndex;
    const int numOptions;
    const MenuOption *options;
};

class MenuItemNumber extends MenuItem
{
public:
    MenuItemNumber(const char *t, int cv, int minv, int maxv)
    {
        title = t;
        currentValue = cv;
        minValue = minv;
        maxValue = maxv;
    }
    const boolean type = MENU_ITEM_TYPE_NUMBER;
    int currentValue;
    const int minValue;
    const int maxValue;
};

class Menu
{
public:
    const int numItems = 4;

    MenuItem menuItems[] = {
        new MenuItemSelect("Mode", 0, 3, {{CC_MODE, "CC"}, {CP_MODE, "CP"}, {CR_MODE, "CR"}}),
        new MenuItemSelect("Transient", 0, 2, {{TRANSIENT_MODE_OFF, "Off"}, {TRANSIENT_MODE_ON, "On"}}),
        new MenuItemNumber("TrOnMillis", 1000, 0, 30000),
        new MenuItemNumber("TrOffMillis", 1000, 0, 30000)};
private:
};

#endif // MENU_HH