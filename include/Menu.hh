#ifndef MENU_HH
#define MENU_HH

#include <Arduino.h>
#include "Configuration.hh"
#include "MenuView.h"
#include "ElectronicLoadModel.hh"

// Replaced MenuItem with a version that holds a pointer to an external value
// MenuOption jako struct — zachowuje pole .text i pozwala na implicit conversion do const char*
#define NUM_SETTINGS 4
#define SETTINGS_MODE 0
#define SETTINGS_TRANSIENT 1
#define SETTINGS_TRANSIENT_ON_TIME 2
#define SETTINGS_TRANSIENT_OFF_TIME 3

struct MenuModelItem {
    char* label;
    char* value;
    bool active;
};


struct MenuModel {
    MenuModelItem items[NUM_SETTINGS] = {
        {"Mode", "CC", true},
        {"Transient", "Off", true},
        {"Transient On Time", "1000", false},
        {"Transient Off Time", "1000", false}
    };
    uint8_t selectedIndex = 0;
};

extern MenuModel menuModel;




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
static const MenuOption MODE_OPTIONS[] = {
    "CC", 
    "CP", 
    "CR"
};

#define TRANSIENT_MODE_OFF 0
#define TRANSIENT_MODE_ON_INT 1
#define TRANSIENT_MODE_ON_EXT 2
static const MenuOption TRANSIENT_OPTIONS[] = {
    "Off", 
    "Int", 
    "Ext"
};

#define MENU_ITEM_TYPE_SELECT 0
#define MENU_ITEM_TYPE_NUMBER 1

#define MENU_ITEM_MODE 0
#define MENU_ITEM_TRANSIENT 1
#define MENU_ITEM_TRANSIENT_ON_TIME 2
#define MENU_ITEM_TRANSIENT_OFF_TIME 3

#define MENU_NUM_ITEMS 4

class Menu
{
public:
    Menu(MenuView* view, ElectronicLoadModel* model, MenuModel* menuModel): _view(view), _model(model), _menuModel(menuModel) {};
    
    boolean refreshNeeded = true;
    boolean editMode = false;
    boolean opened = false;

    void open();
    void close();
    void process();
    void onRotateLeft();
    void onRotateRight();
    void onButtonLeft();
    void onButtonRight();
    void onButtonOnOff();
    void onEncoderPress();

private:
    MenuView* _view;
    ElectronicLoadModel* _model;
    MenuModel* _menuModel;
    void selectNextItem();
    void selectPreviousItem();
    void changeCurrentItemValue(int8_t direction);
    void updateModel();
};

#endif // MENU_HH