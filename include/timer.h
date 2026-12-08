#ifndef TIMER_H
#define TIMER_H

#include <stdint.h>

void timer_init(uint64_t interval);
void timer_stop(void);
void timer_interrupt_handler(void);
uint64_t timer_get_ticks(void);
void trap_handler(void);

#endif
