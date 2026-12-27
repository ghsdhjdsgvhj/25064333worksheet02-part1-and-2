#ifndef INCLUDE_INPUT_BUFFER_H
#define INCLUDE_INPUT_BUFFER_H

#include "types.h"

#define INPUT_BUFFER_OVERFLOW (-2)

int input_buffer_put(u8int value);
void input_buffer_set_line_mode(int enabled);
int input_buffer_uses_line_mode(void);
int getc(void);
int readline(char *buffer, u32int size);

#endif
