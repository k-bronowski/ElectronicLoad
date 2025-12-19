#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_ADS1X15.h>
#include <Adafruit_GFX.h>     // Core graphics library
#include <Adafruit_ST7735.h>  // Hardware-specific library
#include <Adafruit_MCP4725.h> // DAC library
#include "Rotary.h"           //Rotary encoder library
#include "TimerOne.h"
#include "Keyboard.h"
#include "ElectronicLoad.h"
#include "Display.h"
#include "CurrentDriver.h"
#include "Measure.hh"
#include "Configuration.hh"
#include "FunDriver.hh"
#include "Menu.hh"
#include "MenuView.h"
#include "ElectronicLoadModel.hh"

#define BUTTONS_MASK (LEFT_BTN | RIGHT_BTN | ON_OFF_BTN | ENC_BTN) // Mask for buttons connected to PC0-PC3
#define BUTTONS_PORT PORTC
#define BUTTONS_PIN PINC
#define BUTTONS_DDR DDRC

#define LEFT_BTN_EVENT LEFT_BTN
#define RIGHT_BTN_EVENT RIGHT_BTN
#define ON_OFF_BTN_EVENT ON_OFF_BTN
#define ENC_BTN_EVENT ENC_BTN
#define ENC_LEFT_EVENT DIR_CW
#define ENC_RIGHT_EVENT DIR_CCW

Adafruit_ADS1115 ads;
Adafruit_MCP4725 dac;

int16_t adc0 = 0;
int16_t adc1 = 0;
int16_t adc2 = 0;
int16_t adc3 = 0;                // ADC values for channels 0-3
uint8_t measureCycle = 0;        // Variable to track the measurement cycle
volatile int16_t setCurrent = 0; // Set current in mA
volatile int16_t delta = 10;     // Change in set current per encoder step in mA
float current = 0;
float voltage = 0;
float power = 0;
float resistance = 0;
int temperature = 0;

Adafruit_ST7735 display(TFT_CS, TFT_DC, TFT_RST);

Rotary rotary = Rotary(ENC_CLK, ENC_DT);
volatile bool encoderChanged = false; // Flag indicating encoder change
Keyboard keyboard(&BUTTONS_PIN, &BUTTONS_DDR, &BUTTONS_PORT, BUTTONS_MASK);

ElectronicLoadSettings settings;
MenuView menuView(&display);
Menu menu(&settings, &menuView);

CurrentDriver currentDriver(&dac, &electronicLoadModel);
Measure measure(&ads);
Display electronicLoadView(&electronicLoadModel, &menu, &settings, &display);
FunDriver funDriver;

ElectronicLoad electronicLoad(&electronicLoadModel, &settings, &currentDriver, &measure, &electronicLoadView, &funDriver, &menu);

void rotate()
{
  unsigned char result = rotary.process();
  if (result == DIR_CW)
  {
    electronicLoad.onRotateRight();
  }
  else if (result == DIR_CCW)
  {
    electronicLoad.onRotateLeft();
  }
}

boolean on = false;

// void oneSecondTick(uint32_t counter)
// {

// }

uint32_t volatile counter = 0;
void oneMilliSecondTick()
{
  Keyboard::isr();
  // counter++;
  // if(counter >= 1000) {
  //   oneSecondTick(counter);
  //   counter = 0;

  // }
}

void setup()
{
  // setupEncoder();

  pinMode(ENC_CLK, INPUT);
  pinMode(TRIGGER_PIN, INPUT);
  delay(100); // Wait for power to stabilize

  Serial.begin(9600);
  Serial.println("Electronic Load 2 started");
  Serial.println();
  delay(2000);

  display.initR(INITR_BLACKTAB); // Initialize a ST7735S chip, black tab
  display.fillScreen(ST77XX_BLACK);
  display.setRotation(1); // Set rotation to 1 (landscape mode)
  display.cp437(true);    // Use full 256 char 'Code Page 437' font

  // ads.begin(0x48, &Wire); // Initialize the ADS1115 with the default I2C address 0x48
  currentDriver.begin();
  measure.begin();
  display.begin();
  funDriver.begin();
  funDriver.testFun();

  // Setup encoder pins and interrupts
  attachInterrupt(0, rotate, CHANGE);
  attachInterrupt(1, rotate, CHANGE);

  Timer1.initialize(1000);
  Timer1.attachInterrupt(oneMilliSecondTick);
}

void loop()
{

  electronicLoad.setVoltageAndCurrent(measure.getVoltageInMills(), measure.getCurrentInMills());
  int temp = measure.getTemperature();
  electronicLoad.setTemperature(temp);
  funDriver.setTemperature(temp);

  currentDriver.process();

  if (keyboard.keyPressed())
  {
    uint8_t key = keyboard.getKey();

    if (key & LEFT_BTN)
    {
      electronicLoad.onButtonLeft();
    }
    else if (key & RIGHT_BTN)
    {
      electronicLoad.onButtonRight();
    }
    else if (key & ON_OFF_BTN)
    {
      electronicLoad.onButtonOnOff();
    }
    else if (key & ENC_BTN)
    {
      electronicLoad.onEncoderPress();
    }
  }
  electronicLoadView.update();
}
