/* ============================================================================
 * Programmable Interval Timer (PIT) Driver
 * Provides system tick counter and sleep functionality
 * ============================================================================ */

#include "../include/timer.h"
#include "../include/idt.h"
#include "../include/ports.h"

static uint32_t tick_count = 0;

static void timer_callback(registers_t *regs) {
    (void)regs;
    tick_count++;
}

void timer_init(uint32_t frequency) {
    register_interrupt_handler(IRQ0, timer_callback);

    uint32_t divisor = PIT_FREQUENCY / frequency;

    /* Send command byte */
    port_byte_out(0x43, 0x36);

    /* Send divisor (low byte then high byte) */
    port_byte_out(0x40, (uint8_t)(divisor & 0xFF));
    port_byte_out(0x40, (uint8_t)((divisor >> 8) & 0xFF));

    /* Unmask IRQ0 */
    uint8_t mask = port_byte_in(0x21);
    mask &= ~(1 << 0);
    port_byte_out(0x21, mask);
}

uint32_t timer_get_ticks(void) {
    return tick_count;
}

void timer_wait(uint32_t ticks) {
    uint32_t target = tick_count + ticks;
    while (tick_count < target) {
        __asm__ volatile("hlt");
    }
}
