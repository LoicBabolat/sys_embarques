#include "main.h"
#include "uart.h"
#include "console.h"

/*
 * Define ECHO_ZZZ to have a periodic reminder that this code is polling
 * the UART, actively. This means the processor is running continuously.
 * Polling is of course not the way to go, the processor should halt in
 * a low-power state and wake-up only to handle an interrupt from the UART.
 * But this would require setting up interrupts...
 */
#define ECHO_ZZZ

void panic() {
  while (1)
	  ;
}

// faire une boucle de 1sec
void wait(){
	for (int i=0; i<1000000; i++){
	}
}

uint32_t stack_top;

void check_memory() {
  void *max = (void*)MEMORY;
  void *addr = &stack_top;
  if (addr >= max)
    panic();
}

int ms_to_cycle(int ms) {
  return ms * 1000; // Based on the wait function
}

void da_vinci_callback(char* line) {
    int original_row, original_col;
    cursor_position(&original_row, &original_col);

    cursor_at(original_row + 1, 1);

    kprintf("Da Vinci says: ");

    int length = 0;
    while (line[length] != '\0' && length < MAX_STRING_LENGTH) {
        length++;
    }

    for (int i = length - 1; i >= 0; i--) {
        kprintf("%c", line[i]);
    }

    kprintf("\r\n");
}

/**
 * This is the C entry point, upcalled once the hardware has been setup properly
 * in assembly language, see the startup.s file.
 */
void _start() {

  check_memory();

  uart_send_string(UART0, "\nFor information:\n");
  uart_send_string(UART0, "  - Quit with \"C-a c\" to get to the QEMU console.\n");
  uart_send_string(UART0, "  - Then type in \"quit\" to stop QEMU.\n");

  uart_send_string(UART0, "\nHello world!\n");

  console_init(da_vinci_callback);

  int cycleCounter = 0;
  uint8_t escMode = 0; // 0: normal, 1: received an esc char, 2: received an esc char followed by a [ char
  uint8_t cursorVisible = 1; // 1: visible, 0: hidden

while (1) {

  if(cycleCounter == ms_to_cycle(400) && cycleCounter == 1 || cycleCounter == ms_to_cycle(800)) {
    cycleCounter = 0;
    if(cursorVisible) {
      clear_cursor();
      cursorVisible = 0;
    } else {
      echo_cursor();
      cursorVisible = 1;
    }
  }
  cycleCounter++;

  uint8_t c;
    if (0==uart_receive(UART0,&c))
      continue;
    else if (c == 27 || c == 91) {
      if(escMode == 1){
        escMode = 2;
      } else {
        escMode = 1;  
      }
    }
    else if (escMode == 2) {
      switch (c) {
        case 65:
          cursor_up();
          break;
        case 66:
          cursor_down();
          break;
        case 67:
          cursor_right();
          break;
        case 68:
          cursor_left();
          break;
        default:
          kprintf("Received an unknown escape sequence: ESC [ %c", c);
      }
      escMode = 0;
    }
    else{
      console_echo(c);}
}
}
