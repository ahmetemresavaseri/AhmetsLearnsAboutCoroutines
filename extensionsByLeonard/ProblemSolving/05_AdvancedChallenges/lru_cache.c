#include <stdio.h>
#include <stdlib.h>

// TODO: Define structures for LRU Cache
// Hint: Use a hash table + doubly linked list

typedef struct Node {
    int key;
    int value;
    struct Node* prev;
    struct Node* next;
} Node;

typedef struct {
    int capacity;
    int size;
    // TODO: Add hash table and list pointers
} LRUCache;

LRUCache* create_cache(int capacity) {
    // TODO: Initialize cache
    return NULL;
}

int get(LRUCache* cache, int key) {
    // TODO: Get value and mark as recently used
    return -1;
}

void put(LRUCache* cache, int key, int value) {
    // TODO: Insert/update and handle eviction
}

void destroy_cache(LRUCache* cache) {
    // TODO: Free all memory
}

// Test function
int main() {
    LRUCache* cache = create_cache(2);

    put(cache, 1, 1);
    put(cache, 2, 2);
    printf("get(1): %d (expected: 1)\n", get(cache, 1));
    put(cache, 3, 3);  // Evicts key 2
    printf("get(2): %d (expected: -1)\n", get(cache, 2));

    destroy_cache(cache);
    return 0;
}
