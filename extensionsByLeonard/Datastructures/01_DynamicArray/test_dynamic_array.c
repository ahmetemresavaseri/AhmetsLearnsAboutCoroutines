#include "dynamic_array.h"
#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <string.h>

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

// Example struct to test with non-primitive types
typedef struct {
    int id;
    char name[32];
} Person;

void test_create_and_destroy() {
    TEST("Create and destroy array");
    DynamicArray* arr = create_array(5, sizeof(int));
    ASSERT_TRUE(arr != NULL);
    ASSERT_EQ(size(arr), 0);
    ASSERT_EQ(capacity(arr), 5);
    destroy_array(arr, NULL);
}

void test_push_and_size() {
    TEST("Push elements and check size");
    DynamicArray* arr = create_array(2, sizeof(int));
    printf("created struct\n");
    int val1 = 10, val2 = 20, val3 = 30;
    push(arr, &val1);
    ASSERT_EQ(size(arr), 1);

    push(arr, &val2);
    ASSERT_EQ(size(arr), 2);

    push(arr, &val3);
    ASSERT_EQ(size(arr), 3);

    destroy_array(arr, NULL);
}

void test_get() {
    TEST("Get elements by index");
    DynamicArray* arr = create_array(5, sizeof(int));
    int success;

    int v1 = 100, v2 = 200, v3 = 300;
    push(arr, &v1);
    push(arr, &v2);
    push(arr, &v3);

    int val;
    success = get(arr, 0, &val);
    ASSERT_TRUE(success);
    ASSERT_EQ(val, 100);

    success = get(arr, 1, &val);
    ASSERT_TRUE(success);
    ASSERT_EQ(val, 200);

    success = get(arr, 2, &val);
    ASSERT_TRUE(success);
    ASSERT_EQ(val, 300);

    // Test out of bounds
    success = get(arr, 10, &val);
    ASSERT_TRUE(!success);

    destroy_array(arr, NULL);
}

void test_pop() {
    TEST("Pop elements");
    DynamicArray* arr = create_array(3, sizeof(int));
    int success;

    int v1 = 1, v2 = 2, v3 = 3;
    push(arr, &v1);
    push(arr, &v2);
    push(arr, &v3);

    int val;
    success = pop(arr, &val);
    ASSERT_TRUE(success);
    ASSERT_EQ(val, 3);
    ASSERT_EQ(size(arr), 2);

    success = pop(arr, &val);
    ASSERT_TRUE(success);
    ASSERT_EQ(val, 2);
    ASSERT_EQ(size(arr), 1);

    success = pop(arr, &val);
    ASSERT_TRUE(success);
    ASSERT_EQ(val, 1);
    ASSERT_EQ(size(arr), 0);

    // Pop from empty array
    success = pop(arr, &val);
    ASSERT_TRUE(!success);

    destroy_array(arr, NULL);
}

void test_auto_resize() {
    TEST("Automatic resizing");
    DynamicArray* arr = create_array(2, sizeof(int));

    ASSERT_EQ(capacity(arr), 2);

    int v1 = 1, v2 = 2, v3 = 3;
    push(arr, &v1);
    push(arr, &v2);
    ASSERT_EQ(capacity(arr), 2);

    // This should trigger resize
    push(arr, &v3);
    ASSERT_TRUE(capacity(arr) >= 3);
    ASSERT_EQ(size(arr), 3);

    // Verify all elements are still accessible
    int val;
    get(arr, 0, &val);
    ASSERT_EQ(val, 1);
    get(arr, 1, &val);
    ASSERT_EQ(val, 2);
    get(arr, 2, &val);
    ASSERT_EQ(val, 3);

    destroy_array(arr, NULL);
}

void test_large_sequence() {
    TEST("Large sequence of operations");
    DynamicArray* arr = create_array(1, sizeof(int));

    // Push 100 elements
    for (int i = 0; i < 100; i++) {
        int val = i * 10;
        push(arr, &val);
    }

    ASSERT_EQ(size(arr), 100);

    // Verify some values
    int val;
    get(arr, 0, &val);
    ASSERT_EQ(val, 0);
    get(arr, 50, &val);
    ASSERT_EQ(val, 500);
    get(arr, 99, &val);
    ASSERT_EQ(val, 990);

    destroy_array(arr, NULL);
}

// Add your own tests here!
void test_custom() {
    TEST("Custom test - Using struct types");

    // Test with Person struct to demonstrate generic usage
    DynamicArray* people = create_array(2, sizeof(Person));

    Person p1 = {1, "Alice"};
    Person p2 = {2, "Bob"};
    Person p3 = {3, "Charlie"};

    push(people, &p1);
    push(people, &p2);
    push(people, &p3);

    ASSERT_EQ(size(people), 3);

    Person retrieved;
    get(people, 1, &retrieved);
    ASSERT_EQ(retrieved.id, 2);

    destroy_array(people, NULL);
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
