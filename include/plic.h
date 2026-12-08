#ifndef PLIC_H
#define PLIC_H

#include <stdint.h>

#define PLIC_UART0_IRQ 10

void plic_init(void);
uint32_t plic_claim(void);
void plic_complete(uint32_t interrupt_id);

void plic_external_interrupt_handler(void);

/* UART receive ring-buffer interface */
int plic_uart_read(char *character);
int plic_uart_line_ready(void);
uint32_t plic_uart_available(void);
uint32_t plic_uart_overflow_count(void);

#endif
