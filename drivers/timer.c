#include <stdint.h>
#include "timer.h"
#include "uart.h"
#include "plic.h"

extern void trap_entry(void);

/* QEMU virt timer registers */
#define MTIME       (*(volatile uint64_t *)0x0200BFF8UL)
#define MTIMECMP    (*(volatile uint64_t *)0x02004000UL)

static volatile uint64_t timer_ticks = 0;
static uint64_t timer_interval = 0;

static inline void enable_machine_timer_interrupt(void)
{
    uint64_t value = 1ULL << 7;

    __asm__ volatile(
        "csrs mie, %0"
        :
        : "r"(value)
    );
}

static inline void enable_global_interrupts(void)
{
    __asm__ volatile("csrsi mstatus, 8");
}

void timer_init(uint64_t interval)
{
    timer_interval = interval;
    timer_ticks = 0;

    uintptr_t trap_address = (uintptr_t)trap_entry;

    __asm__ volatile(
        "csrw mtvec, %0"
        :
        : "r"(trap_address)
    );

    MTIMECMP = MTIME + timer_interval;

    enable_machine_timer_interrupt();
    enable_global_interrupts();
}

void timer_interrupt_handler(void)
{
    MTIMECMP = MTIME + timer_interval;

    timer_ticks++;

    uart_puts("[TIMER] Machine timer interrupt received.\n");
}

uint64_t timer_get_ticks(void)
{
    return timer_ticks;
}

/* Handle timer and external interrupts */
void trap_handler(void)
{
    uint64_t cause;

    __asm__ volatile(
        "csrr %0, mcause"
        : "=r"(cause)
    );

    uint64_t interrupt_bit = cause >> 63;
    uint64_t interrupt_code = cause & 0x7FFFFFFFFFFFFFFFULL;

    if (interrupt_bit == 1)
    {
        if (interrupt_code == 7)
        {
            timer_interrupt_handler();
        }
        else if (interrupt_code == 11)
        {
            plic_external_interrupt_handler();
        }
        else
        {
            uart_puts("[TRAP] Unknown interrupt.\n");
            __asm__ volatile("csrci mstatus, 8");
        }
    }
    else
    {
        uart_puts("[TRAP] Unexpected exception.\n");
        __asm__ volatile("csrci mstatus, 8");
    }
}

void timer_stop(void)
{
    MTIMECMP = UINT64_MAX;

    __asm__ volatile(
        "csrc mie, %0"
        :
        : "r"(1ULL << 7)
    );
}
