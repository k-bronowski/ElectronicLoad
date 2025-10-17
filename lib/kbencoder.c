#include <avr/io.h>
#include <avr/interrupt.h>
#include <avr/pgmspace.h>

#include "kbencoder.h"

volatile int enco_cnt = 0;     // Encoder count
volatile uint8_t enco_dir = 0; // Encoder direction
volatile uint8_t enc_flag = 0; // Encoder event flag

// Wskaźnik do funkcji callback dla zdarzenia ENCODER_EVENT do obsługi klawisza
static void (*enc_event_sw_callback)(void);

// funkcja do registracji callbacka dla zdarzenia ENCODER_EVENT
void register_enc_event_sw_callback(void (*callback)(void))
{
    enc_event_sw_callback = callback;
}

// Wskaźnik do funkcji callback dla zdarzenia ENCODER_EVENT do obsługi obrotu enkodera
static void (*enc_event_callback)(void);

// funkcja do registracji callbacka dla zdarzenia ENCODER_EVENT
void register_enc_event_callback(void (*callback)(void))
{
    enc_event_callback = callback;
}

#if HALF_STEP == 1
const uint8_t enc_tab[6][4] PROGMEM = {
    {0x3, 0x2, 0x1, 0x0}, {0x23, 0x0, 0x1, 0x0}, 
    {0x13, 0x2, 0x0, 0x0}, {0x3, 0x5, 0x4, 0x0}, 
    {0x3, 0x3, 0x4, 0x10}, {0x3, 0x5, 0x3, 0x20}
};
#else
const uint8_t enc_tab[7][4] PROGMEM = {
    {0x0, 0x2, 0x4, 0x0},
    {0x3, 0x0, 0x1, 0x10},
    {0x3, 0x2, 0x0, 0x0},
    {0x3, 0x2, 0x1, 0x0},
    {0x6, 0x0, 0x4, 0x0},
    {0x6, 0x5, 0x0, 0x20},
    {0x6, 0x5, 0x4, 0x0},
};
#endif

int get_encencoder(void)
{
    uint8_t sreg = SREG;
    cli(); // Disable interrupts to ensure atomic read
    int value = enco_cnt; // Read the encoder count
    SREG = sreg; // Restore interrupts
    return value;
}

void set_encencoder(int value)
{
    uint8_t sreg = SREG;
    cli(); // Disable interrupts to ensure atomic write
    enco_cnt = value;
    SREG = sreg; // Restore interrupts
}