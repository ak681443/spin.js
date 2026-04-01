/* ============================================================================
 * PS/2 Keyboard Driver
 * Handles keyboard input via IRQ1
 * ============================================================================ */

#include "../include/keyboard.h"
#include "../include/idt.h"
#include "../include/ports.h"
#include "../include/vga.h"
#include "../include/shell.h"

static key_buffer_t kbd_buffer = { .read_pos = 0, .write_pos = 0, .count = 0 };

/* US QWERTY scancode to ASCII lookup table */
static const char scancode_ascii[] = {
    0,   27, '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', '\b',
    '\t', 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', '\n',
    0,   'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`',
    0,   '\\', 'z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/', 0,
    '*', 0,  ' '
};

static const char scancode_ascii_shift[] = {
    0,   27, '!', '@', '#', '$', '%', '^', '&', '*', '(', ')', '_', '+', '\b',
    '\t', 'Q', 'W', 'E', 'R', 'T', 'Y', 'U', 'I', 'O', 'P', '{', '}', '\n',
    0,   'A', 'S', 'D', 'F', 'G', 'H', 'J', 'K', 'L', ':', '"', '~',
    0,   '|', 'Z', 'X', 'C', 'V', 'B', 'N', 'M', '<', '>', '?', 0,
    '*', 0,  ' '
};

static bool shift_pressed = false;
static bool caps_lock = false;

void key_buffer_push(char c) {
    if (kbd_buffer.count < KEY_BUFFER_SIZE) {
        kbd_buffer.buffer[kbd_buffer.write_pos] = c;
        kbd_buffer.write_pos = (kbd_buffer.write_pos + 1) % KEY_BUFFER_SIZE;
        kbd_buffer.count++;
    }
}

char key_buffer_pop(void) {
    if (kbd_buffer.count == 0) return 0;

    char c = kbd_buffer.buffer[kbd_buffer.read_pos];
    kbd_buffer.read_pos = (kbd_buffer.read_pos + 1) % KEY_BUFFER_SIZE;
    kbd_buffer.count--;
    return c;
}

bool key_buffer_empty(void) {
    return kbd_buffer.count == 0;
}

static void keyboard_callback(registers_t *regs) {
    (void)regs;
    uint8_t scancode = port_byte_in(KEYBOARD_DATA_PORT);

    /* Handle key release (bit 7 set) */
    if (scancode & 0x80) {
        uint8_t released = scancode & 0x7F;
        if (released == 0x2A || released == 0x36) { /* Left/Right Shift */
            shift_pressed = false;
        }
        return;
    }

    /* Handle special keys */
    switch (scancode) {
        case 0x2A: /* Left Shift */
        case 0x36: /* Right Shift */
            shift_pressed = true;
            return;
        case 0x3A: /* Caps Lock */
            caps_lock = !caps_lock;
            return;
    }

    if (scancode < sizeof(scancode_ascii)) {
        char c;
        if (shift_pressed) {
            c = scancode_ascii_shift[scancode];
        } else {
            c = scancode_ascii[scancode];
        }

        /* Handle caps lock for letters */
        if (caps_lock && c >= 'a' && c <= 'z') {
            c -= 32;
        } else if (caps_lock && c >= 'A' && c <= 'Z' && !shift_pressed) {
            /* Already uppercase from shift table, but caps+shift = lowercase */
        }

        if (c != 0) {
            shell_process_input(c);
        }
    }
}

void keyboard_init(void) {
    register_interrupt_handler(IRQ1, keyboard_callback);
    /* Unmask IRQ1 */
    uint8_t mask = port_byte_in(0x21);
    mask &= ~(1 << 1);
    port_byte_out(0x21, mask);
}
