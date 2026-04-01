#ifndef PORTS_H
#define PORTS_H

#include "types.h"

/* Read a byte from the specified port */
static inline uint8_t port_byte_in(uint16_t port) {
    uint8_t result;
    __asm__ volatile("inb %1, %0" : "=a"(result) : "Nd"(port));
    return result;
}

/* Write a byte to the specified port */
static inline void port_byte_out(uint16_t port, uint8_t data) {
    __asm__ volatile("outb %0, %1" : : "a"(data), "Nd"(port));
}

/* Read a word from the specified port */
static inline uint16_t port_word_in(uint16_t port) {
    uint16_t result;
    __asm__ volatile("inw %1, %0" : "=a"(result) : "Nd"(port));
    return result;
}

/* Write a word to the specified port */
static inline void port_word_out(uint16_t port, uint16_t data) {
    __asm__ volatile("outw %0, %1" : : "a"(data), "Nd"(port));
}

#endif
