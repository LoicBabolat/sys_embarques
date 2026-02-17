#include "main.h"
#include "isr.h"
#include "isr-mmio.h"
#include "uart.h"

extern void _irqs_setup(void);
extern void _irqs_enable(void);
extern void _irqs_disable(void);
extern void _wfi(void);

void irqs_setup(){
    _irqs_setup();
};
void irqs_enable(){
    _irqs_enable();
};
void irqs_disable(){
    _irqs_disable();
};
void wfi(void){
    _wfi();
};

struct handler {
    void (*callback)(uint32_t, void*);
    void* cookie;
};

struct handler handlers[NIRQS];

void isr_handler() {
    volatile uint32_t* vic_base = (volatile uint32_t*)VIC_BASE_ADDR;
    uint32_t active_irqs = vic_base[VICIRQSTATUS >> 2];

    for (uint32_t i = 0; i < NIRQS; i++) {
        if (active_irqs & (1 << i)) {
            struct handler* handler = &handlers[i];
            if (handler->callback != NULL) {
                handler->callback(i, handler->cookie);
            }
            irq_clear(i);
        }
    }

}
/*
 * Enable the given interrupt,
 * like UART0_IRQ
 */
void irq_enable(uint32_t irq,void(*callback)(uint32_t,void*),void*cookie){

    switch (irq)
    {
    case UART0_IRQ:
        uart_irq_enable(UART0); 
        mmio_write32((void*)VIC_BASE_ADDR, VICINTENABLE, UART0_IRQ_MASK);
        handlers[UART0_IRQ].callback = callback;
        handlers[UART0_IRQ].cookie = cookie;
        break;
    
    case UART1_IRQ:
        uart_irq_enable(UART1); 
        mmio_write32((void*)VIC_BASE_ADDR, VICINTENABLE, UART1_IRQ_MASK);
        handlers[UART1_IRQ].callback = callback;
        handlers[UART1_IRQ].cookie = cookie;
        break;
    
    case UART2_IRQ:
        uart_irq_enable(UART2);
        mmio_write32((void*)VIC_BASE_ADDR, VICINTENABLE, UART2_IRQ_MASK);
        handlers[UART2_IRQ].callback = callback;
        handlers[UART2_IRQ].cookie = cookie;
        break;
    default:
        break;
    }

};

/*
 * Disable the given interrupt,
 * like UART0_IRQ
 */
void irq_disable(uint32_t irq){
    switch (irq)
    {
    case UART0_IRQ:
        uart_irq_disable(UART0); 
        mmio_write32((void*)VIC_BASE_ADDR, VICINTCLEAR, UART0_IRQ_MASK);
        handlers[UART0_IRQ].callback = NULL;
        handlers[UART0_IRQ].cookie = NULL;
        break;
    
    case UART1_IRQ:
        uart_irq_disable(UART1); 
        mmio_write32((void*)VIC_BASE_ADDR, VICINTCLEAR, UART1_IRQ_MASK);
        handlers[UART1_IRQ].callback = NULL;
        handlers[UART1_IRQ].cookie = NULL;
        break;
    
    case UART2_IRQ:
        uart_irq_disable(UART2);
        mmio_write32((void*)VIC_BASE_ADDR, VICINTCLEAR, UART2_IRQ_MASK);
        handlers[UART2_IRQ].callback = NULL;
        handlers[UART2_IRQ].cookie = NULL;
    default:
        break;
    }
};

void irq_clear(uint32_t irq) {
    switch (irq)
    {
    case UART0_IRQ:
        uart_irq_clear(UART0); 
        break;
    
    case UART1_IRQ:
        uart_irq_clear(UART1); 
        break;
    
    case UART2_IRQ:
        uart_irq_clear(UART2);
        break;
    default:
        break;
    }
}