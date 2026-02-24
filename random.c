#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>
#include <stdint.h>
#include"random.h"

volatile uint16_t g_counter = 0;

//Interruption Timer1 pour incrémenter le compteur 
ISR(TIMER1_COMPA_vect) {
    g_counter++;
}

//Initialisation Timer1 
void setupTimer() {
    // Mode CTC
    TCCR1A = 0;
    TCCR1B = (1 << WGM12) | (1 << CS10); 

    OCR1A = 255;      

    TIMSK1 = (1 << OCIE1A);              
    sei();                                
}




void initADC() {
   
    ADMUX = (1 << REFS0); 
    ADCSRA = (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0); 
}

// --- Lecture du bruit analogique sur A0 ---
uint8_t readAnalogNoise() {
    uint8_t noise = 0;
    
    for (uint8_t i = 0; i < 8; ++i) {
        // Lancer la conversion ADC sur A0
        _delay_us(50);

        ADCSRA |= (1 << ADSC);
        while (ADCSRA & (1 << ADSC));

        uint8_t sample = ADCL; // Lire registre faible seulement

        noise ^= sample;
        noise = (noise << 1) | (noise >> 7);
    }

    return noise;
}
// Mélangeur simple pour améliorer l'entropie
uint8_t mix(uint8_t x) {
    x ^= x << 3;
    x ^= x >> 5;
    x ^= x << 1;
    return x;
}
// Générateur de nombre aléatoire fusionnant le bruit analogique et le compteur
uint8_t RandomByte() {
    uint8_t x = 0;

    for(uint8_t i=0;i<32;i++) {
        x ^= readAnalogNoise();
        x ^= (uint8_t)g_counter;
        x = mix(x);
    }

    return x;
}

// Générateur fusion bruit + compteur 
int randomFused(uint8_t *dest, unsigned size) {
    for(uint8_t i=0;i<size;i++){
        uint8_t noise = RandomByte();


        uint8_t count = (uint8_t)(g_counter ); 
        count =((count & 0x0F) << 4) | ((count & 0xF0) >> 4);

        dest[i]=noise ^ (count);
        dest[i]=mix(dest[i]);
    }
    
    return 1 ; 
}

