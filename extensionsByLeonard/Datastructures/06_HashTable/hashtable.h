#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <stddef.h>

typedef struct HashNode {
    char* key;
    int value;
    struct HashNode* next;
} HashNode;

typedef struct {
    HashNode** buckets;
    size_t capacity;
    size_t size;
} HashTable;

HashTable* create_table(size_t capacity);
void insert(HashTable* table, const char* key, int value);
int get(HashTable* table, const char* key, int* success);
void delete_key(HashTable* table, const char* key);
int contains(HashTable* table, const char* key);
size_t size(HashTable* table);
void destroy_table(HashTable* table);

// BONUS
void resize_table(HashTable* table, size_t new_capacity);

#endif
