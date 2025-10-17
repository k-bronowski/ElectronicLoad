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

float Measure::getVoltage()
{
    _adc->setGain(GAIN_EIGHT); // 8x gain   +/- 0.512V  1 bit = 0.25mV
    long adcValue = max(_adc->readADC_Differential_2_3(), 0); // Read from the fourth channel
    return ((adcValue / 32768.0) * 0.512 * 100);
}

float Measure::getCurrent()
{
    _adc->setGain(GAIN_SIXTEEN); // 16x gain   +/- 0.256V  1 bit = 0.125mV
    long adcValue = max(_adc->readADC_Differential_0_1(), 0); // Read from the third channel
    return ((adcValue / 32768.0) * 0.256 / 0.1) * 3;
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