#ifndef ALLOCATOR_H
#define ALLOCATOR_H

#include <stddef.h>

void allocator_init(size_t pool_size);
void* my_malloc(size_t size);
void my_free(void* ptr);
void print_memory_map();
void allocator_destroy();

// BONUS: Statistics
typedef struct {
    size_t total_allocations;
    size_t total_frees;
    size_t current_allocated;
    size_t peak_allocated;
} AllocatorStats;

AllocatorStats get_stats();

#endif
