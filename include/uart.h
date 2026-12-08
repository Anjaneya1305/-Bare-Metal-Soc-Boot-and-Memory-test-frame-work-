#ifndef UART_H
#define UART_H

#include <stdint.h>

void uart_init(void);
void uart_putc(char c);
void uart_puts(const char *str);

void uart_enable_rx_interrupt(void);
int uart_getc_nonblocking(void);

#endif
