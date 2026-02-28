#ifndef _TIMER_H_
#define _TIMER_H_

#include <stdint.h>
#include <stddef.h>

#define TIMER0 (void *)0x101e2000
#define TIMER1 (void *)0x101e2020
#define TIMER2 (void *)0x101e3000
#define TIMER3 (void *)0x101e3020

void timer_irq_enable(void *timer1, void *timer2);

void timer_irq_disable(void *timer1, void *timer2);

void timer_clear(void *timer1, void *timer2);

void timer_handler(uint32_t irq, void *cookie);

void timer_add(uint32_t irq, uint32_t ms);

uint32_t get_timer_ms(uint32_t irq);

#endif /* _TIMER_H_ */