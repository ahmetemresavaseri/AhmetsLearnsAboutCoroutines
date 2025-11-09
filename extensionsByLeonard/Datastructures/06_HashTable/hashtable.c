#include "hashtable.h"
#include <stdlib.h>
#include <string.h>

// Helper: hash function (djb2)
static unsigned long hash_function(const char* str, size_t capacity) {
    unsigned long hash = 5381;
    int c;
    while ((c = *str++))
        hash = ((hash << 5) + hash) + c;
    return hash % capacity;
}

HashTable* create_table(size_t capacity) {
    return NULL;
}

void insert(HashTable* table, const char* key, int value) {
}

int get(HashTable* table, const char* key, int* success) {
    return 0;
}

void delete_key(HashTable* table, const char* key) {
}

int contains(HashTable* table, const char* key) {
    return 0;
}

size_t size(HashTable* table) {
    return 0;
}

void destroy_table(HashTable* table) {
}

void resize_table(HashTable* table, size_t new_capacity) {
    // BONUS implementation
}
