#ifndef MEMORY_TEST_H
#define MEMORY_TEST_H

#include <stdint.h>

int memory_init_test(void);

int memory_write_read_test(
    volatile uint32_t *address,
    uint32_t pattern
);

int memory_pattern_test(
    volatile uint32_t *start,
    uint32_t word_count,
    uint32_t pattern
);

int memory_ram_test(void);

int memory_walking_bit_test(void);
int memory_walking_zero_test(void);
int memory_address_pattern_test(void);
int memory_march_test(void);

#endif
