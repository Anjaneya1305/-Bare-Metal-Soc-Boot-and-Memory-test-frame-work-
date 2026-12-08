#ifndef PLIC_H
#define PLIC_H

#include <stdint.h>

#define PLIC_UART0_IRQ 10

void plic_init(void);
uint32_t plic_claim(void);
void plic_complete(uint32_t interrupt_id);

void plic_external_interrupt_handler(void);

uint32_t plic_uart_rx_count(void);
char plic_uart_rx_last(void);

#endif
