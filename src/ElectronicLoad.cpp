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
    _model->currentInMills = _model->state == STATE_ON ? currentInMillis : 0;
    computePower();
    if (_model->voltageInMills > MAX_VOLTAGE_MILLS)
    {
        onProtection(STATE_OVP);
    }
    if (_model->currentInMills > MAX_CURRENT_MILLS)
    {
        onProtection(STATE_OCP);
    }
    if (_model->power > MAX_POWER_MILLS)
    {
        onProtection(STATE_OPP);
    }

    computeResistance();
    computeSetCurrent();
    computeRuntime();
    computeTotalEnergy();
}

void ElectronicLoad::computeRuntime()
{
    if (_model->state == STATE_ON)
    {
        _model->runtimeInMillis += millis() - _startTimeinMillis;
    }
    _startTimeinMillis = millis();
}

void ElectronicLoad::computeTotalEnergy()
{
    static uint32_t lastTime = millis();
    uint32_t currentTime = millis();
    uint32_t deltaTime = currentTime - lastTime;
    if (deltaTime >= 1000 && _model->state == STATE_ON)
    { // This function can be used to compute total if needed separately{
        lastTime = currentTime;
        if (_model->state == STATE_ON)
        {
            _model->totalEnergyInMilliwatMillis += (_model->power * deltaTime) / 1000;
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
            _model->setCurrentInMills = (_model->value * 1000L) / _model->voltageInMills;
        }
        else
        {
            _model->setCurrentInMills = 0;
        }
    }
    else if (_model->mode == CR_MODE)
    {
        if (_model->value > 0)
        {
            _model->setCurrentInMills = (_model->voltageInMills) / _model->value;
        }
        else
        {
            _model->setCurrentInMills = 0;
        }
    }
}

void ElectronicLoad::onProtection(uint8_t protection)
{
    off();
    _model->state = protection;
    _model->changes |= STATE_CHANGED;
    //_view->updateOnOffStatus();

    // if(_model->protection != PROTECTION_NONE) {
    //     return; // Already in protection
    // }
    // _model->protection = protection;
    // _view->updateProtectionStatus();
    // off();
}

// void ElectronicLoad::offProtection()
// {
//     _model->protection = PROTECTION_NONE;
//     _view->updateProtectionStatus();
// }

void ElectronicLoad::setTemperature(uint8_t temperature)
{
    _model->temperature = temperature;
    if (temperature > MAX_TEMPERATURE)
    {
        onProtection(STATE_OTP);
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
    if (_menu->opened)
    {
        _menu->onRotateLeft();
        return;
    }

    _model->value = max(_model->minValue, _model->value - _model->delta); // Decrease set current by delta
    _model->changes |= VALUE_CHANGED;


    //_view->updateValue();
}

void ElectronicLoad::onRotateRight()
{
    if (_menu->opened)
    {
        _menu->onRotateRight();
        return;
    }

    _model->value = min(_model->maxValue, _model->value + _model->delta); // Increase set current by delta, max 20A
    _model->changes |= VALUE_CHANGED;
    //_view->updateValue();
}
void ElectronicLoad::onButtonLeft()
{
    if (_menu->opened)
    {
        _menu->onButtonLeft();
        return;
    }

    _model->delta = min(DELTA_MAX, _model->delta * 10);
    _model->changes |= CURSOR_CHANGED;
    //_view->updateCursor();
}

void ElectronicLoad::onButtonRight()
{
    if (_menu->opened)
    {
        _menu->onButtonRight();
        return;
    }

    _model->delta = max(DELTA_MIN, _model->delta / 10);
    _model->changes |= CURSOR_CHANGED;
    //_view->updateCursor();
}

void ElectronicLoad::onButtonOnOff()
{
    if (_menu->opened)
    {
        _menu->onButtonOnOff();
        return;
    }

    switch (_model->state)
    {
    case STATE_OFF:
        on();
        break;
    case STATE_ON:
    case STATE_PAUSE:        
    case STATE_OCP:
    case STATE_OVP:
    case STATE_OPP:
    case STATE_OTP:
        off();
        break;        
    }
}

void ElectronicLoad::onEncoderPress()
{
    if (_menu->opened)
    {
        _menu->onEncoderPress();
        return;
    }

    switch(_model->state) {
    case STATE_OFF: 
        _menu->open();
        _model->changes = ALL_CHANGED;
        break;
    case STATE_ON:
        pause();
        break;
    case STATE_PAUSE:
        on();
        break;
    }
}

void ElectronicLoad::on()
{
    _model->state = STATE_ON;
    _model->changes |= STATE_CHANGED;
    _startTimeinMillis = millis();
    _model->totalEnergyInMilliwatMillis = 0;
    digitalWrite(OFF_PIN, HIGH);
    
}

void ElectronicLoad::off()
{
    _model->state = STATE_OFF;
    _model->changes |= STATE_CHANGED;
    digitalWrite(OFF_PIN, LOW);
}

void ElectronicLoad::pause()
{
    _model->state = STATE_PAUSE;
    _model->changes |= STATE_CHANGED;
    digitalWrite(OFF_PIN, LOW);
}

void ElectronicLoad::process()
{
    if (_menu->opened)
    {
        _menu->process();
        return;
    }
    _view->redraw();
}
