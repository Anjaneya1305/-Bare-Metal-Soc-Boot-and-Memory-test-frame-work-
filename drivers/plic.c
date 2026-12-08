#include <stdint.h>
#include "plic.h"
#include "uart.h"

/* QEMU virt PLIC base address */
#define PLIC_BASE 0x0C000000UL

/* Hart 0 machine-mode context */
#define PLIC_PRIORITY_BASE  (PLIC_BASE + 0x000000)
#define PLIC_ENABLE_BASE    (PLIC_BASE + 0x002000)
#define PLIC_CONTEXT_BASE   (PLIC_BASE + 0x200000)

#define PLIC_THRESHOLD      (PLIC_CONTEXT_BASE + 0x0)
#define PLIC_CLAIM          (PLIC_CONTEXT_BASE + 0x4)

#define PLIC_REG32(addr) \
    (*(volatile uint32_t *)(uintptr_t)(addr))

static volatile uint32_t received_count = 0;
static volatile char received_character = '\0';

void plic_init(void)
{
    /* Configure UART interrupt priority */
    PLIC_REG32(PLIC_PRIORITY_BASE +
               (PLIC_UART0_IRQ * 4)) = 1;

    /* Enable UART interrupt source for hart 0 M-mode */
    PLIC_REG32(PLIC_ENABLE_BASE) |=
        (1U << PLIC_UART0_IRQ);

    /* Set interrupt threshold to zero */
    PLIC_REG32(PLIC_THRESHOLD) = 0;

    /* Enable machine external interrupts in mie */
    __asm__ volatile(
        "csrs mie, %0"
        :
        : "r"(1UL << 11)
    );
}

uint32_t plic_claim(void)
{
    return PLIC_REG32(PLIC_CLAIM);
}

void plic_complete(uint32_t interrupt_id)
{
    PLIC_REG32(PLIC_CLAIM) = interrupt_id;
}

/* Called from the machine external interrupt trap */
void plic_external_interrupt_handler(void)
{
    uint32_t interrupt_id = plic_claim();

    if (interrupt_id == PLIC_UART0_IRQ)
    {
        int character = uart_getc_nonblocking();

        if (character >= 0)
        {
            received_character = (char)character;
            received_count++;
        }
    }

    /* Complete the interrupt */
    if (interrupt_id != 0)
    {
        plic_complete(interrupt_id);
    }
}

uint32_t plic_uart_rx_count(void)
{
    return received_count;
}

char plic_uart_rx_last(void)
{
    return received_character;
}
