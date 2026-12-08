#include <stdint.h>
#include "plic.h"
#include "uart.h"

#define PLIC_BASE 0x0C000000UL

#define PLIC_PRIORITY_BASE  (PLIC_BASE + 0x000000)
#define PLIC_ENABLE_BASE    (PLIC_BASE + 0x002000)
#define PLIC_CONTEXT_BASE   (PLIC_BASE + 0x200000)

#define PLIC_THRESHOLD      (PLIC_CONTEXT_BASE + 0x0)
#define PLIC_CLAIM          (PLIC_CONTEXT_BASE + 0x4)

#define PLIC_REG32(addr) \
    (*(volatile uint32_t *)(uintptr_t)(addr))

#define UART_RX_BUFFER_SIZE 64U
#define UART_RX_BUFFER_MASK (UART_RX_BUFFER_SIZE - 1U)

static volatile char rx_buffer[UART_RX_BUFFER_SIZE];

static volatile uint32_t rx_head = 0;
static volatile uint32_t rx_tail = 0;
static volatile uint32_t rx_overflows = 0;
static volatile int rx_line_ready = 0;

void plic_init(void)
{
    PLIC_REG32(PLIC_PRIORITY_BASE +
               (PLIC_UART0_IRQ * 4)) = 1;

    PLIC_REG32(PLIC_ENABLE_BASE) |=
        (1U << PLIC_UART0_IRQ);

    PLIC_REG32(PLIC_THRESHOLD) = 0;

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

/* Called from the machine external interrupt handler */
void plic_external_interrupt_handler(void)
{
    uint32_t interrupt_id = plic_claim();



    if (interrupt_id == PLIC_UART0_IRQ)
    {
        int character;

        while ((character = uart_getc_nonblocking()) >= 0)
        {
            if (character == '\r' || character == '\n')
            {
                rx_line_ready = 1;
            }

            uint32_t next_head =
                (rx_head + 1U) & UART_RX_BUFFER_MASK;

            if (next_head != rx_tail)
            {
                rx_buffer[rx_head] = (char)character;
                rx_head = next_head;
            }
            else
            {
                rx_overflows++;
            }
        }
    }

    if (interrupt_id != 0)
    {
        plic_complete(interrupt_id);
    }
}

/* Read one character from the ring buffer */
int plic_uart_read(char *character)
{
    if (rx_head == rx_tail)
    {
        return 0;
    }

    *character = rx_buffer[rx_tail];

    rx_tail = (rx_tail + 1U) & UART_RX_BUFFER_MASK;

    return 1;
}

/* Number of characters waiting */
uint32_t plic_uart_available(void)
{
    return (rx_head - rx_tail) & UART_RX_BUFFER_MASK;
}

/* Number of characters dropped because the buffer was full */
uint32_t plic_uart_overflow_count(void)
{
    return rx_overflows;
}

/* Check whether Enter has been received without consuming data */
int plic_uart_line_ready(void)
{
    return rx_line_ready;
}
