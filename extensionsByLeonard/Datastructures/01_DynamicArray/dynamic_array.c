#include "dynamic_array.h"
#include <stdlib.h>
#include <string.h>

// TODO: Implement all functions from dynamic_array.h here

DynamicArray* create_array(size_t initial_capacity, size_t element_size) {
    DynamicArray *newArray = malloc(sizeof(DynamicArray));
    newArray->capacity = initial_capacity;
    newArray->element_size = element_size;
    newArray->size = 0;
    newArray->data = malloc(initial_capacity * element_size);
    return newArray;
}

void push(DynamicArray* arr, const void* value) {
    //check first if have capacity
    if (capacity(arr) <= size(arr)) {
        arr->capacity *= 2;
        arr->data = realloc(arr,size(arr) * element_size(arr)); 
    }
    memcpy((char*)(arr->data + size(arr) * element_size(arr)), (char*) value, element_size(arr));
    arr->size++;
}

int pop(DynamicArray* arr, void* out_value) {
    if(size(arr) == 0) {
        return 0;
    }
    memcpy((char*)out_value, (char*)(arr->data + size(arr)),element_size(arr));
    *((size_t*)(arr->data + size(arr))) = 0;
    arr->size--;
    return 1;
}

int get(DynamicArray* arr, size_t index, void* out_value) {
    return 0;
}

void* get_ptr(DynamicArray* arr, size_t index) {
    void *ptr = malloc(sizeof(void *));
    ptr = arr + index;
    return ptr;
}

size_t size(DynamicArray* arr) {
    return arr->size;
}

size_t capacity(DynamicArray* arr) {
    return arr->capacity;
}

void destroy_array(DynamicArray* arr, ElementDestructor destructor) {
    free(arr);
    return;
}

size_t element_size(DynamicArray* arr) {
    return arr->element_size;
}
