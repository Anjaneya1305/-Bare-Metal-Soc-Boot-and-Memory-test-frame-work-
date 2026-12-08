#include "uart.h"
#include "memory_test.h"
#include "timer.h"
#include "plic.h"

int main(void)
{
    uart_init();

    uart_puts("\n");
    uart_puts("====================================\n");
    uart_puts("   BARE-METAL SOC BOOT FRAMEWORK\n");
    uart_puts("====================================\n");

    uart_puts("[BOOT] RISC-V firmware started.\n");
    uart_puts("[BOOT] Running without an operating system.\n");
    uart_puts("[UART] UART initialized.\n");

    if (!memory_init_test())
    {
        uart_puts("[FATAL] Memory initialization failed.\n");
        while (1) { __asm__ volatile("wfi"); }
    }

    if (!memory_ram_test())
    {
        uart_puts("[FATAL] RAM test failed.\n");
        while (1) { __asm__ volatile("wfi"); }
    }

    if (!memory_walking_bit_test())
    {
        uart_puts("[FATAL] Walking-1 bit test failed.\n");
        while (1) { __asm__ volatile("wfi"); }
    }

    if (!memory_walking_zero_test())
    {
        uart_puts("[FATAL] Walking-0 bit test failed.\n");
        while (1) { __asm__ volatile("wfi"); }
    }

    if (!memory_address_pattern_test())
    {
        uart_puts("[FATAL] Address-pattern test failed.\n");
        while (1) { __asm__ volatile("wfi"); }
    }

    if (!memory_march_test())
    {
        uart_puts("[FATAL] March-style RAM test failed.\n");
        while (1) { __asm__ volatile("wfi"); }
    }

    /* Machine timer interrupt test */
    uart_puts("\n[TIMER] Starting timer interrupt test...\n");

    timer_init(1000000ULL);

    while (timer_get_ticks() < 5)
    {
        __asm__ volatile("wfi");
    }

    timer_stop();

    uart_puts("[PASS] Machine timer interrupt test.\n");

    /* PLIC and UART receive interrupt test */
    uart_puts("\n[PLIC] Initializing external interrupt controller...\n");

    plic_init();
    uart_enable_rx_interrupt();

    uart_puts("[PASS] PLIC initialized.\n");
    uart_puts("[UART] Receive interrupt enabled.\n");
    uart_puts("[UART] Type a character in the terminal:\n");

    while (plic_uart_rx_count() == 0)
    {
        __asm__ volatile("wfi");
    }

    uart_puts("[PASS] UART receive interrupt received.\n");
    uart_puts("[UART] Received character: ");
    uart_putc(plic_uart_rx_last());
    uart_puts("\n");

    uart_puts("\n====================================\n");
    uart_puts("[RESULT] ALL FIRMWARE TESTS PASSED.\n");
    uart_puts("====================================\n");

    while (1)
    {
        __asm__ volatile("wfi");
    }

    return 0;
}
