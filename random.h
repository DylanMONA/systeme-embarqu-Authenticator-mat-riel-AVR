#ifndef RANDOM_H
#define RANDOM_H

#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>
#include <stdint.h>

void setupTimer(void);
void initADC(void);
uint8_t readAnalogNoise(void);
int randomFused(uint8_t *dest, unsigned size);
uint8_t mix(uint8_t x);
uint8_t RandomByte(void);

#endif