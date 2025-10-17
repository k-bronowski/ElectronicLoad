#ifndef CONFIGURATION_HH
#define CONFIGURATION_HH

// Thermistor parameters for NTC 100k thermistor (optimized for 25-120°C range)
#define THERMISTOR_NOMINAL 100000 // resistance at 25 degrees C (100kΩ)
#define TEMPERATURE_NOMINAL 25    // temp. for nominal resistance (always 25 C)
#define SERIES_RESISTOR 10000     // optimized value for max precision in 25-120°C range (10kΩ)
#define B_COEFFICIENT 3950        // The beta coefficient of the thermistor (adjusted for better accuracy)
#define TEMP_PIN A6 // PA6


#endif