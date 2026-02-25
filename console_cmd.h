#ifndef CONSOLE_CMD_H_
#define CONSOLE_CMD_H_

#include <stdint.h>

void exec_cmd(char *line, uint32_t cmd_end_pos);

void da_vinci_callback(char *string);

#endif /* _CONSOLE_CMD_H_ */