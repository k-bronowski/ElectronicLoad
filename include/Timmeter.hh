#ifndef TIMMETER_HH
#define TIMMETER_HH
#include <Arduino.h>

class Timmeter {
public:
    Timmeter();
    void start();
    void stop();
    uint32_t getElapsedMillis() const;

private:
    uint32_t startTime;
    uint32_t elapsedTime;
    bool running;
};

#endif // TIMMETER_HH