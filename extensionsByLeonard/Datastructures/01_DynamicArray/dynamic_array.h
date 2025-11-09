#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H

#include <stddef.h>

typedef struct {
    int* data;
    size_t size;
    size_t capacity;
} DynamicArray;

// TODO: Implement these functions in dynamic_array.c
DynamicArray* create_array(size_t initial_capacity);
void push(DynamicArray* arr, int value);
int pop(DynamicArray* arr, int* success);
int get(DynamicArray* arr, size_t index, int* success);
size_t size(DynamicArray* arr);
size_t capacity(DynamicArray* arr);
void destroy_array(DynamicArray* arr);

#endif // DYNAMIC_ARRAY_H
