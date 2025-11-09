#include "linked_list.h"
#include <stdio.h>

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
    TEST("Create and destroy list");
    LinkedList* list = create_list();
    ASSERT_TRUE(list != NULL);
    ASSERT_EQ(length(list), 0);
    destroy_list(list);
}

void test_insert_front() {
    TEST("Insert at front");
    LinkedList* list = create_list();

    insert_front(list, 10);
    ASSERT_EQ(length(list), 1);

    insert_front(list, 20);
    ASSERT_EQ(length(list), 2);

    insert_front(list, 30);
    ASSERT_EQ(length(list), 3);

    // Order should be 30 -> 20 -> 10
    int success;
    ASSERT_EQ(delete_front(list, &success), 30);
    ASSERT_EQ(delete_front(list, &success), 20);
    ASSERT_EQ(delete_front(list, &success), 10);

    destroy_list(list);
}

void test_insert_back() {
    TEST("Insert at back");
    LinkedList* list = create_list();

    insert_back(list, 10);
    insert_back(list, 20);
    insert_back(list, 30);

    ASSERT_EQ(length(list), 3);

    // Order should be 10 -> 20 -> 30
    int success;
    ASSERT_EQ(delete_front(list, &success), 10);
    ASSERT_EQ(delete_front(list, &success), 20);
    ASSERT_EQ(delete_front(list, &success), 30);

    destroy_list(list);
}

void test_insert_at() {
    TEST("Insert at specific position");
    LinkedList* list = create_list();

    insert_at(list, 0, 10);  // 10
    insert_at(list, 1, 30);  // 10 -> 30
    insert_at(list, 1, 20);  // 10 -> 20 -> 30

    ASSERT_EQ(length(list), 3);

    int success;
    ASSERT_EQ(delete_front(list, &success), 10);
    ASSERT_EQ(delete_front(list, &success), 20);
    ASSERT_EQ(delete_front(list, &success), 30);

    destroy_list(list);
}

void test_delete_front() {
    TEST("Delete from front");
    LinkedList* list = create_list();
    int success;

    insert_back(list, 1);
    insert_back(list, 2);
    insert_back(list, 3);

    ASSERT_EQ(delete_front(list, &success), 1);
    ASSERT_TRUE(success);
    ASSERT_EQ(length(list), 2);

    ASSERT_EQ(delete_front(list, &success), 2);
    ASSERT_TRUE(success);
    ASSERT_EQ(length(list), 1);

    ASSERT_EQ(delete_front(list, &success), 3);
    ASSERT_TRUE(success);
    ASSERT_EQ(length(list), 0);

    // Delete from empty list
    delete_front(list, &success);
    ASSERT_TRUE(!success);

    destroy_list(list);
}

void test_delete_back() {
    TEST("Delete from back");
    LinkedList* list = create_list();
    int success;

    insert_back(list, 1);
    insert_back(list, 2);
    insert_back(list, 3);

    ASSERT_EQ(delete_back(list, &success), 3);
    ASSERT_TRUE(success);
    ASSERT_EQ(length(list), 2);

    ASSERT_EQ(delete_back(list, &success), 2);
    ASSERT_TRUE(success);
    ASSERT_EQ(length(list), 1);

    ASSERT_EQ(delete_back(list, &success), 1);
    ASSERT_TRUE(success);
    ASSERT_EQ(length(list), 0);

    destroy_list(list);
}

void test_find() {
    TEST("Find element");
    LinkedList* list = create_list();

    insert_back(list, 10);
    insert_back(list, 20);
    insert_back(list, 30);

    ASSERT_TRUE(find(list, 10));
    ASSERT_TRUE(find(list, 20));
    ASSERT_TRUE(find(list, 30));
    ASSERT_TRUE(!find(list, 40));

    destroy_list(list);
}

void test_reverse() {
    TEST("Reverse list");
    LinkedList* list = create_list();

    insert_back(list, 1);
    insert_back(list, 2);
    insert_back(list, 3);
    insert_back(list, 4);

    reverse(list);

    int success;
    ASSERT_EQ(delete_front(list, &success), 4);
    ASSERT_EQ(delete_front(list, &success), 3);
    ASSERT_EQ(delete_front(list, &success), 2);
    ASSERT_EQ(delete_front(list, &success), 1);

    destroy_list(list);
}

void test_edge_cases() {
    TEST("Edge cases");
    LinkedList* list = create_list();
    int success;

    // Reverse empty list
    reverse(list);
    ASSERT_EQ(length(list), 0);

    // Insert and reverse single element
    insert_back(list, 42);
    reverse(list);
    ASSERT_EQ(delete_front(list, &success), 42);

    destroy_list(list);
}

// Add your own tests here!
void test_custom() {
    TEST("Custom test - Add your own!");
    printf("  (No custom tests implemented yet)\n");
}

int main() {
    printf("========================================\n");
    printf("  Linked List Test Suite\n");
    printf("========================================\n");

    test_create_and_destroy();
    test_insert_front();
    test_insert_back();
    test_insert_at();
    test_delete_front();
    test_delete_back();
    test_find();
    test_reverse();
    test_edge_cases();
    test_custom();

    printf("\n========================================\n");
    printf("  Test Results\n");
    printf("========================================\n");
    printf("  Passed: %d\n", tests_passed);
    printf("  Failed: %d\n", tests_failed);
    printf("========================================\n");

    return tests_failed > 0 ? 1 : 0;
}
