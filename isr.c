#include "main.h"
#include "isr.h"

#include "isr-mmio.h"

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
/*
 * Enable the given interrupt,
 * like UART0_IRQ
 */
void irq_enable(uint32_t irq,void(*callback)(uint32_t,void*),void*cookie){};

/*
 * Disable the given interrupt,
 * like UART0_IRQ
 */
void irq_disable(uint32_t irq){};