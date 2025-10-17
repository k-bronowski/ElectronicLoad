#include <Arduino.h>

#ifndef KEYBOARD_H
#define KEYBOARD_H

#define KEYB_DELAY_LIMIT 10
#define KEYB_BUFFER_SIZE 4

// Keep macro for convenience, but class will also use a stored pin register and mask
#define readButtons(pin, mask) (~(((pin) & (mask)) | ~(mask)))

typedef struct {
    uint8_t FifoWriteIndex;
    uint8_t FifoReadIndex;
    uint8_t FifoBuffer[KEYB_BUFFER_SIZE];
} KeybFifo;

typedef enum {
    KEYB_IDLE,
    KEYB_WAIT_ON_PRESS,
    KEYB_READY,
    KEYB_ACTIVE,
    KEYB_WAIT_ON_RELEASE,
    KEYB_WAIT
} KeybStatusType;

// ZE2506

class Keyboard 
{
public:
    // Constructor accepts pointers to PINx, DDRx and PORTx registers and mask for buttons on that port
    Keyboard(volatile uint8_t* pinRegister, volatile uint8_t* ddrRegister, volatile uint8_t* portRegister, uint8_t mask);
    // Legacy default constructor kept for compatibility (sets no pins)
    Keyboard();
    // Initialize pin directions/pullups — call from setup()
    //void begin();
    // Process reads pin state internally using stored pin register and mask
    void process();
    uint8_t getKey();
    bool keyPressed();
    // Static ISR wrapper that calls the instance process()
    static void isr();

private:
    KeybFifo fifo;
    KeybStatusType status;
    uint16_t delayCounter;
    uint8_t lastKeyState;

    volatile uint8_t* pinReg; // pointer to PINx register used to read inputs
    uint8_t pinMask;
    void queueKey(uint8_t key);
    // Static instance for ISR forwarding
    static Keyboard* instance;    
};

#endif // KEYBOARD_H
