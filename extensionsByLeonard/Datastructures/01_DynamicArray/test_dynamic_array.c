#include "dynamic_array.h"
#include <stdio.h>
#include <assert.h>

// Test result tracking
static int tests_passed = 0;
static int tests_failed = 0;

#define TEST(name) printf("\nTesting: %s\n", name)
#define ASSERT_EQ(actual, expected) \
    do { \
        if ((actual) == (expected)) { \
            printf("  ✓ PASS: %s == %s\n", #actual, #expected); \
            tests_passed++; \
        } else { \
            printf("  ✗ FAIL: %s (got %d, expected %d)\n", #actual, (int)(actual), (int)(expected)); \
            tests_failed++; \
        } \
    } while(0)

#define ASSERT_TRUE(condition) \
    do { \
        if (condition) { \
            printf("  ✓ PASS: %s\n", #condition); \
            tests_passed++; \
        } else { \
            printf("  ✗ FAIL: %s\n", #condition); \
            tests_failed++; \
        } \
    } while(0)

void test_create_and_destroy() {
    TEST("Create and destroy array");
    DynamicArray* arr = create_array(5);
    ASSERT_TRUE(arr != NULL);
    ASSERT_EQ(size(arr), 0);
    ASSERT_EQ(capacity(arr), 5);
    destroy_array(arr);
}

void test_push_and_size() {
    TEST("Push elements and check size");
    DynamicArray* arr = create_array(2);

    push(arr, 10);
    ASSERT_EQ(size(arr), 1);

    push(arr, 20);
    ASSERT_EQ(size(arr), 2);

    push(arr, 30);
    ASSERT_EQ(size(arr), 3);

    destroy_array(arr);
}

void test_get() {
    TEST("Get elements by index");
    DynamicArray* arr = create_array(5);
    int success;

    push(arr, 100);
    push(arr, 200);
    push(arr, 300);

    int val = get(arr, 0, &success);
    ASSERT_TRUE(success);
    ASSERT_EQ(val, 100);

    val = get(arr, 1, &success);
    ASSERT_TRUE(success);
    ASSERT_EQ(val, 200);

    val = get(arr, 2, &success);
    ASSERT_TRUE(success);
    ASSERT_EQ(val, 300);

    // Test out of bounds
    val = get(arr, 10, &success);
    ASSERT_TRUE(!success);

    destroy_array(arr);
}

void test_pop() {
    TEST("Pop elements");
    DynamicArray* arr = create_array(3);
    int success;

    push(arr, 1);
    push(arr, 2);
    push(arr, 3);

    int val = pop(arr, &success);
    ASSERT_TRUE(success);
    ASSERT_EQ(val, 3);
    ASSERT_EQ(size(arr), 2);

    val = pop(arr, &success);
    ASSERT_TRUE(success);
    ASSERT_EQ(val, 2);
    ASSERT_EQ(size(arr), 1);

    val = pop(arr, &success);
    ASSERT_TRUE(success);
    ASSERT_EQ(val, 1);
    ASSERT_EQ(size(arr), 0);

    // Pop from empty array
    val = pop(arr, &success);
    ASSERT_TRUE(!success);

    destroy_array(arr);
}

void test_auto_resize() {
    TEST("Automatic resizing");
    DynamicArray* arr = create_array(2);

    ASSERT_EQ(capacity(arr), 2);

    push(arr, 1);
    push(arr, 2);
    ASSERT_EQ(capacity(arr), 2);

    // This should trigger resize
    push(arr, 3);
    ASSERT_TRUE(capacity(arr) >= 3);
    ASSERT_EQ(size(arr), 3);

    // Verify all elements are still accessible
    int success;
    ASSERT_EQ(get(arr, 0, &success), 1);
    ASSERT_EQ(get(arr, 1, &success), 2);
    ASSERT_EQ(get(arr, 2, &success), 3);

    destroy_array(arr);
}

void test_large_sequence() {
    TEST("Large sequence of operations");
    DynamicArray* arr = create_array(1);

    // Push 100 elements
    for (int i = 0; i < 100; i++) {
        push(arr, i * 10);
    }

    ASSERT_EQ(size(arr), 100);

    // Verify some values
    int success;
    ASSERT_EQ(get(arr, 0, &success), 0);
    ASSERT_EQ(get(arr, 50, &success), 500);
    ASSERT_EQ(get(arr, 99, &success), 990);

    destroy_array(arr);
}

// Add your own tests here!
void test_custom() {
    TEST("Custom test - Add your own!");
    // Write your own test cases here
    printf("  (No custom tests implemented yet)\n");
}

int main() {
    printf("========================================\n");
    printf("  Dynamic Array Test Suite\n");
    printf("========================================\n");

    test_create_and_destroy();
    test_push_and_size();
    test_get();
    test_pop();
    test_auto_resize();
    test_large_sequence();
    test_custom();

    printf("\n========================================\n");
    printf("  Test Results\n");
    printf("========================================\n");
    printf("  Passed: %d\n", tests_passed);
    printf("  Failed: %d\n", tests_failed);
    printf("========================================\n");

    return tests_failed > 0 ? 1 : 0;
}
