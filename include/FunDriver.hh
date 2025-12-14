#ifndef FUN_DRIVER_HH
#define FUN_DRIVER_HH
#include <Arduino.h>
#include "Configuration.hh"


#define FUN_HISTERESIS 5

class FunDriver {
public:
    void begin();
    void setTemperature(uint8_t temperature);
    void setSpeeed(uint8_t speed);
    void testFun();
};

#endif // FUN_DRIVER_HH