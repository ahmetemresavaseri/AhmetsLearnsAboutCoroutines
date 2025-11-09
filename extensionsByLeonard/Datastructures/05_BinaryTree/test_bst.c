#include "bst.h"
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

void test_insert_and_search() {
    TEST("Insert and search");
    BST* tree = create_bst();

    insert(tree, 50);
    insert(tree, 30);
    insert(tree, 70);
    insert(tree, 20);
    insert(tree, 40);

    ASSERT_TRUE(search(tree, 50));
    ASSERT_TRUE(search(tree, 30));
    ASSERT_TRUE(search(tree, 70));
    ASSERT_TRUE(!search(tree, 100));

    destroy_bst(tree);
}

void test_min_max() {
    TEST("Find min and max");
    BST* tree = create_bst();
    int success;

    insert(tree, 50);
    insert(tree, 30);
    insert(tree, 70);
    insert(tree, 20);
    insert(tree, 80);

    ASSERT_EQ(find_min(tree, &success), 20);
    ASSERT_EQ(find_max(tree, &success), 80);

    destroy_bst(tree);
}

void test_inorder_traversal() {
    TEST("Inorder traversal (should be sorted)");
    BST* tree = create_bst();

    insert(tree, 50);
    insert(tree, 30);
    insert(tree, 70);
    insert(tree, 20);
    insert(tree, 40);
    insert(tree, 60);
    insert(tree, 80);

    int arr[10];
    int index = 0;
    inorder_traversal(tree, arr, &index);

    int expected[] = {20, 30, 40, 50, 60, 70, 80};
    ASSERT_TRUE(memcmp(arr, expected, 7 * sizeof(int)) == 0);

    destroy_bst(tree);
}

void test_height() {
    TEST("Tree height");
    BST* tree = create_bst();

    insert(tree, 50);
    insert(tree, 30);
    insert(tree, 70);
    insert(tree, 20);

    int h = height(tree);
    ASSERT_EQ(h, 3);  // Height depends on your definition (edges vs nodes)

    destroy_bst(tree);
}

void test_deletion() {
    TEST("Node deletion");
    BST* tree = create_bst();

    insert(tree, 50);
    insert(tree, 30);
    insert(tree, 70);
    insert(tree, 20);
    insert(tree, 40);

    delete_node(tree, 30);
    ASSERT_TRUE(!search(tree, 30));
    ASSERT_TRUE(search(tree, 50));

    destroy_bst(tree);
}

void test_custom() {
    TEST("Custom test");
    printf("  (No custom tests)\n");
}

int main() {
    printf("========================================\n");
    printf("  Binary Search Tree Test Suite\n");
    printf("========================================\n");

    test_insert_and_search();
    test_min_max();
    test_inorder_traversal();
    test_height();
    test_deletion();
    test_custom();

    printf("\n========================================\n");
    printf("  Results: %d passed, %d failed\n", tests_passed, tests_failed);
    printf("========================================\n");

    return tests_failed > 0 ? 1 : 0;
}
