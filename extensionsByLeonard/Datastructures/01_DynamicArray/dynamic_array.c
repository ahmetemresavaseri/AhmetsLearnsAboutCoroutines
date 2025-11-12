#include "dynamic_array.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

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
        arr->data = realloc(arr->data,size(arr) * element_size(arr)); 
    }
    memcpy((char*)(arr->data + size(arr) * element_size(arr)), (char*) value, element_size(arr));
    arr->size++;
}

int pop(DynamicArray* arr, void* out_value) {
    if(size(arr) <= 0) {
        return 0;
    }
    memcpy((char*)out_value, (char*)(arr->data + (size(arr)-1)*element_size(arr)),element_size(arr));
    arr->size--;
    return 1;
}

int get(DynamicArray* arr, size_t index, void* out_value) {
    //get the ptr and dereference but cast to char and use memcpy
    char* value = (char*)get_ptr(arr,index);
    if(value == NULL){
        return 0;
    }
    memcpy((char*) out_value, value,element_size(arr));
    return 1;
}

void* get_ptr(DynamicArray* arr, size_t index) {
    if(index > capacity(arr)){
        return NULL;
    }
    void *ptr = malloc(sizeof(void *));
    ptr = arr->data + index*element_size(arr);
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
