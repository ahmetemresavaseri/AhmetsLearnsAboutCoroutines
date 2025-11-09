#include "array_problems.h"
#include <stdio.h>
#include <string.h>

static int tests_passed = 0;
static int tests_failed = 0;

#define ASSERT_ARRAY_EQ(arr1, arr2, size) \
    do { \
        int match = 1; \
        for (int i = 0; i < size; i++) { \
            if (arr1[i] != arr2[i]) { match = 0; break; } \
        } \
        if (match) { printf("  ✓ PASS\n"); tests_passed++; } \
        else { printf("  ✗ FAIL\n"); tests_failed++; } \
    } while(0)

#define ASSERT_EQ(actual, expected) \
    do { \
        if ((actual) == (expected)) { printf("  ✓ PASS\n"); tests_passed++; } \
        else { printf("  ✗ FAIL: got %d, expected %d\n", actual, expected); tests_failed++; } \
    } while(0)

void test_reverse() {
    printf("\nTest: Reverse Array\n");
    int arr[] = {1, 2, 3, 4, 5};
    int expected[] = {5, 4, 3, 2, 1};
    reverse_array(arr, 5);
    ASSERT_ARRAY_EQ(arr, expected, 5);
}

void test_find_max() {
    printf("\nTest: Find Max\n");
    int arr[] = {3, 7, 2, 9, 1};
    ASSERT_EQ(find_max(arr, 5), 9);
}

void test_second_largest() {
    printf("\nTest: Second Largest\n");
    int arr[] = {3, 1, 4, 4, 2};
    ASSERT_EQ(second_largest(arr, 5), 3);
}

void test_remove_duplicates() {
    printf("\nTest: Remove Duplicates\n");
    int arr[] = {1, 1, 2, 2, 3, 4, 4};
    int new_size = remove_duplicates(arr, 7);
    int expected[] = {1, 2, 3, 4};
    ASSERT_EQ(new_size, 4);
    ASSERT_ARRAY_EQ(arr, expected, new_size);
}

void test_rotate() {
    printf("\nTest: Rotate Left\n");
    int arr[] = {1, 2, 3, 4, 5};
    int expected[] = {3, 4, 5, 1, 2};
    rotate_left(arr, 5, 2);
    ASSERT_ARRAY_EQ(arr, expected, 5);
}

void test_two_sum() {
    printf("\nTest: Two Sum\n");
    int arr[] = {2, 7, 11, 15};
    int result_size;
    int* result = two_sum(arr, 4, 9, &result_size);
    if (result && result_size == 2) {
        ASSERT_EQ((arr[result[0]] + arr[result[1]]), 9);
        free(result);
    } else {
        printf("  ✗ FAIL\n");
        tests_failed++;
    }
}

void test_merge() {
    printf("\nTest: Merge Sorted Arrays\n");
    int arr1[] = {1, 3, 5};
    int arr2[] = {2, 4, 6};
    int result[6];
    int expected[] = {1, 2, 3, 4, 5, 6};
    merge_sorted(arr1, 3, arr2, 3, result);
    ASSERT_ARRAY_EQ(result, expected, 6);
}

int main() {
    printf("========================================\n");
    printf("  Array Problems Test Suite\n");
    printf("========================================\n");

    test_reverse();
    test_find_max();
    test_second_largest();
    test_remove_duplicates();
    test_rotate();
    test_two_sum();
    test_merge();

    printf("\n========================================\n");
    printf("  Results: %d passed, %d failed\n", tests_passed, tests_failed);
    printf("========================================\n");

    return tests_failed > 0 ? 1 : 0;
}
