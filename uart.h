#ifndef UART_H
#define UART_H

#include <stdio.h>
#include <stdint.h>

#define R_BUFFER_SIZE 128


struct ring_buffer {
    uint8_t *buffer;
    uint8_t maxlen;
    uint8_t head;
    uint8_t tail;
};

uint8_t g_rb[R_BUFFER_SIZE];


struct ring_buffer r_buffer;



void UART__init(void);
void UART__putchar(uint8_t );
uint8_t UART__getchar(void);
void clear_buffers(void);
void UART__send(uint8_t* buf, uint8_t len);
int uart_putchar_printf(char c, FILE *stream);
void ring_buffer__init(struct ring_buffer *rb, uint8_t *buffer, uint8_t len);
uint8_t ring_buffer__pop(struct ring_buffer *rb, uint8_t *data);
void ring_buffer__push(struct ring_buffer *rb, uint8_t data);

#endif
