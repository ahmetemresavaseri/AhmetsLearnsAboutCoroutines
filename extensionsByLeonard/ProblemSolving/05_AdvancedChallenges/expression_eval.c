#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

// TODO: Implement expression evaluator using two stacks

// Simple stack for integers
typedef struct {
    int* data;
    int top;
    int capacity;
} IntStack;

// Simple stack for operators
typedef struct {
    char* data;
    int top;
    int capacity;
} CharStack;

// TODO: Implement stack operations

int precedence(char op) {
    // TODO: Return operator precedence
    return 0;
}

int apply_op(int a, int b, char op) {
    // TODO: Apply operator to operands
    return 0;
}

int evaluate(const char* expr) {
    // TODO: Evaluate expression using two stacks
    // Handle: +, -, *, /, ()
    return 0;
}

// Test function
int main() {
    printf("3 + 5 = %d\n", evaluate("3 + 5"));
    printf("3 + 5 * 2 = %d\n", evaluate("3 + 5 * 2"));
    printf("(3 + 5) * 2 = %d\n", evaluate("(3 + 5) * 2"));
    printf("10 - 2 * 3 = %d\n", evaluate("10 - 2 * 3"));

    return 0;
}
