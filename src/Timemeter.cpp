#include "Timmeter.hh"
Timmeter::Timmeter() : startTime(0), elapsedTime(0), running(false) {}

void Timmeter::start() {
    startTime = millis();
    running = true;
}

void Timmeter::stop() {
    if (running) {
        elapsedTime += millis() - startTime;
        running = false;
    }
}

uint32_t Timmeter::getElapsedMillis() const {
    if (running) {
        return elapsedTime + (millis() - startTime);
    }
    return elapsedTime;
}
