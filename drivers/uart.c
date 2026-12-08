#include <stdint.h>
#include "uart.h"

/* QEMU RISC-V virt UART0 */
#define UART_BASE 0x10000000UL

/* 16550 UART register offsets */
#define UART_RBR  0
#define UART_THR  0
#define UART_IER  1
#define UART_LSR  5

#define UART_LSR_DATA_READY (1U << 0)
#define UART_LSR_THRE       (1U << 5)

#define UART_IER_RX_ENABLE  (1U << 0)

static volatile uint8_t *const uart_base =
    (volatile uint8_t *)UART_BASE;

void uart_init(void)
{
    /* QEMU virt initializes UART0 for us */
}

void uart_putc(char c)
{
    while ((uart_base[UART_LSR] & UART_LSR_THRE) == 0)
    {
    }

    uart_base[UART_THR] = (uint8_t)c;
}

void uart_puts(const char *str)
{
    while (*str != '\0')
    {
        if (*str == '\n')
        {
            uart_putc('\r');
        }

        uart_putc(*str);
        str++;
    }
}

/* Enable UART receive-data interrupt */
void uart_enable_rx_interrupt(void)
{
    uart_base[UART_IER] |= UART_IER_RX_ENABLE;
}

/* Read a character if one is available; otherwise return -1 */
int uart_getc_nonblocking(void)
{
    if ((uart_base[UART_LSR] & UART_LSR_DATA_READY) == 0)
    {
        return -1;
    }

    return uart_base[UART_RBR];
}
