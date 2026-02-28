#include "timer.h"
#include "main.h"
#include "isr.h"

#define TIMER_LOAD 0x00
#define TIMER_CONTROL 0x08
#define TIMER_INTCLR 0x0C
#define TIMER_RIS 0x10
#define TIMER_MIS 0x14

#define TIMER_EN (1 << 7)
#define TIMER_INT_EN (1 << 5)
#define TIMER_PERIODIC (1 << 6)

uint32_t timer_ms[NIRQS];

void timer_irq_enable(void *timer1, void *timer2)
{
    mmio_write32(timer1, TIMER_LOAD, 1000);                                        // Load the timer with a value for 1 millisecond (assuming a 1 MHz clock as in wait function)
    mmio_write32(timer1, TIMER_CONTROL, TIMER_EN | TIMER_INT_EN | TIMER_PERIODIC); // Enable the timer and its interrupt in periodic mode
}

void timer_irq_disable(void *timer1, void *timer2)
{
    mmio_write32(timer1, TIMER_CONTROL, 0); // Disable the timer
}

void timer_clear(void *timer1, void *timer2)
{
    mmio_write32(timer1, TIMER_INTCLR, 1); // Clear the interrupt
    mmio_write32(timer2, TIMER_INTCLR, 1);
}

void timer_handler(uint32_t irq, void *cookie)
{
    switch (irq)
    {
    case TIMER0_IRQ:
        timer_add(TIMER0_IRQ, 1);
        timer_clear(TIMER0, TIMER1);
        break;
    case TIMER2_IRQ:
        timer_add(TIMER2_IRQ, 1);
        timer_clear(TIMER2, TIMER3);
        break;

    default:
        break;
    }
}

void timer_add(uint32_t irq, uint32_t ms)
{
    timer_ms[irq] += ms;
}

uint32_t get_timer_ms(uint32_t irq)
{
    return timer_ms[irq];
}