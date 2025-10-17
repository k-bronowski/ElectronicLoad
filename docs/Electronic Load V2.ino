
// Arduino Nano Electronic Load
//
// This code implements:
// - Over voltage protection, 24V ( Max. voltage measurement for INA219 is 26V )
// - Over current protection  2A  ( Max. Current measurement for INA219 is 3.2A )
// - Over temperature protection
// - Temperature measurement of the load
// - Voltage measurement
// - Current measurement
// - Power measurement
// - It calculates and display mWh
// - It calculates and display mAh
// - It calculates and display Resistace 
// - ON/OFF function of the load
// - Display time passed since the Electronic Load was powered up
// - Information displayed on 1.8 inch TFT display
//
// - This is version 1.4, it may have some small errors or bugs. In the future updates I will add new features and fix eventual bugs.

// 2024 by Valentin S. / CreaTech part of HM Projects


#include <Wire.h>
#include <Adafruit_INA219.h>
#include <Adafruit_ST7735.h>
#include <Adafruit_GFX.h>  // Include core graphics library
#include <elapsedMillis.h>

Adafruit_INA219 ina219;

// Declare pins for the display:
#define TFT_CS 10
#define TFT_DC 9
#define TFT_RST 8

// Declare pins for the temperature sensor:
#define THERMISTOR_PIN A0
#define RESISTOR_VALUE 85000

// Declare pins for the fan control:
#define FAN_PIN 7

Adafruit_ST7735 tft = Adafruit_ST7735(TFT_CS, TFT_DC, TFT_RST);

// Define the X and Y coordinates of the top-left corner of the symbol
int x = 110;
int y = 15;

elapsedMillis em;
unsigned long previousMillis = 0; // for measuring time elapsed
unsigned long currentMillis = millis();
float current = 0;
float voltage = 0;
float power = 0;
float mAh = 0.0;
float readResistance(int pin, float resistor_value);
int currentLevel = 0;
int powerLevel = 0;
int voltageLevel = 0;
int hours = 0;
int minutes = 0;
int seconds = 0;
int orientation = 3;  // initial screen orientation is 1 (portrait)
int outputState = LOW;      // tracks the current state of LED
int lastButtonState;     // the previous state of button
int currentButtonState; // the current state of button

// Set initial protection status to LOW (protection activated)
bool protectionStatus = LOW;

const int PROTECTION_PIN = 6;
const int BUZZER_PIN = 5;
const int buttonPin = 4;
const int LED_PIN = 3;

// Define threshold values for over-temperature and over-current protection
const float OVER_TEMP_THRESHOLD = 60.0; // degrees Celsius
const float TEMP_RESET_THRESHOLD = 40.0;   // Temperature threshold at which protection pin should be reset
const float OVER_CURRENT_THRESHOLD = 2000; // In mA
const float OVER_VOLTAGE_THRESHOLD = 24; // In V

// Initialize variables for time measurement
unsigned long lastMillis = 0;
unsigned long sampleTimeMillis = 1000;

void displayStartupMessage() {
  tft.fillScreen(ST7735_BLACK);  // Clear the screen
  tft.setCursor(20, tft.height() / 2 - 20);  // Centered horizontally, adjust vertical position as needed
  tft.setTextColor(ST7735_WHITE);
  tft.setTextSize(1);
  tft.println("    HM Projects ");
  tft.setCursor(20, tft.height() / 2 + 10);  // Adjust vertical position to display below the previous line
  tft.println("  Electronic Load");
  delay(3000);  // Display the message for 2 seconds, adjust as needed
  tft.fillScreen(ST7735_BLACK);  // Clear the screen again
}

void blinkLED(int times) {
  for (int i = 0; i < times; i++) {
    digitalWrite(LED_PIN, HIGH);
    delay(200);
    digitalWrite(LED_PIN, LOW);
    delay(200);
  }
}

void beep() {
  // Function to produce a short beep
  tone(BUZZER_PIN, 3000, 50); // 3000 Hz frequency for 50 milliseconds
  delay(100); // Add a short delay between beeps if needed
  noTone(BUZZER_PIN);
}

// Function to generate triple short beeps
void tripleShortBeeps() {
  for (int i = 0; i < 3; i++) {
    tone(BUZZER_PIN, 3000, 50); // 3000 Hz frequency for 50 milliseconds
    delay(150); // Delay between beeps
  }
  noTone(BUZZER_PIN); // Turn off the buzzer
}

void playTone(int frequency, int duration) {
  tone(BUZZER_PIN, frequency, duration);
  delay(duration + 20); // Add a small delay to ensure the tone is played before continuing
  noTone(BUZZER_PIN);
}

void playMelody() {
  int melody[] = {1023, 859, 1084, 3046, 0}; // Example melody (C, E, G, C, silence)
  int noteDuration = 100; // Adjust the duration of each note (ms)

  for (int i = 0; i < sizeof(melody) / sizeof(melody[0]); i++) {
    if (melody[i] == 0) {
      delay(noteDuration); // Pause for the duration of the silent note
    } else {
      playTone(melody[i], noteDuration);
    }
  }
}


void setup() {
  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(FAN_PIN, OUTPUT);
  pinMode(PROTECTION_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(FAN_PIN, LOW);  // Start with fan off
  digitalWrite(PROTECTION_PIN, LOW);
  analogWrite(LED_PIN, 0); // Start with LED off

    // Play a startup melody
  playMelody();

  currentButtonState = digitalRead(buttonPin);


// Initialize the INA219 current sensor
  ina219.begin();
  
  tft.initR(INITR_BLACKTAB);
  
    // Clear the display
  tft.fillScreen(ST7735_BLACK);

  tft.setRotation(orientation);  // set initial screen orientation  

    // Display the startup message
  displayStartupMessage();
                      

  tft.setTextWrap(false);  // By default, long lines of text are set to automatically “wrap” back to the leftmost column.
                           // To override this behavior (so text will run off the right side of the display - useful for
                           // scrolling marquee effects), use setTextWrap(false). The normal wrapping behavior is restored
                           // with setTextWrap(true).

     ina219.setCalibration_32V_2A();    // set measurement range to 32V, 2A  (do not exceed 26V!)
  // ina219.setCalibration_32V_1A();    // set measurement range to 32V, 1A  (do not exceed 26V!)
  // ina219.setCalibration_16V_400mA(); // set measurement range to 16V, 400mA
 
}

void loop() {

      float ohm = voltage / (current / 1000.0);

       // Read the analog value from the thermistor
      int raw = analogRead(THERMISTOR_PIN);

      // Calculate the resistance of the thermistor
      float resistance = RESISTOR_VALUE * ((1023.0 / raw) - 1.0);

      // Calculate the temperature in Celsius
      float steinhart;
      steinhart = resistance / 100000.0;  // (R/Ro)
      steinhart = log(steinhart);          // ln(R/Ro)
      steinhart /= 3950.0;                // 1/B * ln(R/Ro)
      steinhart += 1.0 / (25 + 273.15);   // + (1/To)
      steinhart = 1.0 / steinhart - 273.15;  // Invert and convert to Celsius

      // Calculate elapsed time in hours, minutes, and seconds
     if (em > 1000) {
       em -= 1000;
       seconds++;
       if (seconds >= 60) {
         seconds = 0;
         minutes++;
         if (minutes >= 60) {
           minutes = 0;
           hours++;
           if (hours >= 24) {
             hours = 0;
           }
         }
       }
     }
     tft.setCursor(42, 115);
     tft.setTextColor(ST7735_WHITE, ST7735_BLACK  );
     tft.setTextSize(1);  // Set text size. Goes from 0 (the smallest) to 20 (very big)
     tft.print(String(hours / 10) + String(hours % 10) + ":" + String(minutes / 10) + String(minutes % 10) + ":" + String(seconds / 10) + String(seconds % 10));
     tft.setCursor(0, 115);
     tft.print("Timer: ");

  
       // read the current, voltage, and power values from the sensor
      current = ina219.getCurrent_mA();
      voltage = ina219.getBusVoltage_V();
      power = current * voltage / 1000.0;
      float energy_mWh = ina219.getShuntVoltage_mV() * ina219.getCurrent_mA() / 3600.0;


     // Accumulate the charge (in mAh) based on the current and time elapsed
     unsigned long currentMillis = millis();
     unsigned long timeElapsedMillis = currentMillis - lastMillis;
     mAh += current * timeElapsedMillis / 3600000.0;
     lastMillis = currentMillis;

       // check if the temperature is above 45 degrees:
     if (steinhart > 45) {
     digitalWrite(FAN_PIN, HIGH);
     } else if (steinhart < 35) { // check if the temperature is below 35 degrees:
     digitalWrite(FAN_PIN, LOW);
     }

       // Check if protection needs to be activated
    if (steinhart > OVER_TEMP_THRESHOLD) {
    digitalWrite(PROTECTION_PIN, LOW);  // Over-temperature detected, set pin low
    analogWrite(LED_PIN, 0);
    tripleShortBeeps();
    blinkLED(4);  // Blink the LED four times
    }
    if (current > OVER_CURRENT_THRESHOLD) {
    digitalWrite(PROTECTION_PIN, LOW);  // Over-temperature detected, set pin low
    analogWrite(LED_PIN, 0);
    tripleShortBeeps();
    blinkLED(4);  // Blink the LED four times
    }
    if (voltage > OVER_VOLTAGE_THRESHOLD) {
    digitalWrite(PROTECTION_PIN, LOW);  // Over-temperature detected, set pin low
    analogWrite(LED_PIN, 0);
    tripleShortBeeps();
    blinkLED(4);  // Blink the LED four times
    }    
       

     // Reset mAh to 0 if no power consumption and current is 0
      if (current == 0 && mAh != 0) {
      mAh = 0;
      }    
       //If we have negative value, we stay at 0.
      if(current < 0.02){ 
        current = 0; 
       }


      if(voltage < 0.1){ 
        voltage = 0; 
       }       

             if(steinhart < 0){ 
        steinhart = 0; 
       }


      if(power < 0.02){
        power = 0;  
       }   

      if(mAh < 0){
        mAh = 0;  
       }

      if(energy_mWh < 0){
        energy_mWh = 0;  
       }       

       // Check for infinite resistance
      if (isnan(ohm) || isinf(ohm)) {
       ohm = 0;
       }
      
      char current_str[10];
      dtostrf(current/1000.0, 4, 3, current_str);

     // Format voltage
      char voltage_str[10];
     if (voltage > 10.0) {
     dtostrf(voltage, 5, 2, voltage_str); // Limit to 2 digits after the decimal point
     } else {
     dtostrf(voltage, 4, 3, voltage_str); // Keep 3 digits after the decimal point
     }

     // Format power
     char power_str[10];
     if (power > 10.0) {
     dtostrf(power, 5, 2, power_str); // Limit to 2 digits after the decimal point
     } else {
     dtostrf(power, 4, 3, power_str); // Keep 3 digits after the decimal point
     }

      char mAh_str[10];
      if (mAh == INFINITY) {
      snprintf(mAh_str, sizeof(mAh_str), "0");
      } else {
      dtostrf(mAh, 4, 5, mAh_str);
      if (strlen(mAh_str) > 5) {
      // Limit the string to 4 characters (including decimal point)
      mAh_str[5] = '\0';

      char energy_mWh_str[10];
      if (energy_mWh == INFINITY) {
      snprintf(energy_mWh_str, sizeof(energy_mWh_str), "0");
      } else {
      dtostrf(energy_mWh, 4, 5, energy_mWh_str);
      if (strlen(energy_mWh_str) > 5) {
      // Limit the string to 4 characters (including decimal point)
      energy_mWh_str[5] = '\0';
      
      char ohm_str[10];
      if (ohm == INFINITY) {
      snprintf(ohm_str, sizeof(ohm_str), "0");
      } else {
      dtostrf(ohm, 4, 5, ohm_str);
      if (strlen(ohm_str) > 5) {
      // Limit the string to 4 characters (including decimal point)
      ohm_str[5] = '\0';
     }
   }

       lastButtonState = currentButtonState;
       currentButtonState = digitalRead(buttonPin);

      if (lastButtonState == HIGH && currentButtonState == LOW) {
     // Button has been pressed
      beep(); // Produce a short beep
     // Toggle state of the protection pin
      if (outputState == LOW) {
      outputState = HIGH;
     } else {
      outputState = LOW;
     }
    // Control protection pin according to the toggled state
    digitalWrite(PROTECTION_PIN, outputState);
  }

   
      // display the current value
      tft.setCursor(0, 0);
      tft.setTextColor(ST7735_GREEN, ST7735_BLACK);  // Set color of text. We are using custom font so there is no background color supported
      tft.setTextSize(2);  // Set text size. Goes from 0 (the smallest) to 20 (very big)       
      tft.println(voltage_str);     
      tft.setCursor(80, 0);
      tft.print(" V");

      // display the power value
      tft.setCursor(0, 20);
      tft.setTextColor(ST7735_YELLOW, ST7735_BLACK);  // Set color of text. We are using custom font so there is no background color supported
      tft.setTextSize(2);  // Set text size. Goes from 0 (the smallest) to 20 (very big)
      tft.println(current_str);
      tft.setCursor(80, 20);
      tft.print(" A");

      // display the voltage value 
      tft.setTextSize(2);  // Set text size. Goes from 0 (the smallest) to 20 (very big)
      tft.setCursor(0, 40);
      tft.setTextColor(ST7735_MAGENTA, ST7735_BLACK  );  // Set color of text. We are using custom font so there is no background color supported
      tft.println(power_str);
      tft.setCursor(80, 40);
      tft.print(" W"); 

      // display the mAh value
      tft.setTextSize(1);  // Set text size. Goes from 0 (the smallest) to 20 (very big)
      tft.setCursor(0, 65);
      tft.setTextColor(ST7735_WHITE, ST7735_BLACK  );  // Set color of text. We are using custom font so there is no background color supported
      tft.println(mAh_str);
      tft.setCursor(60, 65);
      tft.print(" mAh"); 

      // display the mWh value
      tft.setTextSize(1);  // Set text size. Goes from 0 (the smallest) to 20 (very big)
      tft.setCursor(0, 80);
      tft.setTextColor(ST7735_WHITE, ST7735_BLACK  );  // Set color of text. We are using custom font so there is no background color supported
      tft.println(energy_mWh_str);
      tft.setCursor(60, 80);
      tft.print(" mWh");

      // display the Temperature value
      tft.setTextSize(1);  // Set text size. Goes from 0 (the smallest) to 20 (very big)
      tft.setCursor(127, 40);
      tft.setTextColor(ST7735_WHITE, ST7735_BLACK  );  // Set color of text. We are using custom font so there is no background color supported
      tft.println(steinhart);
      tft.setCursor(115, 40);
      tft.print("T ");

      // display the resistance value
      tft.setTextSize(1);  // Set text size. Goes from 0 (the smallest) to 20 (very big)
      tft.setCursor(0, 95);
      tft.setTextColor(ST7735_WHITE, ST7735_BLACK  );  // Set color of text. We are using custom font so there is no background color supported
      tft.println(ohm_str);
      tft.setCursor(65, 95);
      tft.print("Ohm");

      // Draw line:
      tft.drawLine(110, 105, 0, 105, ST7735_GREEN);  // Draw line (x0,y0,x1,y1,color)
      tft.drawLine(110, 128, 110, 0, ST7735_GREEN);  // Draw line (x0,y0,x1,y1,color)
      tft.drawLine(110, 60, 0, 60, ST7735_GREEN);  // Draw line (x0,y0,x1,y1,color)
      tft.drawLine(110, 106, 0, 106, ST7735_GREEN);  // Draw line (x0,y0,x1,y1,color)
      tft.drawLine(110, 61, 0, 61, ST7735_GREEN);  // Draw line (x0,y0,x1,y1,color)
      tft.drawLine(110, 76, 0, 76, ST7735_GREEN);  // Draw line (x0,y0,x1,y1,color)
      tft.drawLine(110, 91, 0, 91, ST7735_GREEN);  // Draw line (x0,y0,x1,y1,color)

       // Draw the thermometer symbol
      tft.drawRect(x+8, y-10, 5, 20, ST7735_WHITE);
      tft.fillRect(x+9, y-2, 3, 7, ST7735_RED);
      tft.fillCircle(x+10, y+10, 4, ST7735_RED);
      tft.drawCircle(x+10, y+10, 5, ST7735_WHITE);
      tft.drawLine(124, 7, 126, 7, ST7735_WHITE);  // Draw line (x0,y0,x1,y1,color)
      tft.drawLine(124, 10, 126, 10, ST7735_WHITE);  // Draw line (x0,y0,x1,y1,color)
      tft.drawLine(124, 13, 126, 13, ST7735_WHITE);  // Draw line (x0,y0,x1,y1,color)
      tft.drawLine(124, 16, 126, 16, ST7735_WHITE);  // Draw line (x0,y0,x1,y1,color)
  
      // Draw the degree symbol
      tft.fillCircle(x+25, y-3, 2, ST7735_WHITE);
      tft.drawCircle(x+25, y-3, 1, ST7735_BLACK);

      tft.setCursor(140, 17);
      tft.setTextColor(ST7735_WHITE, ST7735_BLACK);  // Set color of text. We are using custom font so there is no background color supported
      tft.setTextSize(2);  // Set text size. Goes from 0 (the smallest) to 20 (very big)       
      tft.print("C");

      tft.setCursor(115, 85);
      tft.setTextColor(ST7735_WHITE, ST7735_BLACK);  // Set color of text. We are using custom font so there is no background color supported
      tft.setTextSize(1);  // Set text size. Goes from 0 (the smallest) to 20 (very big)       
      tft.print("OTP");             

      tft.setTextSize(2);

      if(digitalRead(PROTECTION_PIN) == HIGH && digitalRead(PROTECTION_PIN) == HIGH) {
          analogWrite(LED_PIN, 255);
      // both pins are high, display "ON" in green color
      tft.setTextColor(ST7735_GREEN, ST7735_BLACK);
      tft.setCursor(122, 105);
      tft.print("ON ");
      } else {
          analogWrite(LED_PIN, 0);  
      // at least one pin is low, display "OFF" in red color
      tft.setTextColor(ST7735_RED, ST7735_BLACK);
      tft.setCursor(122, 105);
      tft.print("OFF");
     } 

         uint16_t color = ST7735_RED;
      if (steinhart < TEMP_RESET_THRESHOLD) {
      color = ST7735_GREEN;
     }
     tft.fillCircle(150, 90, 3, color);

     // Check voltage and display appropriate message
    if (voltage > OVER_VOLTAGE_THRESHOLD) {
     tft.setCursor(113, 55);
     tft.setTextColor(ST7735_RED, ST7735_BLACK);
     tft.setTextSize(1);
     tft.println("  OVP   ");
     tft.setCursor(115, 65);
     tft.println("  ON   ");
    }
    if (steinhart > OVER_TEMP_THRESHOLD) {
     tft.setCursor(113, 55);
     tft.setTextColor(ST7735_RED, ST7735_BLACK);
     tft.setTextSize(1);
     tft.println("  OTP   ");
     tft.setCursor(115, 65);
     tft.println("  ON   ");
    }    
     if (current > OVER_CURRENT_THRESHOLD) {
     tft.setCursor(113, 55);
     tft.setTextColor(ST7735_RED, ST7735_BLACK);
     tft.setTextSize(1);
     tft.println("  OCP   ");
     tft.setCursor(115, 65);
     tft.println("  ON   ");
    }
    else if (voltage < OVER_VOLTAGE_THRESHOLD && current < OVER_CURRENT_THRESHOLD && steinhart < OVER_TEMP_THRESHOLD) {
      tft.setCursor(113, 55);
      tft.setTextColor(ST7735_WHITE, ST7735_BLACK);
      tft.setTextSize(1);
      tft.print("PROTECT");
      tft.setCursor(115, 65);
      tft.print("  OFF  ");
    }
      delay(100);  //Small delay
        }
      }
    }
  }
}
