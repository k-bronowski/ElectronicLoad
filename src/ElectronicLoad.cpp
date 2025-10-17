#include "ElectronicLoad.h"

ElectronicLoad::ElectronicLoad(ElectronicLoadModel * model) {
    _model = model;
    _model->voltage = 0;
    _model->current = 0;
    _model->power = 0;
    _model->resistance = 0;
    _model->temperature = 0;
    _model->setCurrent = 0;
    _model->delta = 10;
}

void ElectronicLoad::setVoltage(float voltage) {
    _model->voltage = voltage;
    _model->averageVoltage = voltageFilter.calculate(voltage);
    computePower();
    computeResistance();
}

void ElectronicLoad::setCurrent(float current) {
    _model->current = current;
    _model->averageCurrent = currentFilter.calculate(current);
    computePower();
    computeResistance();
}

void ElectronicLoad::setTemperature(float temperature) {
    _model->temperature = temperature;
}

void ElectronicLoad::computePower() {
    _model->power = _model->voltage * _model->current;
}

void ElectronicLoad::computeResistance() {
    if (_model->current != 0) {
        _model->resistance = _model->voltage / _model->current;
    } else {
        _model->resistance = 0; // Avoid division by zero
    }
}

void ElectronicLoad::onRotateLeft() {
    _model->setCurrent = max(0, _model->setCurrent - _model->delta); // Decrease set current by delta
}

void ElectronicLoad::onRotateRight() {
    _model->setCurrent = min(I_MAX * 1000, _model->setCurrent + _model->delta); // Increase set current by delta, max 20A
}
void ElectronicLoad::onButtonLeft() {
    _model->delta = min(DELTA_MAX, _model->delta * 10);
}

void ElectronicLoad::onButtonRight() {
    _model->delta = max(DELTA_MIN, _model->delta / 10);
}

void ElectronicLoad::onButtonOnOff() {
    _model->on = !_model->on;
}


