#include <avr/io.h>
#include <avr/interrupt.h>
#include <avr/sleep.h>
#include <avr/wdt.h>
#include "led.h"

volatile uint8_t g_temps = 0;
volatile uint8_t g_flag = 0;
volatile uint8_t g_button_pushed = 1;

// ISR du Watchdog Timer
ISR(WDT_vect) {
    g_flag = 1;
    g_temps++;

    // lecture bouton
    g_button_pushed = (PIND & (1 << PIND2)) ? 1 : 0;
}

// Fonction LED (retourne 0 = timeout ; 1 = bouton pressé)
uint8_t led(void) {
    // Réinitialiser l'état interne
    g_temps=0;
    g_flag=0;
    g_button_pushed = 1;

    cli();
    WDTCSR = (1 << WDCE) | (1 << WDE);
    WDTCSR = (1 << WDP2) | (1 << WDP0) | (1 << WDIE);
    sei();
   
    while (1) {
        sleep_mode(); // dort ici

        // Si le WDT a déclenché
        if (g_flag) {
            // Toggle LED
            PORTD ^= (1 << PORTD6);
            g_flag = 0;
        }

         // Timeout
        if (g_temps >= 20) {
            g_temps=0;
            g_flag=0;
            PORTD &= ~(1 << PORTD6); // LED OFF
            
            return 0;
        }

        // Bouton pressé
        if (!g_button_pushed) {
            PORTD &= ~(1 << PORTD6); // LED OFF
            g_temps=0;
            g_flag=0;
            g_button_pushed = 1;
           
            return 1;
        }
    }
}
