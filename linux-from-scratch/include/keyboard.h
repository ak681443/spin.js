#ifndef KEYBOARD_H
#define KEYBOARD_H

#include "types.h"

#define KEYBOARD_DATA_PORT    0x60
#define KEYBOARD_STATUS_PORT  0x64

void keyboard_init(void);
char keyboard_get_char(void);

/* Key buffer */
#define KEY_BUFFER_SIZE 256
typedef struct {
    char buffer[KEY_BUFFER_SIZE];
    int  read_pos;
    int  write_pos;
    int  count;
} key_buffer_t;

void key_buffer_push(char c);
char key_buffer_pop(void);
bool key_buffer_empty(void);

#endif
