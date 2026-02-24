#ifndef _TIMER_H_
#define _TIMER_H_

#include <stdint.h>
#include <stddef.h>

#define TIMER0 (void *)0x101e2000
#define TIMER1 (void *)0x101e2020
#define TIMER2 (void *)0x101e3000
#define TIMER3 (void *)0x101e3020

void timer_irq_enable(void *timer);

void timer_irq_disable(void *timer);

void timer_clear(void *timer);

void timer_handler(uint32_t irq, void *cookie);

#endif /* _TIMER_H_ */