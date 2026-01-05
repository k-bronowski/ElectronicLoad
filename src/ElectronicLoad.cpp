#include "ElectronicLoad.h"

// ElectronicLoad::ElectronicLoad(ElectronicLoadModel * model, ElectronicLoadSettings * settings)
// {
//     _model = model;
//     _settings = settings;
//     // _model->voltageInMills = 0;
//     // _model->currentInMills = 0;
//     // _model->power = 0;
//     // _model->resistance = 0;
//     // _model->temperature = 0;
//     // _model->value = 0;
//     // _model->maxValue = MAX_CURRENT_MILLS;
//     // _model->delta = 10;
//     // _model->updatedFlags = UPDATED_ALL_FLAGS;

//     pinMode(OFF_PIN, OUTPUT);
//     digitalWrite(OFF_PIN, LOW);
// }

void ElectronicLoad::setVoltageAndCurrent(uint16_t voltageInMillis, uint16_t currentInMillis)
{
    _model->voltageInMills = voltageInMillis;
    _model->currentInMills = _model->on ? currentInMillis : 0;
    computePower();
    if (_model->voltageInMills > MAX_VOLTAGE_MILLS)
    {
        onProtection(OVER_VOLTAGE_PROTECTION);
    }
    if (_model->currentInMills > MAX_CURRENT_MILLS)
    {
        onProtection(OVER_CURRENT_PROTECTION);
    }
    if (_model->power > MAX_POWER_MILLS)
    {
        onProtection(OVER_POWER_PROTECTION);
    }

    computeResistance();
    computeSetCurrent();
    computeRuntime();
    computeTotalEnergy();
}

void ElectronicLoad::computeRuntime()
{
    if (_model->on)
    {
        _model->runtimeInMillis = millis() - _startTimeinMillis;
    }
}

void ElectronicLoad::computeTotalEnergy()
{
    static uint32_t lastTime = millis();
    uint32_t currentTime = millis();
    uint32_t deltaTime = currentTime - lastTime;
    if (deltaTime >= 1000 && _model->on)
    { // This function can be used to compute total if needed separately{
        lastTime = currentTime;
        if (_model->on)
        {
            _model->totalEnergyInMilliwatMillis +=  (_model->power * deltaTime) /1000;
        }
    }
}

void ElectronicLoad::computeSetCurrent()
{
    if (_model->mode == CC_MODE)
    {
        _model->setCurrentInMills = _model->value;
    }
    else if (_model->mode == CP_MODE)
    {
        if (_model->voltageInMills > 0)
        {
            _model->setCurrentInMills = (_model->value * 1000UL) / _model->voltageInMills;
        }
        else
        {
            _model->setCurrentInMills = 0;
        }
    }
    else if (_model->mode == CR_MODE)
    {
        if (_model->resistance > 0)
        {
            _model->setCurrentInMills = (_model->voltageInMills * 1000UL) / _model->resistance;
        }
        else
        {
            _model->setCurrentInMills = 0;
        }
    }
}

void ElectronicLoad::onProtection(uint8_t protection)
{
    _model->protection = protection;
    _view->updateProtectionStatus();
    off();
}

void ElectronicLoad::offProtection()
{
    _model->protection = PROTECTION_NONE;
    _view->updateProtectionStatus();
}

void ElectronicLoad::setTemperature(uint8_t temperature)
{
    _model->temperature = temperature;
    if (temperature > MAX_TEMPERATURE)
    {
        onProtection(OVER_TEMPERATURE_PROTECTION);
    }
}

void ElectronicLoad::computePower()
{
    _model->power = (uint32_t)(_model->voltageInMills) * (uint32_t)(_model->currentInMills) / (uint32_t)(1000); // Convert to milliwatts
}

void ElectronicLoad::computeResistance()
{
    if (_model->currentInMills != 0)
    {
        _model->resistance = (_model->voltageInMills * 1000UL) / _model->currentInMills; // Convert to ohms
    }
    else
    {
        _model->resistance = 0; // Avoid division by zero
    }
}

void ElectronicLoad::onRotateLeft()
{
    if(_menu->opened) {
        _menu->onRotateLeft();
        return;
    }

    _model->value = max(0, _model->value - _model->delta); // Decrease set current by delta
    _view->updateValue();
}

void ElectronicLoad::onRotateRight()
{
    if(_menu->opened) {
        _menu->onRotateRight();
        return;
    }

    _model->value = min(_model->maxValue, _model->value + _model->delta); // Increase set current by delta, max 20A
    _view->updateValue();
}
void ElectronicLoad::onButtonLeft()
{
    if(_menu->opened) {
        _menu->onButtonLeft();
        return;
    }

    _model->delta = min(DELTA_MAX, _model->delta * 10);
    _view->updateCursor();
}

void ElectronicLoad::onButtonRight()
{
    if(_menu->opened) {
        _menu->onButtonRight();
        return;
    }

    _model->delta = max(DELTA_MIN, _model->delta / 10);
    _view->updateCursor();
}

void ElectronicLoad::onButtonOnOff()
{
    if(_menu->opened) {
        _menu->onButtonOnOff();
        return;
    }

    if (_model->protection != PROTECTION_NONE)
    {
        offProtection();
    }
    else
    {
        toggle();
    }
}

void ElectronicLoad::on()
{
    _model->on = true;
    _view->updateOnOffStatus();
    _startTimeinMillis = millis();
    _model->totalEnergyInMilliwatMillis = 0;
    digitalWrite(OFF_PIN, HIGH);
}

void ElectronicLoad::off()
{
    _model->on = false;
    _view->updateOnOffStatus();
    digitalWrite(OFF_PIN, LOW);
}

void ElectronicLoad::toggle()
{
    if (_model->on)
    {
        off();
    }
    else
    {
        on();
    }
}

void ElectronicLoad::onEncoderPress()
{
    Serial.println("Encoder Press");
    if(_model->on) {
        return;
    }

    if(_menu->opened) {
        _menu->onEncoderPress();
        return;
    } else {
        _menu->open();
        _view->updateAll();
        return;
    }
}

void ElectronicLoad::menuOn()
{
   _menu->open();
   _view->updateAll();
}

// void ElectronicLoad::menuOff()
// {
//    _model->menuActive = false;
//    _model->updatedFlags |= UPDATED_ALL_FLAGS;
// }

// void ElectronicLoad::toggelMode()
// {
//     switch (_settings->mode)
//     {
//     case CC_MODE:
//         setConstantPowerMode();
//         break;
//     case CP_MODE:
//         setConstantResistanceMode();
//         break;
//     case CR_MODE:
//         setConstantCurrentMode();
//         break;
//     }
// }

// void ElectronicLoad::setConstantCurrentMode()
// {
//     _settings->mode = CC_MODE;
//     _model->maxValue = MAX_CURRENT_MILLS;
//     _view->updateModeStatus();
// }

// void ElectronicLoad::setConstantPowerMode()
// {
//     _settings->mode = CP_MODE;
//     _model->maxValue = MAX_POWER_MILLS;
//     _view->updateModeStatus();
// }

// void ElectronicLoad::setConstantResistanceMode()
// {
//     _settings->mode = CR_MODE;
//     _model->maxValue = MAX_VOLTAGE_MILLS; // Temporary, adjust as needed
//     _view->updateModeStatus();
// }

void ElectronicLoad::process()
{   if(_menu->opened) {
        _menu->process();
        return;
    }
    _view->redraw();
}
