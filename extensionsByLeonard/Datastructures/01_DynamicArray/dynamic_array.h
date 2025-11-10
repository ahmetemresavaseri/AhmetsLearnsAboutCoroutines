#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H

#include <stddef.h>

typedef struct {
    void* data;           // Generic pointer to hold any data type
    size_t size;          // Current number of elements
    size_t capacity;      // Maximum number of elements before resize
    size_t element_size;  // Size of each element in bytes
} DynamicArray;

// Function pointer type for custom element cleanup (can be NULL if not needed)
typedef void (*ElementDestructor)(void* element);

// TODO: Implement these functions in dynamic_array.c

// Create a new dynamic array
// element_size: size in bytes of each element (e.g., sizeof(int), sizeof(struct MyStruct))
DynamicArray* create_array(size_t initial_capacity, size_t element_size);

// Add element to the end of the array
// value: pointer to the element to add (will be copied)
void push(DynamicArray* arr, const void* value);

// Remove and copy the last element into the provided buffer
// out_value: pointer to buffer where the popped value will be copied
// Returns: 1 if successful, 0 if array is empty
int pop(DynamicArray* arr, void* out_value);

// Get element at index by copying it into the provided buffer
// index: index of element to retrieve
// out_value: pointer to buffer where the value will be copied
// Returns: 1 if successful, 0 if index out of bounds
int get(DynamicArray* arr, size_t index, void* out_value);

// Get pointer to element at index (for direct access without copying)
// Returns: pointer to element, or NULL if index out of bounds
void* get_ptr(DynamicArray* arr, size_t index);

// Return current number of elements
size_t size(DynamicArray* arr);

// Return current capacity
size_t capacity(DynamicArray* arr);

// Free all allocated memory
// destructor: optional function to call on each element before freeing (can be NULL)
void destroy_array(DynamicArray* arr, ElementDestructor destructor);

size_t element_size(DynamicArray* arr);

#endif // DYNAMIC_ARRAY_H
