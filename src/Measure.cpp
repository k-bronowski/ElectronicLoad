#include "Measure.hh"
#include "Configuration.hh"

Measure::Measure(Adafruit_ADS1115 *adc)
{
    _adc = adc;
}

void Measure::begin(int8_t address)
{
    _adc->begin(address, &Wire); // Initialize the ADS1115 with the specified I2C address
    _adc->setGain(GAIN_FOUR);    // 4x gain   +/- 1.024V  1 bit = 0.5m
}

uint16_t Measure::getVoltageInMills()
{
    _adc->setGain(GAIN_EIGHT); // 8x gain   +/- 0.512V  1 bit = 0.25mV
    long adcValue = max(_adc->readADC_Differential_2_3(), 0L); // Read from the fourth channel
    //Serial.print("ADC Voltage Value: ");
    //Serial.println(adcValue);
    if(adcValue <= 1252){
        return map(adcValue, 0, 1252, 0, 2000);
    }
    if(adcValue <= 3165){
        return map(adcValue, 1252, 3165, 2000, 5000);
    }
    if(adcValue <= 6345){
        return map(adcValue, 3165, 6345, 5000, 10000);
    }
    if(adcValue <= 13090){
        return map(adcValue, 6345, 12705, 10000, 20000);
    }
    return map(adcValue, 12705, 19072, 20000, 30000);
}

uint16_t Measure::getCurrentInMills()
{
    _adc->setGain(GAIN_FOUR); // 4x gain   +/- 1.024V  1 bit = 0.5mV
    long adcValue = max(_adc->readADC_Differential_0_1(), 0L); // Read from the third channel
    // Serial.print("ADC Current Value: ");
    // Serial.println(adcValue);

    if(adcValue <= 3228){
        return map(adcValue, 0, 3228, 0, 1000);
    }
    if(adcValue <= 6463){
        return map(adcValue, 3228, 6463, 1000, 2000);
    }
    if(adcValue <= 10029){
        return map(adcValue, 6463, 9802, 2000, 3000);
    }
    if(adcValue <= 13448){
        return map(adcValue, 9802, 13086, 3000, 4000);
    }
    return map(adcValue, 13086, 16347, 4000, 5000);
}

int Measure::getTemperature() {
  int adcValue = analogRead(TEMP_PIN);

  // Convert ADC value to resistance
  float resistance = SERIES_RESISTOR / ((1023.0 / adcValue) - 1.0);

  // Convert resistance to temperature using Steinhart-Hart equation
  float steinhart;
  steinhart = resistance / THERMISTOR_NOMINAL;       // (R/Ro)
  steinhart = log(steinhart);                        // ln(R/Ro)
  steinhart /= B_COEFFICIENT;                        // 1/B * ln(R/Ro)
  steinhart += 1.0 / (TEMPERATURE_NOMINAL + 273.15); // + (1/To)
  steinhart = 1.0 / steinhart;                       // Invert
  steinhart -= 273.15;                               // convert to C

  return map(steinhart, 25, 60, 25, 80); // Map temperature to a range (25-120 C to 0-100)
}