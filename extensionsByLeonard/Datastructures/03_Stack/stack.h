#ifndef STACK_H
#define STACK_H

#include <stddef.h>

// You can choose your implementation approach
// Option 1: Array-based
// Option 2: Linked-list-based

typedef struct Stack Stack;  // Opaque type - define in stack.c

// TODO: Implement these functions in stack.c
Stack* create_stack();
void push(Stack* stack, int value);
int pop(Stack* stack, int* success);
int peek(Stack* stack, int* success);
int is_empty(Stack* stack);
size_t size(Stack* stack);
void destroy_stack(Stack* stack);

// BONUS: Implement this challenge
int is_balanced(const char* expression);

#endif // STACK_H
