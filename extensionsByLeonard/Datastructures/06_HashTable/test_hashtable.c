#include "hashtable.h"
#include <stdio.h>
#include <string.h>

static int tests_passed = 0;
static int tests_failed = 0;

#define TEST(name) printf("\nTesting: %s\n", name)
#define ASSERT_EQ(actual, expected) \
    do { if ((actual) == (expected)) { printf("  ✓ PASS\n"); tests_passed++; } \
        else { printf("  ✗ FAIL: got %d, expected %d\n", (int)(actual), (int)(expected)); tests_failed++; } } while(0)

#define ASSERT_TRUE(cond) \
    do { if (cond) { printf("  ✓ PASS\n"); tests_passed++; } \
        else { printf("  ✗ FAIL\n"); tests_failed++; } } while(0)

void test_basic_operations() {
    TEST("Basic insert and get");
    HashTable* table = create_table(10);
    int success;

    insert(table, "name", 100);
    insert(table, "age", 25);
    insert(table, "score", 95);

    ASSERT_EQ(get(table, "name", &success), 100);
    ASSERT_EQ(get(table, "age", &success), 25);
    ASSERT_EQ(get(table, "score", &success), 95);

    destroy_table(table);
}

void test_update() {
    TEST("Update existing key");
    HashTable* table = create_table(10);
    int success;

    insert(table, "counter", 1);
    insert(table, "counter", 2);
    insert(table, "counter", 3);

    ASSERT_EQ(get(table, "counter", &success), 3);

    destroy_table(table);
}

void test_delete() {
    TEST("Delete key");
    HashTable* table = create_table(10);
    int success;

    insert(table, "temp", 42);
    ASSERT_TRUE(contains(table, "temp"));

    delete_key(table, "temp");
    ASSERT_TRUE(!contains(table, "temp"));

    get(table, "temp", &success);
    ASSERT_TRUE(!success);

    destroy_table(table);
}

void test_collisions() {
    TEST("Handle collisions");
    HashTable* table = create_table(5);  // Small capacity to force collisions

    insert(table, "key1", 1);
    insert(table, "key2", 2);
    insert(table, "key3", 3);
    insert(table, "key4", 4);
    insert(table, "key5", 5);

    int success;
    ASSERT_EQ(get(table, "key1", &success), 1);
    ASSERT_EQ(get(table, "key2", &success), 2);
    ASSERT_EQ(get(table, "key3", &success), 3);
    ASSERT_EQ(get(table, "key4", &success), 4);
    ASSERT_EQ(get(table, "key5", &success), 5);

    destroy_table(table);
}

void test_many_items() {
    TEST("Insert many items");
    HashTable* table = create_table(10);

    char key[20];
    for (int i = 0; i < 50; i++) {
        sprintf(key, "key%d", i);
        insert(table, key, i * 10);
    }

    int success;
    ASSERT_EQ(get(table, "key0", &success), 0);
    ASSERT_EQ(get(table, "key25", &success), 250);
    ASSERT_EQ(get(table, "key49", &success), 490);

    destroy_table(table);
}

void test_custom() {
    TEST("Custom test");
    printf("  (No custom tests)\n");
}

int main() {
    printf("========================================\n");
    printf("  Hash Table Test Suite\n");
    printf("========================================\n");

    test_basic_operations();
    test_update();
    test_delete();
    test_collisions();
    test_many_items();
    test_custom();

    printf("\n========================================\n");
    printf("  Results: %d passed, %d failed\n", tests_passed, tests_failed);
    printf("========================================\n");

    return tests_failed > 0 ? 1 : 0;
}
