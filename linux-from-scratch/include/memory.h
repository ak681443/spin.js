#ifndef MEMORY_H
#define MEMORY_H

#include "types.h"

/* Simple memory management */
#define HEAP_START  0x100000    /* 1MB - start of heap */
#define HEAP_SIZE   0x400000    /* 4MB heap */
#define BLOCK_SIZE  4096        /* 4KB blocks */
#define MAX_BLOCKS  (HEAP_SIZE / BLOCK_SIZE)

void memory_init(void);
void *kmalloc(size_t size);
void kfree(void *ptr);
void *memset(void *dest, int val, size_t count);
void *memcpy(void *dest, const void *src, size_t count);
int   memcmp(const void *a, const void *b, size_t count);
size_t memory_used(void);
size_t memory_free(void);

/* Paging */
#define PAGE_SIZE       4096
#define PAGE_PRESENT    0x1
#define PAGE_WRITE      0x2
#define PAGE_USER       0x4

void paging_init(void);

#endif
