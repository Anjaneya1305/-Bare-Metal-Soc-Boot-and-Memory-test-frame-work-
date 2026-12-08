#include "uart.h"
#include "memory_test.h"
#include "timer.h"
#include "plic.h"


static void uart_put_uint32(uint32_t value)
{
    char digits[10];
    uint32_t count = 0;

    if (value == 0)
    {
        uart_putc('0');
        return;
    }

    while (value > 0)
    {
        digits[count++] = (char)('0' + (value % 10));
        value /= 10;
    }

    while (count > 0)
    {
        uart_putc(digits[--count]);
    }
}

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
    uart_puts("[UART] Paste a line of text and press Enter:\n");

    while (!plic_uart_line_ready())
    {
        __asm__ volatile("wfi");
    }

    uint32_t stored = plic_uart_available();
    uint32_t overflow = plic_uart_overflow_count();

    uart_puts("\n[UART] Characters stored: ");
    uart_put_uint32(stored);

    uart_puts("\n[UART] Characters dropped: ");
    uart_put_uint32(overflow);

    uart_puts("\n[UART] Buffered data: ");

    char received_character;

    while (plic_uart_read(&received_character))
    {
        if (received_character != '\r' &&
            received_character != '\n')
        {
            uart_putc(received_character);
        }
    }

    uart_puts("\n[PASS] UART circular buffer validation completed.\n");

    uart_puts("\n====================================\n");
    uart_puts("[RESULT] ALL FIRMWARE TESTS PASSED.\n");
    uart_puts("====================================\n");

    while (1)
    {
        __asm__ volatile("wfi");
    }

    return 0;
}
