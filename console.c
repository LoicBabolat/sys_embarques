#include "main.h"
#include "uart.h"
#include "console.h"

int rowPos = 1, colPos = 1;
uint8_t currPosValue = 0;

void cursor_left() {
    if(colPos > 1) {
        clear_cursor();
        kprintf("\033[D");
        colPos--;
    }
}

void cursor_right() {
    if(colPos < NCOLS) {
        clear_cursor();
        kprintf("\033[C");
        colPos++;
    }
}

void cursor_down() {
    if(rowPos < NROWS) {
        clear_cursor();
        kprintf("\033[B");
        rowPos++;
    }
}

void cursor_up() {
    if(rowPos > 1) {
        clear_cursor();
        kprintf("\033[A");
        rowPos--;
    }
}

void cursor_at(int row, int col) {
    if(row < 0 || row >= NROWS || col < 0 || col >= NCOLS) {
        return;
    }
    kprintf("\033[%d;%dH", row, col);
    rowPos = row;
    colPos = col;
}

void cursor_position(int* row, int* col) {
    if(row != NULL)
        *row = rowPos;
    if(col != NULL)
        *col = colPos;
}

void cursor_hide() {
    uart_send_string(UART0, "\033[?25l");
}

void cursor_show() {
    uart_send_string(UART0, "\033[?25h");
}

void console_color(uint8_t color) {}

void console_clear() {
    uart_send_string(UART0, "\033[H\033[2J");
}

void console_init(void (*callback)(char*)) {
    console_clear();
    cursor_at(rowPos, colPos);
    cursor_hide();
    echo_cursor();
}

void console_echo(uint8_t byte) {
    if(byte > 31 && byte < 127)
        kprintf("%c", byte);
    else if(byte == 127) { // delete or backspace
        kprintf("%c", 8);
        kprintf("%c", 32);
        kprintf("%c", 8);
    }
    else if(byte == 13) { // carriage return
        kprintf("\r\n");
    }
    else
        kprintf("Received a non-printable character: %d", byte);

    echo_cursor();
}

void echo_cursor() {
    kprintf("_");
    kprintf("%c", 8);
}

void clear_cursor() {
    kprintf(" ");
    kprintf("%c", 8);
}