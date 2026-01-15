#ifndef CONFIGURATION_HH
#define CONFIGURATION_HH

#define TFT_CS 8
#define TFT_RST 9
#define TFT_DC 10
#define TFT_SCLK 13 // Hardware SPI clock pin
#define TFT_MOSI 11 // Hardware SPI data pin

#define ENC_DT 2  // DD2
#define ENC_CLK 3 // DD3


#define TEMP_PIN A6 // PA6

#define OFF_PIN 4 // PD4
#define FUN_PIN 5 // PD5
#define TRIGGER_PIN 6 // PD6
#define BUZZER_PIN 7 // PD7

#define RIGHT_BTN (1 << 0) // A0  PC0
#define LEFT_BTN (1 << 1) // A1  PC1
#define ON_OFF_BTN (1 << 2) // A2  PC2
#define ENC_BTN (1 << 3) // A3  PC3
#define ENC_LEFT (1 << 4) // Virtually not used
#define ENC_RIGHT (1 << 5) // Virtually not used

// Thermistor parameters for NTC 100k thermistor (optimized for 25-120°C range)
#define THERMISTOR_NOMINAL 100000 // resistance at 25 degrees C (100kΩ)
#define TEMPERATURE_NOMINAL 25    // temp. for nominal resistance (always 25 C)
#define SERIES_RESISTOR 10000     // optimized value for max precision in 25-120°C range (10kΩ)
#define B_COEFFICIENT 3950        // The beta coefficient of the thermistor (adjusted for better accuracy)


#define MAX_VOLTAGE_MILLS 31000 // Maximum voltage in millivolts
#define MAX_CURRENT_MILLS 8100  // Maximum current in milliamps
#define MAX_POWER_MILLS 151000  // Maximum power in milliwatts
#define MAX_TEMPERATURE 90          // Maximum temperature in Celsius
#define MAX_RESISTANCE 20000 // Maximum resistance in ohms 20kΩ

// Color definitions
#define BLACK 0x0000
#define BLUE 0x001F
#define RED 0xF800
#define GREEN 0x07E0
#define CYAN 0x07FF
#define MAGENTA 0xF81F
#define YELLOW 0xFFE0
#define WHITE 0xFFFF
#define GRAY 0x7BEF
#define DARKGRAY 0x8410
#define DARKESTGRAY 0x4208
#define LIGHTGRAY 0xC618

#define DISPALY_WIDTH 160
#define DISPLAY_HEIGHT 128


#endif