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
    // Serial.print("ADC Voltage Value: ");
    // Serial.println(adcValue);
    if(adcValue < 0){
        return 0;
    }
    if(adcValue <= FOR_05_V_VALUE){
        return map(adcValue, FOR_0V_VALUE, FOR_05_V_VALUE, 0, 500);
    }
    if(adcValue <= FOR_2V_VALUE){
        return map(adcValue, FOR_05_V_VALUE, FOR_2V_VALUE, 500, 2000);
    }
    if(adcValue <= FOR_5V_VALUE){
        return map(adcValue, FOR_2V_VALUE, FOR_5V_VALUE, 2000, 5000);
    }
    if(adcValue <= FOR_10V_VALUE){
        return map(adcValue, FOR_5V_VALUE, FOR_10V_VALUE, 5000, 10000);
    }
    if(adcValue <= FOR_20V_VALUE){
        return map(adcValue, FOR_10V_VALUE, FOR_20V_VALUE, 10000, 20000);
    }
    return map(adcValue, FOR_20V_VALUE, FOR_30V_VALUE, 20000, 30000);
}

uint16_t Measure::getCurrentInMills()
{
    _adc->setGain(GAIN_FOUR); // 4x gain   +/- 1.024V  1 bit = 0.5mV
    long adcValue = max(_adc->readADC_Differential_0_1(), 0L); // Read from the third channel
    // Serial.print("ADC Current Value: ");
    // Serial.println(adcValue);

    if(adcValue < 0){
        return 0;
    }
    if(adcValue <= FOR_1A_VALUE){
        return map(adcValue, 0, FOR_1A_VALUE, 0, 1000);
    }
    if(adcValue <= FOR_2A_VALUE){
        return map(adcValue, FOR_1A_VALUE, FOR_2A_VALUE, 1000, 2000);
    }
    if(adcValue <= FOR_3A_VALUE){
        return map(adcValue, FOR_2A_VALUE, FOR_3A_VALUE, 2000, 3000);
    }
    if(adcValue <= FOR_4A_VALUE){
        return map(adcValue, FOR_3A_VALUE, FOR_4A_VALUE, 3000, 4000);
    }
    return map(adcValue, FOR_4A_VALUE, FOR_5A_VALUE, 4000, 5000);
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