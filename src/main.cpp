#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_ADS1X15.h>
#include <Adafruit_GFX.h>    // Core graphics library
#include <Adafruit_ST7735.h> // Hardware-specific library
#include <Adafruit_MCP4725.h> // DAC library
#include "Rotary.h" //Rotary encoder library
#include "TimerOne.h"
#include "Keyboard.h"
#include "ElectronicLoad.h"
#include "Display.h"
#include "CurrentDriver.h"
#include "Measure.hh"






#define TFT_CS 10
#define TFT_RST 8
#define TFT_DC 9
#define TFT_SCLK 13 // Hardware SPI clock pin
#define TFT_MOSI 11 // Hardware SPI data pin



#define ENC_CLK 2 // DD2
#define ENC_DT 3  // DD3

#define FUN_PIN 5 // PD5

#define LEFT_BTN (1 << 0) // A0  PC0
#define RIGHT_BTN (1 << 1) // A1  PC1
#define ON_OFF_BTN (1 << 2) // A2  PC2
#define ENC_BTN (1 << 3) // A3  PC3
#define BUTTONS_MASK (LEFT_BTN | RIGHT_BTN | ON_OFF_BTN | ENC_BTN) // Mask for buttons connected to PC0-PC3
#define BUTTONS_PORT PORTC
#define BUTTONS_PIN PINC
#define BUTTONS_DDR DDRC


Adafruit_ADS1115 ads;
Adafruit_ST7735 tft = Adafruit_ST7735(TFT_CS, TFT_DC, TFT_RST);
Adafruit_MCP4725 dac;

int16_t adc0 = 0;
int16_t adc1 = 0;
int16_t adc2 = 0;
int16_t adc3 = 0; // ADC values for channels 0-3
uint8_t measureCycle = 0; // Variable to track the measurement cycle
volatile int16_t setCurrent = 0; // Set current in mA
volatile int16_t delta = 10; // Change in set current per encoder step in mA
float current = 0;
float voltage = 0;
float power = 0;
float resistance = 0;
int temperature = 0;

Rotary rotary = Rotary(ENC_CLK, ENC_DT);
volatile bool encoderChanged = false;    // Flag indicating encoder change
Keyboard keyboard(&BUTTONS_PIN, &BUTTONS_DDR, &BUTTONS_PORT, BUTTONS_MASK);

ElectronicLoadModel loadModel;
ElectronicLoad electronicLoad(&loadModel);
CurrentDriver currentDriver(&dac, &loadModel);
Measure measure(&ads);
Display display(&tft, &loadModel);

// float getCurrent();
// float getVoltage();
// float getTemperature();
void rotate();

boolean on = false;

void setup()
{
  //setupEncoder();

  Serial.begin(9600);
  Serial.println("Electronic Load 2 started");
  Serial.println();
  delay(2000);

  //ads.begin(0x48, &Wire); // Initialize the ADS1115 with the default I2C address 0x48
  currentDriver.begin();
  measure.begin();
  display.begin();

  // Setup encoder pins and interrupts
  attachInterrupt(0, rotate, CHANGE);
  attachInterrupt(1, rotate, CHANGE);
  
  Timer1.initialize(1000);
  Timer1.attachInterrupt(Keyboard::isr);
}

void loop()
{

  electronicLoad.setCurrent(measure.getCurrent());
  electronicLoad.setVoltage(measure.getVoltage());
  int temp = measure.getTemperature();
  electronicLoad.setTemperature(temp);

  static bool fanRunning = false;
  static const int HYSTERESIS = 5; // 5 stopni histerezy

  if (!fanRunning && temp >= (40 + HYSTERESIS)) {
    fanRunning = true; // Włącz wentylator
  } else if (fanRunning && temp < (40 - HYSTERESIS)) {
    fanRunning = false; // Wyłącz wentylator
  }

  if (!fanRunning) {
    analogWrite(FUN_PIN, 0); // Turn off fan
  } else if (temp < 80) {
    int funSpeed = map(temp, 40, 80, 128, 255);
    analogWrite(FUN_PIN, funSpeed); // Set fan speed based on temperature
  } else {
    analogWrite(FUN_PIN, 255); // Set fan to max speed
  }

  currentDriver.process();


  if(keyboard.keyPressed()) {
    uint8_t key = keyboard.getKey();
    
    Serial.print("Key pressed: ");
    Serial.println(key, BIN);

    if(key & LEFT_BTN){
      Serial.println("Left button action");
      electronicLoad.onButtonLeft();
    } else if(key & RIGHT_BTN){
      Serial.println("Right button action");
      electronicLoad.onButtonRight();
    } else if(key & ON_OFF_BTN){
      Serial.println("On/Off button action");
      electronicLoad.onButtonOnOff();
      
    } else if(key & ENC_BTN){
      Serial.println("Encoder button action");
      float v = measure.getVoltage();
      Serial.print(",   Voltage: ");
      Serial.println(v);
    }
  }
  display.update();
}

void rotate() {
  unsigned char result = rotary.process();
  if (result == DIR_CW) {
    electronicLoad.onRotateRight();
  } else if (result == DIR_CCW) {
    electronicLoad.onRotateLeft();
  }
}

// do1msTick removed; Timer ISR now calls Keyboard::isr which forwards to keyboard.process()

// float getCurrent()
// {
//   if(measureCycle == 0) {
//     adc0 = ads.readADC_SingleEnded(0);
//   } else if(measureCycle == 1) {
//     adc1 = ads.readADC_SingleEnded(1);
//   } else if(measureCycle == 2) {
//     adc2 = ads.readADC_SingleEnded(2);
//   } else {
//     return current;
//   }
  

  // long adcValue1 = ads.readADC_SingleEnded(0); // readADC_Differential_0_1();
  // long adcValue2 = ads.readADC_SingleEnded(1); // readADC_Differential_0_3();
  // long adcValue3 = ads.readADC_SingleEnded(2); // readADC_Differential_1_3();
  // Serial.print("A1: ");
  // Serial.print(adcValue1);

  // Serial.print(", A2: ");
  // Serial.print(adcValue2);
  // Serial.print(", A3: ");
  // Serial.print(adcValue3);
//   long adcValue = max(adc0 + adc1 + adc2 + adc3, 0); // Combine ADC values, ensuring non-negative
//   // Serial.print(", AI: ");
//   // Serial.print(adcValue);

//   return map(adcValue, 0, 2600, 0, 5000) / 1000.0; // Map ADC value to a range
// }

// float getVoltage()
// {
//   if(measureCycle == 3) {
//     long adcValue = max(ads.readADC_SingleEnded(3), 0); // Read from the fourth channel
//     // Serial.print(". AU: ");
//     // Serial.print(adcValue);
//     return map(adcValue, 0, 4756, 0, 10000) / 1000.0; // Map ADC value to a range   
//   } else {
//     // If measureCycle is not 3, return the last known voltage
//     return voltage;
//   }
// }

// float getTemperature()
// {
//   int adcValue = analogRead(TEMP_PIN);

//   // Convert ADC value to resistance
//   float resistance = SERIES_RESISTOR / ((1023.0 / adcValue) - 1.0);

//   // Debug output
//   // Serial.print(", ADC: ");
//   // Serial.print(adcValue);
//   // Serial.print(", R: ");
//   // Serial.print(resistance);

//   // Convert resistance to temperature using Steinhart-Hart equation
//   float steinhart;
//   steinhart = resistance / THERMISTOR_NOMINAL;       // (R/Ro)
//   steinhart = log(steinhart);                        // ln(R/Ro)
//   steinhart /= B_COEFFICIENT;                        // 1/B * ln(R/Ro)
//   steinhart += 1.0 / (TEMPERATURE_NOMINAL + 273.15); // + (1/To)
//   steinhart = 1.0 / steinhart;                       // Invert
//   steinhart -= 273.15;                               // convert to C

//   return map(steinhart, 25, 60, 25, 80); // Map temperature to a range (25-120 C to 0-100)
// }

// void displaySetCurrentValue() {
//   char set_current_str[10];
//   dtostrf(setCurrent / 1000.0, 4, 3, set_current_str);
//   tft.setCursor(0, 110);
//   tft.setTextColor(ST7735_WHITE, ST7735_BLACK); // Set color of text. We are using custom font so there is no background color supported
//   tft.setTextSize(2);                           // Set text size. Goes from 0 (the smallest) to 20 (very big)
//   tft.println(set_current_str);
//   tft.setCursor(80, 110);
//   tft.print(" A");
// }

// void displayVoltagetValue() {
// char voltage_str[10];
//   if (voltage > 10.0)
//   {
//     dtostrf(voltage, 5, 2, voltage_str); // Limit to 2 digits after the decimal point
//   }
//   else
//   {
//     dtostrf(voltage, 4, 3, voltage_str); // Keep 3 digits after the decimal point
//   }

//   tft.setCursor(0, 0);
//   tft.setTextColor(ST7735_YELLOW, ST7735_BLACK); // Set color of text. We are using custom font so there is no background color supported
//   tft.setTextSize(2);                           // Set text size. Goes from 0 (the smallest) to 20 (very big)
//   tft.println(voltage_str);
//   tft.setCursor(80, 0);
//   tft.print(" V");
// }

// void displayCurrentValue() {
//   char current_str[10];
//   //dtostrf(current / 1000.0, 4, 3, current_str);
//   dtostrf(current, 4, 3, current_str);
//   tft.setCursor(0, 20);
//   tft.setTextColor(ST7735_CYAN, ST7735_BLACK); // Set color of text. We are using custom font so there is no background color supported
//   tft.setTextSize(2);                            // Set text size. Goes from 0 (the smallest) to 20 (very big)
//   tft.println(current_str);
//   tft.setCursor(80, 20);
//   tft.print(" A");
// }

// void displayPowerValue() {
//   char power_str[10];
//      if (power > 10.0) {
//      dtostrf(power, 5, 2, power_str); // Limit to 2 digits after the decimal point
//      } else {
//      dtostrf(power, 4, 3, power_str); // Keep 3 digits after the decimal point
//      }
//   tft.setTextSize(2); // Set text size. Goes from 0 (the smallest) to 20 (very big)
//   tft.setCursor(0, 40);
//   tft.setTextColor(ST7735_MAGENTA, ST7735_BLACK); // Set color of text. We are using custom font so there is no background color supported
//   tft.println(power_str);
//   tft.setCursor(80, 40);
//   tft.print(" W");
// }

// void displayTemperatureValue() {
//   tft.setTextSize(1); // Set text size. Goes from 0 (the smallest) to 20 (very big)
//   tft.setCursor(127, 40);
//   tft.setTextColor(ST7735_WHITE, ST7735_BLACK); // Set color of text. We are using custom font so there is no background color supported
//   tft.println(temperature);
//   tft.setCursor(115, 40);
//   tft.print("T ");
// }

// void drawScreen2()
// {

//   displayVoltagetValue();
//   displayCurrentValue();
//   displayPowerValue();
//   displayTemperatureValue();
//   //displaySetCurrentValue();

//   // display the mAh value
//   tft.setTextSize(1); // Set text size. Goes from 0 (the smallest) to 20 (very big)
//   tft.setCursor(0, 65);
//   tft.setTextColor(ST7735_WHITE, ST7735_BLACK); // Set color of text. We are using custom font so there is no background color supported
//   tft.println("---"); //tft.println(mAh_str);
//   tft.setCursor(60, 65);
//   tft.print(" mAh");

//   // display the mWh value
//   tft.setTextSize(1); // Set text size. Goes from 0 (the smallest) to 20 (very big)
//   tft.setCursor(0, 80);
//   tft.setTextColor(ST7735_WHITE, ST7735_BLACK); // Set color of text. We are using custom font so there is no background color supported
//   tft.println("---"); //tft.println(energy_mWh_str);
//   tft.setCursor(60, 80);
//   tft.print(" mWh");

//   // display the resistance value
//   tft.setTextSize(1); // Set text size. Goes from 0 (the smallest) to 20 (very big)
//   tft.setCursor(0, 95);
//   tft.setTextColor(ST7735_WHITE, ST7735_BLACK); // Set color of text. We are using custom font so there is no background color supported
//   tft.println("---"); //tft.println(ohm_str);
//   tft.setCursor(65, 95);
//   tft.print("Ohm");

  
// }

// void drawLayout() {
// // // Draw line:
// //   tft.drawLine(110, 105, 0, 105, ST7735_GREEN); // Draw line (x0,y0,x1,y1,color)
// //   tft.drawLine(110, 128, 110, 0, ST7735_GREEN); // Draw line (x0,y0,x1,y1,color)
// //   tft.drawLine(110, 60, 0, 60, ST7735_GREEN);   // Draw line (x0,y0,x1,y1,color)
// //   tft.drawLine(110, 106, 0, 106, ST7735_GREEN); // Draw line (x0,y0,x1,y1,color)
// //   tft.drawLine(110, 61, 0, 61, ST7735_GREEN);   // Draw line (x0,y0,x1,y1,color)
// //   tft.drawLine(110, 76, 0, 76, ST7735_GREEN);   // Draw line (x0,y0,x1,y1,color)
// //   tft.drawLine(110, 91, 0, 91, ST7735_GREEN);   // Draw line (x0,y0,x1,y1,color)

// //   // Draw the thermometer symbol
// //   tft.drawRect(x + 8, y - 10, 5, 20, ST7735_WHITE);
// //   tft.fillRect(x + 9, y - 2, 3, 7, ST7735_RED);
// //   tft.fillCircle(x + 10, y + 10, 4, ST7735_RED);
// //   tft.drawCircle(x + 10, y + 10, 5, ST7735_WHITE);
// //   tft.drawLine(124, 7, 126, 7, ST7735_WHITE);   // Draw line (x0,y0,x1,y1,color)
// //   tft.drawLine(124, 10, 126, 10, ST7735_WHITE); // Draw line (x0,y0,x1,y1,color)
// //   tft.drawLine(124, 13, 126, 13, ST7735_WHITE); // Draw line (x0,y0,x1,y1,color)
// //   tft.drawLine(124, 16, 126, 16, ST7735_WHITE); // Draw line (x0,y0,x1,y1,color)

// //   // Draw the degree symbol
// //   tft.fillCircle(x + 25, y - 3, 2, ST7735_WHITE);
// //   tft.drawCircle(x + 25, y - 3, 1, ST7735_BLACK);

// //   tft.setCursor(140, 17);
// //   tft.setTextColor(ST7735_WHITE, ST7735_BLACK); // Set color of text. We are using custom font so there is no background color supported
// //   tft.setTextSize(2);                           // Set text size. Goes from 0 (the smallest) to 20 (very big)
// //   tft.print("C");

// //   tft.setCursor(115, 85);
// //   tft.setTextColor(ST7735_WHITE, ST7735_BLACK); // Set color of text. We are using custom font so there is no background color supported
// //   tft.setTextSize(1);                           // Set text size. Goes from 0 (the smallest) to 20 (very big)
// //   tft.print("OTP");

// //   displaySetCurrentValue();
// }


// // Check if encoder button is pressed
// // bool isEncoderButtonPressed() {
// //   static unsigned long lastDebounceTime = 0;
// //   static bool lastButtonState = HIGH;
// //   static bool buttonState = HIGH;
  
// //   bool reading = digitalRead(ENC_SW);
  
// //   if (reading != lastButtonState) {
// //     lastDebounceTime = millis();
// //   }
  
// //   if ((millis() - lastDebounceTime) > 50) {  // 50ms debounce
// //     if (reading != buttonState) {
// //       buttonState = reading;
// //       if (buttonState == LOW) {
// //         return true;  // Button pressed
// //       }
// //     }
// //   }
  
// //   lastButtonState = reading;
// //   return false;
// // }
