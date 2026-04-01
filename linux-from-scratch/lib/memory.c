/* ============================================================================
 * Memory Manager
 * Simple bitmap-based allocator and basic paging setup
 * ============================================================================ */

#include "../include/memory.h"

/* Bitmap to track allocated blocks */
static uint8_t block_bitmap[MAX_BLOCKS / 8];
static uint32_t total_blocks = MAX_BLOCKS;
static uint32_t used_blocks = 0;

void *memset(void *dest, int val, size_t count) {
    uint8_t *d = (uint8_t *)dest;
    for (size_t i = 0; i < count; i++) {
        d[i] = (uint8_t)val;
    }
    return dest;
}

void *memcpy(void *dest, const void *src, size_t count) {
    uint8_t *d = (uint8_t *)dest;
    const uint8_t *s = (const uint8_t *)src;
    for (size_t i = 0; i < count; i++) {
        d[i] = s[i];
    }
    return dest;
}

int memcmp(const void *a, const void *b, size_t count) {
    const uint8_t *pa = (const uint8_t *)a;
    const uint8_t *pb = (const uint8_t *)b;
    for (size_t i = 0; i < count; i++) {
        if (pa[i] != pb[i]) return pa[i] - pb[i];
    }
    return 0;
}

static void bitmap_set(uint32_t bit) {
    block_bitmap[bit / 8] |= (1 << (bit % 8));
}

static void bitmap_clear(uint32_t bit) {
    block_bitmap[bit / 8] &= ~(1 << (bit % 8));
}

static bool bitmap_test(uint32_t bit) {
    return (block_bitmap[bit / 8] & (1 << (bit % 8))) != 0;
}

/* Find first free block */
static int32_t find_first_free(void) {
    for (uint32_t i = 0; i < total_blocks; i++) {
        if (!bitmap_test(i)) return (int32_t)i;
    }
    return -1;
}

/* Find first contiguous run of 'count' free blocks */
static int32_t find_first_free_run(uint32_t count) {
    if (count == 0) return -1;
    if (count == 1) return find_first_free();

    uint32_t run_start = 0;
    uint32_t run_length = 0;

    for (uint32_t i = 0; i < total_blocks; i++) {
        if (!bitmap_test(i)) {
            if (run_length == 0) run_start = i;
            run_length++;
            if (run_length == count) return (int32_t)run_start;
        } else {
            run_length = 0;
        }
    }
    return -1;
}

void memory_init(void) {
    memset(block_bitmap, 0, sizeof(block_bitmap));
    used_blocks = 0;
}

void *kmalloc(size_t size) {
    uint32_t blocks_needed = (size + BLOCK_SIZE - 1) / BLOCK_SIZE;
    if (blocks_needed == 0) blocks_needed = 1;

    int32_t start = find_first_free_run(blocks_needed);
    if (start < 0) return NULL;

    for (uint32_t i = 0; i < blocks_needed; i++) {
        bitmap_set(start + i);
    }
    used_blocks += blocks_needed;

    return (void *)(HEAP_START + start * BLOCK_SIZE);
}

void kfree(void *ptr) {
    if (!ptr) return;

    uint32_t addr = (uint32_t)ptr;
    if (addr < HEAP_START || addr >= HEAP_START + HEAP_SIZE) return;

    uint32_t block = (addr - HEAP_START) / BLOCK_SIZE;
    if (bitmap_test(block)) {
        bitmap_clear(block);
        used_blocks--;
    }
}

size_t memory_used(void) {
    return used_blocks * BLOCK_SIZE;
}

size_t memory_free(void) {
    return (total_blocks - used_blocks) * BLOCK_SIZE;
}

/* ============================================================================
 * Basic Paging
 * Identity-maps the first 16MB of physical memory
 * ============================================================================ */

static uint32_t page_directory[1024] __attribute__((aligned(4096)));
static uint32_t first_page_table[1024] __attribute__((aligned(4096)));

void paging_init(void) {
    /* Identity map first 4MB using a single page table */
    for (uint32_t i = 0; i < 1024; i++) {
        first_page_table[i] = (i * PAGE_SIZE) | PAGE_PRESENT | PAGE_WRITE;
    }

    /* Set up page directory */
    for (uint32_t i = 0; i < 1024; i++) {
        page_directory[i] = 0;
    }

    /* First entry points to our page table (covers 0-4MB) */
    page_directory[0] = ((uint32_t)first_page_table) | PAGE_PRESENT | PAGE_WRITE;

    /* Identity map 4MB-16MB with large pages (4MB pages) if PSE supported */
    /* For simplicity, we'll just use the first 4MB identity mapped */

    /* Load page directory and enable paging */
    __asm__ volatile(
        "mov %0, %%cr3\n"          /* Load page directory base */
        "mov %%cr0, %%eax\n"
        "or $0x80000000, %%eax\n"  /* Set PG bit */
        "mov %%eax, %%cr0\n"
        :
        : "r"(page_directory)
        : "eax"
    );
}
