#include "Menu.hh"

Menu::Menu(ElectronicLoadSettings * settings) : _settings(settings) {
    // Constructor body can be empty or used for additional initialization if needed
}

void Menu::open() {
    visible = true;
    refreshNeeded = true;
}

void Menu::close() {
    visible = false;
    refreshNeeded = true;
}

void Menu::onRotateLeft() {
    selectNextItem();
}

void Menu::onRotateRight() {
    selectPreviousItem();
}

void Menu::onEncoderPress() {
    editMode = !editMode;
    refreshNeeded = true;
}

void Menu::selectPreviousItem() {
    do {
        selectedIndex = (selectedIndex - 1 + MENU_NUM_ITEMS) % MENU_NUM_ITEMS;
    } while (menuItems[selectedIndex]->disabled);
    refreshNeeded = true;
}

void Menu::selectNextItem() {
    do {
        selectedIndex = (selectedIndex + 1) % MENU_NUM_ITEMS;
    } while (menuItems[selectedIndex]->disabled);
    refreshNeeded = true;
}
