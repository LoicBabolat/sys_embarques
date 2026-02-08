#include "main.h"
#include "uart.h"
#include "console.h"

int rowPos = 1, colPos = 1;
uint8_t currPosValue = 0;

void cursor_left() {
    cursor_at(rowPos, colPos - 1);
}

void cursor_right() {
    cursor_at(rowPos, colPos + 1);
}

void cursor_down() {
    cursor_at(rowPos + 1, colPos);
}

void cursor_up() {
    cursor_at(rowPos - 1, colPos);
}

void cursor_at(int row, int col) {
    
    while(col > NCOLS) {
        col -= NCOLS;
        row++;
    }

    while(col < 1) {
        col += NCOLS;
        row--;
    }
    
    if(row < 1 || row > NROWS || col < 1 || col > NCOLS) {
        return;
    }
    
    rowPos = row;
    colPos = col;

    clear_cursor();
    kprintf("\033[%d;%dH", row, col);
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
    if(byte > 31 && byte < 127){
        kprintf("%c", byte);
        cursor_right();
    }
    else if(byte == 127) { // delete or backspace
        kprintf("%c", 8);
        kprintf("%c", 32);
        kprintf("%c", 8);
        cursor_left();
    }
    else if(byte == 13) { // carriage return
        kprintf("\r\n");
        cursor_at(rowPos + 1, 1);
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