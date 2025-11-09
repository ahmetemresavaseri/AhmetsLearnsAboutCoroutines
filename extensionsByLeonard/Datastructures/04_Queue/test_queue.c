#include "queue.h"
#include <stdio.h>

static int tests_passed = 0;
static int tests_failed = 0;

#define TEST(name) printf("\nTesting: %s\n", name)
#define ASSERT_EQ(actual, expected) \
    do { if ((actual) == (expected)) { printf("  ✓ PASS\n"); tests_passed++; } \
        else { printf("  ✗ FAIL: got %d, expected %d\n", (int)(actual), (int)(expected)); tests_failed++; } } while(0)

#define ASSERT_TRUE(cond) \
    do { if (cond) { printf("  ✓ PASS\n"); tests_passed++; } \
        else { printf("  ✗ FAIL: %s\n", #cond); tests_failed++; } } while(0)

void test_basic_operations() {
    TEST("Basic enqueue/dequeue");
    Queue* q = create_queue();
    int success;

    enqueue(q, 10);
    enqueue(q, 20);
    enqueue(q, 30);

    ASSERT_EQ(dequeue(q, &success), 10);
    ASSERT_EQ(dequeue(q, &success), 20);
    ASSERT_EQ(dequeue(q, &success), 30);

    destroy_queue(q);
}

void test_front() {
    TEST("Front operation");
    Queue* q = create_queue();
    int success;

    enqueue(q, 42);
    ASSERT_EQ(front(q, &success), 42);
    ASSERT_EQ(size(q), 1);

    destroy_queue(q);
}

void test_fifo_order() {
    TEST("FIFO ordering");
    Queue* q = create_queue();
    int success;

    for (int i = 1; i <= 5; i++) {
        enqueue(q, i * 10);
    }

    for (int i = 1; i <= 5; i++) {
        ASSERT_EQ(dequeue(q, &success), i * 10);
    }

    destroy_queue(q);
}

void test_empty() {
    TEST("Empty queue");
    Queue* q = create_queue();
    int success;

    ASSERT_TRUE(is_empty(q));
    enqueue(q, 1);
    ASSERT_TRUE(!is_empty(q));
    dequeue(q, &success);
    ASSERT_TRUE(is_empty(q));

    destroy_queue(q);
}

void test_custom() {
    TEST("Custom test");
    printf("  (No custom tests)\n");
}

int main() {
    printf("========================================\n");
    printf("  Queue Test Suite\n");
    printf("========================================\n");

    test_basic_operations();
    test_front();
    test_fifo_order();
    test_empty();
    test_custom();

    printf("\n========================================\n");
    printf("  Results: %d passed, %d failed\n", tests_passed, tests_failed);
    printf("========================================\n");

    return tests_failed > 0 ? 1 : 0;
}
