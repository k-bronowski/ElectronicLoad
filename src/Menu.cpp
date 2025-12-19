#include "Menu.hh"


void Menu::open() {
	opened = true;
	// ...opcjonalne inicjalizacje stanu menu...
}

void Menu::close() {
	opened = false;
}

void Menu::onRotateLeft() {
    //selectNextItem();
}

void Menu::onRotateRight() {
    //selectPreviousItem();
}

void Menu::onEncoderPress() {
    //editMode = !editMode;
    //refreshNeeded = true;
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
