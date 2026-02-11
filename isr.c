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

struct handler_t {
    void (*callback)(void*);
    void* cookie;
};

struct handler_t handlers[NIRQS];

void isr_handler() {
    // uint32_t irqs = vic_load_irqs();
    // for (uint32_t i=0 ; i<32 ; i++) {
    //     struct handler_t* handler;
    //     handler = &handlers[i];
    //     if (irqs & (1<<i))
    //         handler->callback(handler->cookie);
    // }
    // vic_ack_irqs(irqs);
    kprintf("Interrupt received!\n");

    return;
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
        break;
    
    case UART1_IRQ:
        uart_irq_enable(UART1); 
        mmio_write32((void*)VIC_BASE_ADDR, VICINTENABLE, UART1_IRQ_MASK);
        break;
    
    case UART2_IRQ:
        uart_irq_enable(UART2);
        mmio_write32((void*)VIC_BASE_ADDR, VICINTENABLE, UART2_IRQ_MASK);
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
        break;
    
    case UART1_IRQ:
        uart_irq_disable(UART1); 
        mmio_write32((void*)VIC_BASE_ADDR, VICINTCLEAR, UART1_IRQ_MASK);
        break;
    
    case UART2_IRQ:
        uart_irq_disable(UART2);
        mmio_write32((void*)VIC_BASE_ADDR, VICINTCLEAR, UART2_IRQ_MASK);
    default:
        break;
    }
};