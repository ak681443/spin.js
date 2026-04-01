/* ============================================================================
 * Linux From Scratch - Kernel Main
 * Entry point for the C kernel after bootloader hands off control
 * ============================================================================ */

#include "../include/vga.h"
#include "../include/idt.h"
#include "../include/timer.h"
#include "../include/keyboard.h"
#include "../include/memory.h"
#include "../include/shell.h"
#include "../include/fs.h"

void kernel_main(void) {
    /* Initialize VGA display */
    vga_init();
    vga_set_color(VGA_LIGHT_GREEN, VGA_BLACK);
    vga_print("[OK] ");
    vga_set_color(VGA_LIGHT_GREY, VGA_BLACK);
    vga_print("VGA text mode initialized (80x25)\n");

    /* Initialize memory manager */
    memory_init();
    vga_set_color(VGA_LIGHT_GREEN, VGA_BLACK);
    vga_print("[OK] ");
    vga_set_color(VGA_LIGHT_GREY, VGA_BLACK);
    vga_print("Memory manager initialized (4MB heap)\n");

    /* Initialize paging */
    paging_init();
    vga_set_color(VGA_LIGHT_GREEN, VGA_BLACK);
    vga_print("[OK] ");
    vga_set_color(VGA_LIGHT_GREY, VGA_BLACK);
    vga_print("Paging enabled (4MB identity mapped)\n");

    /* Set up IDT and interrupts */
    idt_init();
    vga_set_color(VGA_LIGHT_GREEN, VGA_BLACK);
    vga_print("[OK] ");
    vga_set_color(VGA_LIGHT_GREY, VGA_BLACK);
    vga_print("IDT loaded (256 entries, PIC remapped)\n");

    /* Initialize PIT timer at 100Hz */
    timer_init(100);
    vga_set_color(VGA_LIGHT_GREEN, VGA_BLACK);
    vga_print("[OK] ");
    vga_set_color(VGA_LIGHT_GREY, VGA_BLACK);
    vga_print("PIT timer initialized (100 Hz)\n");

    /* Initialize keyboard driver */
    keyboard_init();
    vga_set_color(VGA_LIGHT_GREEN, VGA_BLACK);
    vga_print("[OK] ");
    vga_set_color(VGA_LIGHT_GREY, VGA_BLACK);
    vga_print("PS/2 keyboard driver loaded\n");

    /* Initialize RAM filesystem */
    fs_init();
    vga_set_color(VGA_LIGHT_GREEN, VGA_BLACK);
    vga_print("[OK] ");
    vga_set_color(VGA_LIGHT_GREY, VGA_BLACK);
    vga_print("RAM filesystem mounted\n");

    vga_print("\n");

    /* Launch interactive shell */
    shell_init();
    shell_run();
}
