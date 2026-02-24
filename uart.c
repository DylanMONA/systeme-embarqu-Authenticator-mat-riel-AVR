#define BAUD 115200
#define F_CPU 16000000UL
#include <util/setbaud.h>

#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/atomic.h>
#include <util/delay.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include "uart.h"


FILE uart_output = FDEV_SETUP_STREAM(uart_putchar_printf, NULL, _FDEV_SETUP_WRITE);



//ring



void ring_buffer__init(struct ring_buffer *rb, uint8_t *buffer, uint8_t len) {
    rb->buffer = buffer;
    rb->maxlen = len;
    rb->head = 0;
    rb->tail = 0;
}
void clear_buffers(void) {
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
        r_buffer.head = 0;
        r_buffer.tail = 0;
        memset(g_rb, 0, r_buffer.maxlen);
    }
   
}


uint8_t ring_buffer__pop(struct ring_buffer *rb, uint8_t *data) {
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
        if (rb->head == rb->tail)
            return 1;

        *data = rb->buffer[rb->head];
        rb->head = rb->head + 1;
        if(rb->head==rb->maxlen){
            rb->head=0;
        }
    }
    return 0;
}

void ring_buffer__push(struct ring_buffer *rb, uint8_t data) {
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
        uint8_t next = (rb->tail + 1) ;
        if(next==rb->maxlen){
            next=0;
        }
        if (next == rb->head) {
            rb->head = (rb->head + 1) ;
            if(rb->head==rb->maxlen){
                rb->head=0;
            }  
        }

        rb->buffer[rb->tail] = data;
        rb->tail = next;
    }
}




// INTERRUPTS

ISR(USART_RX_vect) {
    ring_buffer__push(&r_buffer, UDR0);
}

//uart


void UART__init() {
    UBRR0H = UBRRH_VALUE;
    UBRR0L = UBRRL_VALUE;
    #if USE_2X
    UCSR0A |= (1 << U2X0);
    #else
    UCSR0A &= ~(1 << U2X0);
    #endif

    UCSR0B = _BV(TXEN0) | _BV(RXEN0) | _BV(RXCIE0);     // Enable RX, TX, RX interrupt
    UCSR0C = _BV(UCSZ01) | _BV(UCSZ00);                 // 8 bits, 1 stop bit, no parity

    ring_buffer__init(&r_buffer, g_rb, R_BUFFER_SIZE);
   

  
    stdout = &uart_output;
    
}





void UART__send(uint8_t *buf, uint8_t len) {
    for (uint8_t i = 0; i < len; i++){
        UART__putchar(buf[i]);

    }

        
        
}

void UART__putchar(uint8_t c) {
    while (!(UCSR0A & (1 << UDRE0)))
    ;

    // écrire la donnée
    UDR0 = c;
}

uint8_t UART__getchar() {
    uint8_t c;
    while (ring_buffer__pop(&r_buffer, &c) == 1);
    return c;
}




// Fonction pour debug
int uart_putchar_printf(char c, FILE *stream) {
    UART__putchar((uint8_t)c);
    return 0;
}
