#include "main.h"
#include "uart.h"
#include "console.h"
#include "timer.h"
#include "utils.h"
#include "console_cmd.h"

uint32_t timer_irq = 0;

int rowPos = 1, colPos = 1;

uint8_t escMode = 0; // 0: normal, 1: received an esc char, 2: received an esc char followed by a [ char

char line_buffer[80];
char cmd_end_pos = 0;
int string_pos = 0;
void (*line_callback)(char *) = NULL;

void display_time()
{
    uint32_t ms0 = get_timer_ms(timer_irq);

    int initColPos = colPos;

    int string_len = string_length("Timer:  ms", MAX_STRING_LENGTH) + count_digits(ms0);
    cursor_at(rowPos, NCOLS - string_len);
    kprintf("Timer: %d ms", ms0);

    cursor_at(rowPos + 1, initColPos);
}

void cursor_left()
{
    cursor_at(rowPos, colPos - 1);
}

void cursor_right()
{
    cursor_at(rowPos, colPos + 1);
}

void cursor_down()
{
    cursor_at(rowPos + 1, colPos);
}

void cursor_up()
{
    cursor_at(rowPos - 1, colPos);
}

void cursor_at(int row, int col)
{
    while (col > NCOLS)
    {
        col -= NCOLS;
        row++;
    }

    while (col < 1)
    {
        col += NCOLS;
        row--;
    }

    if (row < 1 || row > NROWS || col < 1 || col > NCOLS)
    {
        return;
    }

    rowPos = row;
    colPos = col;

    clear_cursor();
    kprintf("\033[%d;%dH", row, col);
}

void cursor_position(int *row, int *col)
{
    if (row != NULL)
        *row = rowPos;
    if (col != NULL)
        *col = colPos;
}

void cursor_hide()
{
    uart_send_string(UART0, "\033[?25l");
}

void cursor_show()
{
    uart_send_string(UART0, "\033[?25h");
}

void console_color(uint8_t color) {}

void console_clear()
{
    uart_send_string(UART0, "\033[H\033[2J");
}

void console_newline(uint8_t row)
{
    kprintf("\r\n");
    cursor_at(row, 1);

    // Print prompt
    kprintf("$ ");
    cursor_at(row, 3);
}

void console_init(uint32_t timer)
{
    timer_irq = timer;
    console_clear();

    console_newline(rowPos);
}

void console_echo(uint8_t byte)
{
    if (escMode == 2)
    {
        switch (byte)
        {
        case 65:
            // cursor_up();
            break;
        case 66:
            // cursor_down();
            break;
        case 67:
            cursor_right();
            break;
        case 68:
            cursor_left();
            break;
        default:
            kprintf("Received an unknown escape sequence: ESC [ %c", byte);
        }
        escMode = 0;
    }
    else
    {
        if (byte == 27 || byte == 91)
        {
            if (escMode == 1)
            {
                escMode = 2;
            }
            else
            {
                escMode = 1;
            }
        }
        else if (byte == 13)
        { // Enter key
            cursor_at(rowPos + 1, 1);

            // Null-terminate the line
            line_buffer[string_pos] = '\0';
            string_pos = 0;

            display_time();
            exec_cmd(line_buffer, cmd_end_pos);
            cmd_end_pos = 0;

            console_newline(rowPos + 1);
        }
        else if (byte == 127 || byte == 8)
        { // Backspace
            if (string_pos > 0)
            {
                if (string_pos == (cmd_end_pos + 1) && cmd_end_pos != 0)
                    cmd_end_pos = 0;
                string_pos--;
                colPos--;
                kprintf("\b \b");
            }
        }
        else if (byte >= 32 && byte < 127)
        { // Printable character
            if (string_pos < MAX_STRING_LENGTH - 1)
            {
                if (cmd_end_pos == 0 && byte == 32)
                    cmd_end_pos = string_pos;
                line_buffer[string_pos++] = byte;

                kprintf("%c", byte);
                colPos++;
            }
        }
        else
        {
            kprintf("Received non-printable: %d\n", byte);
            console_newline(rowPos + 1);
        }
    }
}

void echo_cursor()
{
    kprintf("_");
    kprintf("%c", 8);
}

void clear_cursor()
{
    kprintf(" ");
    kprintf("%c", 8);
}