
#include <avr/io.h>
#include <util/delay.h>
#include <stdio.h>
#include <stdint.h>
#include "random.h"
#include "micro-ecc-master/uECC.h"


#include "courbe.h"

// Initialisation
void init_courbe(void) {
    initADC();
    setupTimer(); 
    
    uECC_set_rng(&randomFused);  
}

// Fonction de création de la paire de clés ECDSA
uint8_t creation(uint8_t* cle_public, uint8_t* cle_prive) {
    const struct uECC_Curve_t *curve = uECC_secp160r1();  
    return uECC_make_key(cle_public, cle_prive, curve); 
    
}
// Fonction pour signer
uint8_t signer(uint8_t *cle_pv,const uint8_t *hash,uint8_t *signature){
    const struct uECC_Curve_t *curve = uECC_secp160r1();

    
    return uECC_sign(cle_pv, hash, 20, signature, curve);

    
}



   

