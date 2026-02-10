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
    // return;
}
/*
 * Enable the given interrupt,
 * like UART0_IRQ
 */
void irq_enable(uint32_t irq,void(*callback)(uint32_t,void*),void*cookie){
    uart_irq_enable(UART0);
};

/*
 * Disable the given interrupt,
 * like UART0_IRQ
 */
void irq_disable(uint32_t irq){};