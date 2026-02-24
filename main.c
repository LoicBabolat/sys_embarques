#include "main.h"
#include "uart.h"
#include "console.h"
#include "isr.h"
#include "isr-mmio.h"
#include "ring_buffer.h"
#include "timer.h"

/*
 * Define ECHO_ZZZ to have a periodic reminder that this code is polling
 * the UART, actively. This means the processor is running continuously.
 * Polling is of course not the way to go, the processor should halt in
 * a low-power state and wake-up only to handle an interrupt from the UART.
 * But this would require setting up interrupts...
 */
#define ECHO_ZZZ

void panic()
{
  while (1)
    ;
}

// faire une boucle de 1sec
void wait()
{
  for (int i = 0; i < 1000000; i++)
  {
  }
}

uint32_t stack_top;

void check_memory()
{
  void *max = (void *)MEMORY;
  void *addr = &stack_top;
  if (addr >= max)
    panic();
}

void da_vinci_callback(char *line)
{
  int original_row, original_col;
  cursor_position(&original_row, &original_col);

  cursor_at(original_row + 1, 1);

  kprintf("Da Vinci says: ");

  int length = 0;
  while (line[length] != '\0' && length < MAX_STRING_LENGTH)
  {
    length++;
  }

  for (int i = length - 1; i >= 0; i--)
  {
    kprintf("%c", line[i]);
  }

  kprintf("\r\n");
}

void callback(uint32_t irq, void *cookie)
{
  uint8_t c;
  console_echo(c);
}

void process_ring()
{
  while (!ring_empty())
  {
    uint8_t c = ring_get();
    console_echo(c);
  }
}

/**
 * This is the C entry point, upcalled once the hardware has been setup properly
 * in assembly language, see the startup.s file.
 */
void _start()
{

  check_memory();

  console_init(da_vinci_callback);

  irqs_setup();
  irq_enable(UART0_IRQ, uart_rx_handler, NULL);
  irq_enable(TIMER0_IRQ, timer_handler, NULL);
  irqs_enable();

  while (1)
  {
    process_ring();
    irqs_disable();
    if (ring_empty())
    {
      wfi();
      irqs_enable();
    }
    else
      irqs_enable();
  }
}
