#include "Menu.hh"


void Menu::open() {
	opened = true;
    _view->displayMenu();
    _view->refreschMenuContent();
	// ...opcjonalne inicjalizacje stanu menu...
}

void Menu::close() {
	opened = false;
    _view->clearMenuArea();
    // ...opcjonalne czyszczenie stanu menu...
}

void Menu::onRotateLeft() {
    //selectNextItem();
}

void Menu::onRotateRight() {
    //selectPreviousItem();
}

void Menu::onEncoderPress() {
    close();
}

void Menu::onButtonLeft() {
    selectPreviousItem();
}

void Menu::onButtonRight() {
    selectNextItem();
}

void Menu::onButtonOnOff() {
    
}

void Menu::selectPreviousItem() {
    // do {
    //     selectedIndex = (selectedIndex - 1 + MENU_NUM_ITEMS) % MENU_NUM_ITEMS;
    // } while (menuItems[selectedIndex]->disabled);
    // refreshNeeded = true;
}

void Menu::selectNextItem() {
    // do {
    //     selectedIndex = (selectedIndex + 1) % MENU_NUM_ITEMS;
    // } while (menuItems[selectedIndex]->disabled);
    // refreshNeeded = true;
}

void Menu::process() {
    // Tutaj można dodać logikę przetwarzania menu, jeśli jest potrzebna
}
