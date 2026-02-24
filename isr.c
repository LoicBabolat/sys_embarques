#include "main.h"
#include "isr.h"
#include "isr-mmio.h"
#include "uart.h"
#include "timer.h"

extern void _irqs_setup(void);
extern void _irqs_enable(void);
extern void _irqs_disable(void);
extern void _wfi(void);

void irqs_setup()
{
    _irqs_setup();
};
void irqs_enable()
{
    _irqs_enable();
};
void irqs_disable()
{
    _irqs_disable();
};
void wfi(void)
{
    _wfi();
};

struct handler_t
{
    void (*callback)(uint32_t, void *);
    void *cookie;
};

struct handler_t handlers[NIRQS];

void isr_handler()
{
    volatile uint32_t *vic_base = (volatile uint32_t *)VIC_BASE_ADDR;
    uint32_t active_irqs = vic_base[VICIRQSTATUS >> 2];

    for (uint32_t i = 0; i < NIRQS; i++)
    {
        if (active_irqs & (1 << i))
        {
            struct handler_t *handler = &handlers[i];
            if (handler->callback != NULL)
            {
                handler->callback(i, handler->cookie);
            }
        }
    }
}

/*
 * Enable the given interrupt,
 * like UART0_IRQ
 */
void irq_enable(uint32_t irq, void (*callback)(uint32_t, void *), void *cookie)
{
    switch (irq)
    {
    case UART0_IRQ:
        uart_irq_enable(UART0);
        mmio_write32((void *)VIC_BASE_ADDR, VICINTENABLE, UART0_IRQ_MASK);
        handlers[UART0_IRQ].callback = callback;
        handlers[UART0_IRQ].cookie = cookie;
        break;

    case UART1_IRQ:
        uart_irq_enable(UART1);
        mmio_write32((void *)VIC_BASE_ADDR, VICINTENABLE, UART1_IRQ_MASK);
        handlers[UART1_IRQ].callback = callback;
        handlers[UART1_IRQ].cookie = cookie;
        break;

    case UART2_IRQ:
        uart_irq_enable(UART2);
        mmio_write32((void *)VIC_BASE_ADDR, VICINTENABLE, UART2_IRQ_MASK);
        handlers[UART2_IRQ].callback = callback;
        handlers[UART2_IRQ].cookie = cookie;
        break;

    case TIMER0_IRQ:
        timer_irq_enable(TIMER0);
        timer_irq_enable(TIMER1);
        mmio_write32((void *)VIC_BASE_ADDR, VICINTENABLE, TIMER0_IRQ_MASK);
        handlers[TIMER0_IRQ].callback = callback;
        handlers[TIMER0_IRQ].cookie = cookie;
        break;

    case TIMER2_IRQ:
        timer_irq_enable(TIMER2);
        timer_irq_enable(TIMER3);
        mmio_write32((void *)VIC_BASE_ADDR, VICINTENABLE, TIMER2_IRQ_MASK);
        handlers[TIMER2_IRQ].callback = callback;
        handlers[TIMER2_IRQ].cookie = cookie;
        break;

    default:
        break;
    }
};

/*
 * Disable the given interrupt,
 * like UART0_IRQ
 */
void irq_disable(uint32_t irq)
{
    switch (irq)
    {
    case UART0_IRQ:
        uart_irq_disable(UART0);
        mmio_write32((void *)VIC_BASE_ADDR, VICINTCLEAR, UART0_IRQ_MASK);
        handlers[UART0_IRQ].callback = NULL;
        handlers[UART0_IRQ].cookie = NULL;
        break;

    case UART1_IRQ:
        uart_irq_disable(UART1);
        mmio_write32((void *)VIC_BASE_ADDR, VICINTCLEAR, UART1_IRQ_MASK);
        handlers[UART1_IRQ].callback = NULL;
        handlers[UART1_IRQ].cookie = NULL;
        break;

    case UART2_IRQ:
        uart_irq_disable(UART2);
        mmio_write32((void *)VIC_BASE_ADDR, VICINTCLEAR, UART2_IRQ_MASK);
        handlers[UART2_IRQ].callback = NULL;
        handlers[UART2_IRQ].cookie = NULL;

    case TIMER0_IRQ:
        timer_irq_disable(TIMER0);
        timer_irq_disable(TIMER1);
        mmio_write32((void *)VIC_BASE_ADDR, VICINTCLEAR, TIMER0_IRQ_MASK);
        handlers[TIMER0_IRQ].callback = NULL;
        handlers[TIMER0_IRQ].cookie = NULL;
        break;

    case TIMER2_IRQ:
        timer_irq_disable(TIMER2);
        timer_irq_disable(TIMER3);
        mmio_write32((void *)VIC_BASE_ADDR, VICINTCLEAR, TIMER2_IRQ_MASK);
        handlers[TIMER2_IRQ].callback = NULL;
        handlers[TIMER2_IRQ].cookie = NULL;
        break;

    default:
        break;
    }
};