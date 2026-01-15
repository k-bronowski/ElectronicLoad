#include "Menu.hh"

void Menu::open() {
	opened = true;
    _view->displayMenu();
    updateModel();
}

void Menu::close() {
	opened = false;
    _view->clearMenuArea();
    // ...opcjonalne czyszczenie stanu menu...
}

void Menu::onRotateLeft() {
    changeCurrentItemValue(-1);
}

void Menu::onRotateRight() {
    changeCurrentItemValue(1);
}

void Menu::onEncoderPress() {
    selectNextItem();
}

void Menu::onButtonLeft() {
    selectPreviousItem();
}

void Menu::onButtonRight() {
    selectNextItem();
}

void Menu::onButtonOnOff() {
    close();
}

void Menu::selectPreviousItem() {

}

void Menu::selectNextItem() {
    do {
        _menuModel->selectedIndex = (_menuModel->selectedIndex + 1) % NUM_SETTINGS;
    } while (_menuModel->items[_menuModel->selectedIndex].active == false);
    _view->refreschMenuContent();
}

void Menu::changeCurrentItemValue(int8_t direction) {
    if(_menuModel->selectedIndex == SETTINGS_MODE) {
        _model->mode = (_model->mode + direction + NUM_MODES) % NUM_MODES;
        _model->value = 0; // Reset value when mode changes
        switch(_model->mode) {
            case CC_MODE:
                _model->maxValue = MAX_CURRENT_MILLS;
                _model->minValue = 0;
                break;
            case CP_MODE:
                _model->maxValue = MAX_POWER_MILLS;
                _model->minValue = 0;
                break;
            case CR_MODE:
                _model->maxValue = MAX_RESISTANCE;
                _model->minValue = 1;
                _model->value = 1000; // Ensure value is at least 1 to avoid division by zero
                break;
        }
    } else if(_menuModel->selectedIndex == SETTINGS_TRANSIENT) {
        _model->transientMode = (_model->transientMode + direction + NUM_TRANSIENT_MODES) % NUM_TRANSIENT_MODES;
    }
    updateModel();
}

void Menu::updateModel() {
    _menuModel->items[SETTINGS_MODE].value = (char*)MODE_OPTIONS[_model->mode].text;
    _menuModel->items[SETTINGS_TRANSIENT].value = (char*)TRANSIENT_OPTIONS[_model->transientMode].text;

    if(_model->transientMode == TRANSIENT_MODE_ON_INT) {
        _menuModel->items[SETTINGS_TRANSIENT_ON_TIME].active = true;
        _menuModel->items[SETTINGS_TRANSIENT_OFF_TIME].active = true;
    } else {
        _menuModel->items[SETTINGS_TRANSIENT_ON_TIME].active = false;
        _menuModel->items[SETTINGS_TRANSIENT_OFF_TIME].active = false;
    }

    _view->refreschMenuContent();
}

void Menu::process() {
    // Tutaj można dodać logikę przetwarzania menu, jeśli jest potrzebna
}
