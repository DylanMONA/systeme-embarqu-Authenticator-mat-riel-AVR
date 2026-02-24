#ifndef COURBE_H
#define COURBE_H


#include <avr/io.h>
#include <util/delay.h>
#include <stdio.h>
#include <stdint.h>
#include "random.h"
#include "micro-ecc-master/uECC.h"




void init_courbe(void);
uint8_t creation(uint8_t* cle_public, uint8_t* cle_prive);
uint8_t signer(uint8_t *cle_pv,const uint8_t *hash,uint8_t *signature);

#endif