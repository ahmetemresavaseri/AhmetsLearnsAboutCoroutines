#include "allocator.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct BlockHeader {
    size_t size;
    int is_free;
    struct BlockHeader* next;
} BlockHeader;

static void* memory_pool = NULL;
static BlockHeader* free_list = NULL;
static size_t pool_size = 0;

void allocator_init(size_t size) {
    // TODO: Allocate memory pool and initialize free list
    // Hint: Use malloc to get the pool, then set up the first free block
}

void* my_malloc(size_t size) {
    // TODO: Implement first-fit or best-fit allocation
    // 1. Find a suitable free block
    // 2. If found, mark as used and return pointer to user data
    // 3. Consider splitting large blocks
    return NULL;
}

void my_free(void* ptr) {
    // TODO: Mark block as free
    // TODO: Coalesce adjacent free blocks
}

void print_memory_map() {
    // TODO: Print visualization of memory layout
    printf("=== Memory Map ===\n");
    // Show each block: [FREE 64B] [USED 32B] [FREE 128B] etc.
}

void allocator_destroy() {
    // TODO: Free the memory pool
    if (memory_pool) {
        free(memory_pool);
        memory_pool = NULL;
        free_list = NULL;
    }
}

AllocatorStats get_stats() {
    AllocatorStats stats = {0};
    // TODO: Implement statistics tracking
    return stats;
}
