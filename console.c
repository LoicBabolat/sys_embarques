#include "main.h"
#include "uart.h"
#include "console.h"

int rowPos = 1, colPos = 1;

char line_buffer[80];
int string_pos = 0;
void (*line_callback)(char*) = NULL;

void cursor_left() {
    cursor_at(rowPos, colPos - 1);
}

void cursor_right() {
    cursor_at(rowPos, colPos + 1);
}

void cursor_down() {
    //cursor_at(rowPos + 1, colPos);
}

void cursor_up() {
    //cursor_at(rowPos - 1, colPos);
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

void console_newline(uint8_t row) {
    kprintf("\r\n");
    cursor_at(row, 1);

    // Print prompt
    kprintf("$ ");
    cursor_at(row, 3);
}

void console_init(void (*callback)(char*)) {
    line_callback = callback;
    cursor_hide();
    echo_cursor();
    console_clear();
    
    console_newline(rowPos);
}

void console_echo(uint8_t byte) {

    if (byte == 13) { // Enter key
        kprintf("\r\n");
        rowPos++;
        colPos = 1;

        // Null-terminate the line
        line_buffer[string_pos] = '\0';
        string_pos = 0;

        if (line_callback) {
            line_callback(line_buffer);
        }

        echo_cursor();
        console_newline(rowPos + 1);
    }
    else if (byte == 127 || byte == 8) { // Backspace
        if (string_pos > 0) {
            string_pos--;
            colPos--;
            kprintf("\b \b");
        }
    }
    else if (byte >= 32 && byte < 127) { // Printable character
        if (string_pos < MAX_STRING_LENGTH - 1) {
            line_buffer[string_pos++] = byte;
            kprintf("%c", byte);
            colPos++;
        }
    }
    else {
        kprintf("Received non-printable: %d", byte);
    }
}

void echo_cursor() {
    kprintf("_");
    kprintf("%c", 8);
}

void clear_cursor() {
    kprintf(" ");
    kprintf("%c", 8);
}