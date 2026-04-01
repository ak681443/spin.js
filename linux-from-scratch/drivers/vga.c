/* ============================================================================
 * VGA Text Mode Driver
 * Handles all screen output in 80x25 text mode
 * ============================================================================ */

#include "../include/vga.h"
#include "../include/ports.h"

static uint16_t *vga_buffer = (uint16_t *)VGA_ADDRESS;
static int cursor_col = 0;
static int cursor_row = 0;
static uint8_t current_color = 0;

static uint16_t vga_entry(char c, uint8_t color) {
    return (uint16_t)c | ((uint16_t)color << 8);
}

static uint8_t vga_color(uint8_t fg, uint8_t bg) {
    return fg | (bg << 4);
}

void vga_init(void) {
    current_color = vga_color(VGA_LIGHT_GREY, VGA_BLACK);
    vga_clear();
}

void vga_clear(void) {
    for (int i = 0; i < VGA_WIDTH * VGA_HEIGHT; i++) {
        vga_buffer[i] = vga_entry(' ', current_color);
    }
    cursor_col = 0;
    cursor_row = 0;
    vga_update_cursor();
}

void vga_set_color(uint8_t fg, uint8_t bg) {
    current_color = vga_color(fg, bg);
}

void vga_scroll(void) {
    if (cursor_row >= VGA_HEIGHT) {
        /* Move all rows up by one */
        for (int i = 0; i < (VGA_HEIGHT - 1) * VGA_WIDTH; i++) {
            vga_buffer[i] = vga_buffer[i + VGA_WIDTH];
        }
        /* Clear the last row */
        for (int i = (VGA_HEIGHT - 1) * VGA_WIDTH; i < VGA_HEIGHT * VGA_WIDTH; i++) {
            vga_buffer[i] = vga_entry(' ', current_color);
        }
        cursor_row = VGA_HEIGHT - 1;
    }
}

void vga_update_cursor(void) {
    uint16_t pos = cursor_row * VGA_WIDTH + cursor_col;
    port_byte_out(0x3D4, 0x0F);
    port_byte_out(0x3D5, (uint8_t)(pos & 0xFF));
    port_byte_out(0x3D4, 0x0E);
    port_byte_out(0x3D5, (uint8_t)((pos >> 8) & 0xFF));
}

void vga_putchar(char c) {
    if (c == '\n') {
        cursor_col = 0;
        cursor_row++;
    } else if (c == '\r') {
        cursor_col = 0;
    } else if (c == '\t') {
        cursor_col = (cursor_col + 8) & ~7;
    } else if (c == '\b') {
        if (cursor_col > 0) {
            cursor_col--;
            vga_buffer[cursor_row * VGA_WIDTH + cursor_col] = vga_entry(' ', current_color);
        }
    } else {
        vga_buffer[cursor_row * VGA_WIDTH + cursor_col] = vga_entry(c, current_color);
        cursor_col++;
    }

    if (cursor_col >= VGA_WIDTH) {
        cursor_col = 0;
        cursor_row++;
    }

    vga_scroll();
    vga_update_cursor();
}

void vga_print(const char *str) {
    while (*str) {
        vga_putchar(*str++);
    }
}

void vga_print_at(const char *str, int col, int row) {
    cursor_col = col;
    cursor_row = row;
    vga_print(str);
}

void vga_set_cursor(int col, int row) {
    cursor_col = col;
    cursor_row = row;
    vga_update_cursor();
}

void vga_print_hex(uint32_t value) {
    char hex_chars[] = "0123456789ABCDEF";
    char buffer[11] = "0x00000000";

    for (int i = 9; i >= 2; i--) {
        buffer[i] = hex_chars[value & 0xF];
        value >>= 4;
    }
    vga_print(buffer);
}

void vga_print_dec(int32_t value) {
    if (value == 0) {
        vga_putchar('0');
        return;
    }

    if (value < 0) {
        vga_putchar('-');
        value = -value;
    }

    char buffer[12];
    int i = 0;
    while (value > 0) {
        buffer[i++] = '0' + (value % 10);
        value /= 10;
    }
    /* Print in reverse */
    for (int j = i - 1; j >= 0; j--) {
        vga_putchar(buffer[j]);
    }
}
