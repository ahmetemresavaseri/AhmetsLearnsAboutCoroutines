#ifndef MEMORY_POOL_H
#define MEMORY_POOL_H

#include <stddef.h>

typedef struct MemoryPool MemoryPool;

MemoryPool* pool_create(size_t block_size, size_t block_count);
void* pool_alloc(MemoryPool* pool);
void pool_free(MemoryPool* pool, void* ptr);
int pool_is_full(MemoryPool* pool);
size_t pool_available(MemoryPool* pool);
void pool_destroy(MemoryPool* pool);

// BONUS: Statistics
void pool_print_stats(MemoryPool* pool);

#endif
