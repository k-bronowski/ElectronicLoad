#ifndef MENU_HH
#define MENU_HH

#include <Arduino.h>
#include "Configuration.hh"
#include "MenuView.h"

// MenuOption jako struct — zachowuje pole .text i pozwala na implicit conversion do const char*
#define NUM_SETTINGS 4
#define SETTINGS_MODE 0
#define SETTINGS_TRANSIENT 1
#define SETTINGS_TRANSIENT_ON_TIME 2
#define SETTINGS_TRANSIENT_OFF_TIME 3



struct MenuOption
{
    const char *text;
    constexpr MenuOption(const char *t) : text(t) {}
    constexpr operator const char *() const { return text; }
};

#define MENU_ITEM_DISABLED true
#define MENU_ITEM_ENABLED false

// Operating modes
#define CC_MODE 0
#define CP_MODE 1
#define CR_MODE 2
static const MenuOption MODE_OPTIONS[] = {"CC", "CP", "CR"};

#define TRANSIENT_MODE_OFF 0
#define TRANSIENT_MODE_ON_INT 1
#define TRANSIENT_MODE_ON_EXT 2
static const MenuOption TRANSIENT_OPTIONS[] = {"Off", "Internal", "External"};

#define MENU_ITEM_TYPE_SELECT 0
#define MENU_ITEM_TYPE_NUMBER 1

#define MENU_ITEM_MODE 0
#define MENU_ITEM_TRANSIENT 1
#define MENU_ITEM_TRANSIENT_ON_TIME 2
#define MENU_ITEM_TRANSIENT_OFF_TIME 3

#define MENU_NUM_ITEMS 4

struct ElectronicLoadSettings {
    uint8_t mode = CC_MODE;
    uint8_t transient = TRANSIENT_MODE_OFF;
    uint16_t transientOnTime = 1000;
    uint16_t transientOffTime = 1000;
};

// class MenuOption
// {
// public:
//     MenuOption(int val, const char *txt) : value(val), text(txt) {}
//     const int value;
//     const char *text;
// };

// statyczne tablice opcji

class MenuItem
{
public:
    // konstruktor inicjalizuje tytuł i typ
    MenuItem(const char *t, uint8_t tp, boolean d = false) : title(t), type(tp), disabled(d) {}
    const char *title;
    uint8_t type;
    boolean disabled = false;
};

class MenuItemSelect : public MenuItem
{
public:
    MenuItemSelect(const char *t, uint8_t cv, int no, const MenuOption *op, boolean d = false)
        : MenuItem(t, MENU_ITEM_TYPE_SELECT, d),
          currentValue(cv),
          numOptions(no),
          options(op)
    {
    }
    uint8_t currentValue;
    const uint8_t numOptions;
    const MenuOption *options;
    const char *valueString() const
    {
        return options[currentValue].text;
    }
};

class MenuItemNumber : public MenuItem
{
public:
    MenuItemNumber(const char *t, int cv, int minv, int maxv, boolean d = false)
        : MenuItem(t, MENU_ITEM_TYPE_NUMBER, d),
          currentValue(cv),
          minValue(minv),
          maxValue(maxv)
    {
    }
    int currentValue;
    const int minValue;
    const int maxValue;
};

class Menu
{
public:
    Menu(ElectronicLoadSettings * settings, MenuView* menuView): _settings(settings), _menuView(menuView) {};
    int selectedIndex = 0;
    boolean refreshNeeded = true;
    boolean editMode = false;
    boolean opened = false;

    // tablica wskaźników na elementy menu
    MenuItem *menuItems[MENU_NUM_ITEMS] = {
        new MenuItemSelect("Mode", CC_MODE, 3, MODE_OPTIONS),
        new MenuItemSelect("Transient", TRANSIENT_MODE_OFF, 3, TRANSIENT_OPTIONS),
        new MenuItemNumber("Tr On Time", 1000, 0, 30000, MENU_ITEM_DISABLED),
        new MenuItemNumber("Tr Off Time", 1000, 0, 30000, MENU_ITEM_DISABLED)};

    void open();
    void close();
    void onRotateLeft();
    void onRotateRight();
    void onEncoderPress();

private:
    ElectronicLoadSettings * _settings;
    MenuView* _menuView;
    void selectNextItem();
    void selectPreviousItem();
};

#endif // MENU_HH