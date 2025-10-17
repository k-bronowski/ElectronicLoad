#ifndef KBENCODER_H
#define KBENCODER_H

#include <stdint.h>
#include <avr/io.h>
#include <avr/interrupt.h>

#define HALF_STEP 0 

#define USE_ENCODRER_SWITCH 1 // Enable encoder switch

#define USE_INT_IRQ 0

#if USE_INT_IRQ == 1

#define ENC_INT -1 // -1 - INT0 & INT1, 2-PCINT

#if ENC_INT = 2
#define PCINT_IRQ_VECT PCINT2_vect
#define MCMSK_REG MCMSK2
#define PCINT_A PCINT8
#define PCINT_B PCINT9
#endif

#endif

//------------- Piny Ai B dekodera
#define ENC_A (1<<PD2) // Pin for encoder A
#define ENC_B (1<<PD3) // Pin for encoder B
#define ENC_AB_PIN PIND
#define ENC_AB_PORT PORTD

//------------- Piny przycisku enkodera
#define ENC_SW (1<<PD4) // Pin for encoder switch
#define ENC_SW_PIN PIND
#define ENC_SW_PORT PORTD
#define ENC_SW_DIR DDRD

//------------- Koniec konfiguracji sprz sprzętowej

#ifdef GIMSK
#define GICR GIMSK// Global Interrupt Mask Register
#endif

#define ENC_SW_ON (ENC_SW_PIN & ENC_SW)

#define enc_A_HI (ENC_AB_PIN & ENC_A)
#define enc_B_HI (ENC_AB_PIN & ENC_B)

#define ENC_LEFT 0x10
#define ENC_RIGHT 0x20

//extern volatile int enco_cnt; // Encoder count
extern volatile uint8_t enco_dir; // Encoder direction


// funkcje biblioteki encodera
void kb_encoder_init(void);
void ECODER_EVENT(void);

void register_enc_event_sw_callback(void (*callback)(void));
void register_enc_event_callback(void (*callback)(void));



#endif // KBENCODER_H