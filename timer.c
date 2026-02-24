#include "timer.h"
#include "main.h"

#define TIMER_CONTROL 0x08
#define TIMER_INTCLR 0x0C
#define TIMER_RIS 0x10
#define TIMER_MIS 0x14

#define TIMER_EN (1 << 7)
#define TIMER_INT_EN (1 << 5)

void timer_irq_enable(void *timer)
{
    mmio_write32(timer, TIMER_CONTROL, TIMER_EN | TIMER_INT_EN); // Enable the timer and its interrupt
}

void timer_irq_disable(void *timer)
{
    mmio_write32(timer, TIMER_CONTROL, 0); // Disable the timer
}

void timer_clear(void *timer)
{
    mmio_write32(timer, TIMER_INTCLR, 1); // Clear the interrupt
}

void timer_handler(uint32_t irq, void *cookie)
{
    kprintf("Timer interrupt received: IRQ %d\n", irq);
}