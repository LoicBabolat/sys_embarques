#include "console_cmd.h"
#include "console.h"
#include "main.h"
#include "utils.h"

void exec_cmd(char *line, uint32_t cmd_end_pos)
{
    char cmd[MAX_STRING_LENGTH];
    char arg[MAX_STRING_LENGTH];
    int i = 0;
    while (line[i] != '\0' && i < MAX_STRING_LENGTH)
    {
        if (i < cmd_end_pos)
        {
            cmd[i] = line[i];
        }
        else if (i == cmd_end_pos)
        {
            cmd[i] = '\0';
        }
        else
        {
            arg[i - cmd_end_pos - 1] = line[i];
        }
        i++;
    }
    arg[i - cmd_end_pos - 1] = '\0';

    if (streq(cmd, "davinci", cmd_end_pos))
    {
        da_vinci_callback(line + cmd_end_pos + 1);
    }
    else
    {
        kprintf("Unknown command: %s\n", cmd);
    }
}

void da_vinci_callback(char *string)
{
    int original_row, original_col;
    cursor_position(&original_row, &original_col);

    kprintf("Da Vinci says: ");

    int length = 0;
    while (string[length] != '\0' && length < MAX_STRING_LENGTH)
    {
        length++;
    }

    for (int i = length - 1; i >= 0; i--)
    {
        kprintf("%c", string[i]);
    }

    kprintf("\r\n");
}