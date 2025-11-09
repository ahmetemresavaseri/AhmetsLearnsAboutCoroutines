#include "memory_pool.h"
#include <stdlib.h>
#include <stdio.h>

struct MemoryPool {
    void* memory;           // Pointer to the pool memory
    void** free_list;       // Array of pointers to free blocks
    size_t block_size;      // Size of each block
    size_t block_count;     // Total number of blocks
    size_t free_count;      // Number of free blocks
};

MemoryPool* pool_create(size_t block_size, size_t block_count) {
    // TODO: Allocate pool structure
    // TODO: Allocate memory for blocks
    // TODO: Initialize free list (all blocks initially free)
    return NULL;
}

void* pool_alloc(MemoryPool* pool) {
    // TODO: Check if blocks available
    // TODO: Pop a block from free list
    // TODO: Return pointer to block
    return NULL;
}

void pool_free(MemoryPool* pool, void* ptr) {
    // TODO: Validate ptr is within pool bounds (optional safety check)
    // TODO: Push block back to free list
}

int pool_is_full(MemoryPool* pool) {
    // TODO: Return 1 if no free blocks, 0 otherwise
    return 0;
}

size_t pool_available(MemoryPool* pool) {
    // TODO: Return number of free blocks
    return 0;
}

void pool_destroy(MemoryPool* pool) {
    // TODO: Free all allocated memory
}

void pool_print_stats(MemoryPool* pool) {
    if (!pool) return;

    printf("Pool Statistics:\n");
    printf("  Block size: %zu bytes\n", pool->block_size);
    printf("  Total blocks: %zu\n", pool->block_count);
    printf("  Free blocks: %zu\n", pool->free_count);
    printf("  Used blocks: %zu\n", pool->block_count - pool->free_count);
    printf("  Utilization: %.1f%%\n",
           100.0 * (pool->block_count - pool->free_count) / pool->block_count);
}
