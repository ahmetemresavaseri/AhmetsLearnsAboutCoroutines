#include "stack.h"
#include <stdio.h>
#include <string.h>

static int tests_passed = 0;
static int tests_failed = 0;

#define TEST(name) printf("\nTesting: %s\n", name)
#define ASSERT_EQ(actual, expected) \
    do { \
        if ((actual) == (expected)) { \
            printf("  ✓ PASS\n"); \
            tests_passed++; \
        } else { \
            printf("  ✗ FAIL: got %d, expected %d\n", (int)(actual), (int)(expected)); \
            tests_failed++; \
        } \
    } while(0)

#define ASSERT_TRUE(condition) \
    do { \
        if (condition) { \
            printf("  ✓ PASS\n"); \
            tests_passed++; \
        } else { \
            printf("  ✗ FAIL: %s\n", #condition); \
            tests_failed++; \
        } \
    } while(0)

void test_basic_operations() {
    TEST("Basic push/pop operations");
    Stack* s = create_stack();
    int success;

    push(s, 10);
    push(s, 20);
    push(s, 30);

    ASSERT_EQ(pop(s, &success), 30);
    ASSERT_EQ(pop(s, &success), 20);
    ASSERT_EQ(pop(s, &success), 10);

    destroy_stack(s);
}

void test_peek() {
    TEST("Peek operation");
    Stack* s = create_stack();
    int success;

    push(s, 42);
    ASSERT_EQ(peek(s, &success), 42);
    ASSERT_EQ(size(s), 1);  // Peek doesn't remove

    destroy_stack(s);
}

void test_empty() {
    TEST("Empty stack checks");
    Stack* s = create_stack();
    int success;

    ASSERT_TRUE(is_empty(s));
    push(s, 1);
    ASSERT_TRUE(!is_empty(s));
    pop(s, &success);
    ASSERT_TRUE(is_empty(s));

    destroy_stack(s);
}

void test_balanced_parentheses() {
    TEST("Balanced parentheses (BONUS)");

    ASSERT_TRUE(is_balanced("()"));
    ASSERT_TRUE(is_balanced("()()"));
    ASSERT_TRUE(is_balanced("(())"));
    ASSERT_TRUE(is_balanced("((()))"));
    ASSERT_TRUE(!is_balanced("("));
    ASSERT_TRUE(!is_balanced(")"));
    ASSERT_TRUE(!is_balanced("(()"));
    ASSERT_TRUE(!is_balanced("())"));
}

void test_custom() {
    TEST("Custom test - Add your own!");
    printf("  (No custom tests)\n");
}

int main() {
    printf("========================================\n");
    printf("  Stack Test Suite\n");
    printf("========================================\n");

    test_basic_operations();
    test_peek();
    test_empty();
    test_balanced_parentheses();
    test_custom();

    printf("\n========================================\n");
    printf("  Results: %d passed, %d failed\n", tests_passed, tests_failed);
    printf("========================================\n");

    return tests_failed > 0 ? 1 : 0;
}
