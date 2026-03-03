#include "main.h"
#include "uart.h"
#include "console.h"
#include "isr.h"
#include "isr-mmio.h"
#include "ring_buffer.h"
#include "stream.h"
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

static ring_t uart0_ring;
static int uart0_stream;

void check_memory()
{
  void *max = (void *)MEMORY;
  void *addr = &stack_top;
  if (addr >= max)
    panic();
}

void callback(uint32_t irq, void *cookie)
{
  uint8_t c;
  console_echo(c);
}

void process_ring()
{
  uint8_t buf[64];
  int n = stream_read(uart0_stream, buf, sizeof(buf));
  for (int i = 0; i < n; i++)
    console_echo(buf[i]);
}

static void on_uart0_write(void *cookie)
{
  uint8_t byte;
  while (!ring_full(&uart0_ring) && uart_receive(UART0, &byte))
    stream_write(uart0_stream, &byte, 1);

  stream_set_write_listener(uart0_stream, NULL, NULL);
}

static void uart0_rx_irq(uint32_t irq, void *cookie)
{
  stream_set_write_listener(uart0_stream, on_uart0_write, NULL);
  uart_irq_clear(irq);
}

static void on_uart0_rx(void *cookie)
{
  uint8_t buf[64];
  int n = stream_read(uart0_stream, buf, sizeof(buf));
  for (int i = 0; i < n; i++)
    console_echo(buf[i]);
}

/**
 * This is the C entry point, upcalled once the hardware has been setup properly
 * in assembly language, see the startup.s file.
 */
void _start()
{

  check_memory();

  ring_init(&uart0_ring);
  uart0_stream = stream_open(&uart0_ring);
  stream_set_read_listener(uart0_stream, on_uart0_rx, NULL);

  console_init(TIMER0_IRQ);

  irqs_setup();
  irq_enable(UART0_IRQ, uart0_rx_irq, NULL);
  irq_enable(TIMER0_IRQ, timer_handler, NULL);
  irqs_enable();

  while (1)
  {
    stream_dispatch(uart0_stream);
    irqs_disable();
    if (ring_empty(&uart0_ring))
    {
      wfi();
      irqs_enable();
    }
    else
      irqs_enable();
  }
}
