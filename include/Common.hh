#ifndef COMMON_HH
#define COMMON_HH

#include <Arduino.h>

abstract class UserInputHandler {} {
public:
    virtual void onRotateLeft() = 0;
    virtual void onRotateRight() = 0;
    virtual void onButtonLeft() = 0;
    virtual void onButtonRight() = 0;
    virtual void onButtonOnOff() = 0;
    virtual void onEncoderPress() = 0;
};


#endif