#include "Keyboard.h"
#include <Arduino.h>

// Static instance initialization
Keyboard* Keyboard::instance = nullptr;

// Constructor with PINx, DDRx, PORTx pointers and mask
Keyboard::Keyboard(volatile uint8_t *pinRegister, volatile uint8_t *ddrRegister, volatile uint8_t *portRegister, uint8_t mask)
{
    pinReg = pinRegister;
    pinMask = mask;
    status = KEYB_IDLE;
    fifo.FifoReadIndex = fifo.FifoWriteIndex = 0;
    delayCounter = 0;
    lastKeyState = 0;

    if (ddrRegister && portRegister)
    {
        // Set pins as inputs (clear bits in DDR)
        *ddrRegister &= ~pinMask;
        // Enable pull-up resistors via PORT register
        *portRegister |= pinMask;
        // register this instance for ISR forwarding
        Keyboard::instance = this;
    }
}

// Static ISR wrapper
void Keyboard::isr()
{
    if (Keyboard::instance) {
        Keyboard::instance->process();
    }
}

// Read pin state internally using stored pinReg and pinMask
void Keyboard::process()
{
    uint8_t keyState = 0;
    if (pinReg != nullptr)
    {
        keyState = readButtons(*pinReg, pinMask);
    }

    // fall-through to existing state machine using keyState

#
    switch (status)
    {
    case KEYB_IDLE:
        if (keyState)
        {
            status = KEYB_WAIT_ON_PRESS;
            delayCounter = KEYB_DELAY_LIMIT;
        }
        break;
    case KEYB_WAIT_ON_PRESS:
        if (delayCounter)
            delayCounter--;
        if (!delayCounter)
        {
            if (keyState)
            {
                status = KEYB_READY;
            }
            else
            {
                status = KEYB_IDLE;
            }
        }
        break;
    case KEYB_READY:
        lastKeyState = keyState;
        delayCounter = KEYB_DELAY_LIMIT;
        status = KEYB_ACTIVE;
        break;
    case KEYB_ACTIVE:
        if (delayCounter)
            delayCounter--;
        if (!delayCounter)
        {
            status = KEYB_WAIT_ON_RELEASE;
            queueKey(lastKeyState);
        }
        break;
    case KEYB_WAIT_ON_RELEASE:
        if (!keyState)
        {
            status = KEYB_WAIT;
            delayCounter = KEYB_DELAY_LIMIT;
        }
        break;
    case KEYB_WAIT:
        if (delayCounter)
            delayCounter--;
        if (!delayCounter)
        {
            status = KEYB_IDLE;
        }
        break;
    }
}

void Keyboard::queueKey(uint8_t key)
{
    uint8_t nextIndex = (fifo.FifoWriteIndex + 1) % KEYB_BUFFER_SIZE;
    if (nextIndex != fifo.FifoReadIndex) // Check for buffer overflow
    {
        fifo.FifoBuffer[fifo.FifoWriteIndex] = key;
        fifo.FifoWriteIndex = nextIndex;
    }
}

bool Keyboard::keyPressed()
{
    return fifo.FifoReadIndex != fifo.FifoWriteIndex;
}

uint8_t Keyboard::getKey()
{
    if (fifo.FifoReadIndex == fifo.FifoWriteIndex)
    {
        return 0; // No key available
    }
    uint8_t key = fifo.FifoBuffer[fifo.FifoReadIndex];
    fifo.FifoReadIndex = (fifo.FifoReadIndex + 1) % KEYB_BUFFER_SIZE;
    return key;
}