#ifndef LED_H
#define LED_H


#include <avr/io.h>
#include <avr/interrupt.h>
#include <avr/sleep.h>

#define FREQ 2                  
#define PRESCALER 256

uint8_t led(void);

#endif //LED_H
