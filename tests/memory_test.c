#include <stdint.h>
#include "memory_test.h"
#include "uart.h"

/* Initialized variable: belongs to .data */
volatile uint32_t initialized_test_value = 0x12345678;

/* Uninitialized variable: belongs to .bss */
volatile uint32_t zero_initialized_test_value;

/* Dedicated RAM test buffer */
#define MEMORY_TEST_WORDS 16

static volatile uint32_t memory_buffer[MEMORY_TEST_WORDS];

int memory_init_test(void)
{
    uart_puts("\n[MEMORY] Starting initialization tests...\n");

    if (initialized_test_value == 0x12345678)
    {
        uart_puts("[PASS] .data initialization\n");
    }
    else
    {
        uart_puts("[FAIL] .data initialization\n");
        return 0;
    }

    if (zero_initialized_test_value == 0)
    {
        uart_puts("[PASS] .bss initialization\n");
    }
    else
    {
        uart_puts("[FAIL] .bss initialization\n");
        return 0;
    }

    uart_puts("[PASS] Memory initialization completed.\n");
    return 1;
}

/* Test one RAM location */
int memory_write_read_test(
    volatile uint32_t *address,
    uint32_t pattern)
{
    *address = pattern;

    if (*address != pattern)
    {
        return 0;
    }

    return 1;
}

/* Test multiple RAM locations */
int memory_pattern_test(
    volatile uint32_t *start,
    uint32_t word_count,
    uint32_t pattern)
{
    uint32_t i;

    /* Write pattern */
    for (i = 0; i < word_count; i++)
    {
        start[i] = pattern;
    }

    /* Read and verify pattern */
    for (i = 0; i < word_count; i++)
    {
        if (start[i] != pattern)
        {
            return 0;
        }
    }

    return 1;
}

/* Execute RAM read/write tests */
int memory_ram_test(void)
{
    uart_puts("\n[RAM] Starting RAM read/write tests...\n");

    if (memory_write_read_test(&memory_buffer[0], 0xA5A5A5A5))
    {
        uart_puts("[PASS] Single-address read/write test\n");
    }
    else
    {
        uart_puts("[FAIL] Single-address read/write test\n");
        return 0;
    }

    if (memory_pattern_test(
            memory_buffer,
            MEMORY_TEST_WORDS,
            0xAAAAAAAA))
    {
        uart_puts("[PASS] RAM pattern test\n");
    }
    else
    {
        uart_puts("[FAIL] RAM pattern test\n");
        return 0;
    }

    uart_puts("[RAM] RAM tests completed.\n");
    return 1;
}

/* Walking-1 bit test */
int memory_walking_bit_test(void)
{
    uint32_t bit;
    volatile uint32_t *address = &memory_buffer[0];

    uart_puts("\n[RAM] Starting walking-1 bit test...\n");

    for (bit = 0; bit < 32; bit++)
    {
        uint32_t pattern = (uint32_t)1U << bit;

        *address = pattern;

        if (*address != pattern)
        {
            uart_puts("[FAIL] Walking-1 bit test\n");
            return 0;
        }
    }

    uart_puts("[PASS] Walking-1 bit test\n");
    return 1;
}

/* Walking-0 bit test */
int memory_walking_zero_test(void)
{
    uint32_t bit;
    volatile uint32_t *address = &memory_buffer[0];

    uart_puts("\n[RAM] Starting walking-0 bit test...\n");

    for (bit = 0; bit < 32; bit++)
    {
        uint32_t pattern = ~(1U << bit);

        *address = pattern;

        if (*address != pattern)
        {
            uart_puts("[FAIL] Walking-0 bit test\n");
            return 0;
        }
    }

    uart_puts("[PASS] Walking-0 bit test\n");
    return 1;
}


/* Address-derived pattern test */
int memory_address_pattern_test(void)
{
    uint32_t i;
    uint32_t expected[MEMORY_TEST_WORDS];

    uart_puts("\n[RAM] Starting address-pattern test...\n");

    /* Write a unique address-derived pattern to each word */
    for (i = 0; i < MEMORY_TEST_WORDS; i++)
    {
        expected[i] =
            (uint32_t)(uintptr_t)&memory_buffer[i] ^ 0xA5A5A5A5U;

        memory_buffer[i] = expected[i];
    }

    /* Verify every stored pattern */
    for (i = 0; i < MEMORY_TEST_WORDS; i++)
    {
        if (memory_buffer[i] != expected[i])
        {
            uart_puts("[FAIL] Address-pattern test\n");
            return 0;
        }
    }

    uart_puts("[PASS] Address-pattern test\n");
    return 1;
}


/*
 * Simplified March C- RAM test.
 * Operates only on the dedicated 16-word test buffer.
 */
int memory_march_test(void)
{
    uint32_t i;

    uart_puts("\n[RAM] Starting March-style RAM test...\n");

    /* Step 1: Ascending - write zero */
    for (i = 0; i < MEMORY_TEST_WORDS; i++)
    {
        memory_buffer[i] = 0x00000000U;
    }

    /* Step 2: Ascending - read zero, write one */
    for (i = 0; i < MEMORY_TEST_WORDS; i++)
    {
        if (memory_buffer[i] != 0x00000000U)
        {
            uart_puts("[FAIL] March test: ascending read-zero\n");
            return 0;
        }

        memory_buffer[i] = 0xFFFFFFFFU;
    }

    /* Step 3: Ascending - read one, write zero */
    for (i = 0; i < MEMORY_TEST_WORDS; i++)
    {
        if (memory_buffer[i] != 0xFFFFFFFFU)
        {
            uart_puts("[FAIL] March test: ascending read-one\n");
            return 0;
        }

        memory_buffer[i] = 0x00000000U;
    }

    /* Step 4: Descending - read zero, write one */
    for (i = MEMORY_TEST_WORDS; i > 0; i--)
    {
        if (memory_buffer[i - 1] != 0x00000000U)
        {
            uart_puts("[FAIL] March test: descending read-zero\n");
            return 0;
        }

        memory_buffer[i - 1] = 0xFFFFFFFFU;
    }

    /* Step 5: Descending - read one, write zero */
    for (i = MEMORY_TEST_WORDS; i > 0; i--)
    {
        if (memory_buffer[i - 1] != 0xFFFFFFFFU)
        {
            uart_puts("[FAIL] March test: descending read-one\n");
            return 0;
        }

        memory_buffer[i - 1] = 0x00000000U;
    }

    /* Step 6: Ascending - verify zero */
    for (i = 0; i < MEMORY_TEST_WORDS; i++)
    {
        if (memory_buffer[i] != 0x00000000U)
        {
            uart_puts("[FAIL] March test: final verification\n");
            return 0;
        }
    }

    uart_puts("[PASS] March-style RAM test\n");
    return 1;
}
