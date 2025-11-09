#include "recursion.h"
#include <stdio.h>
#include <string.h>

static int tests_passed = 0;
static int tests_failed = 0;

#define ASSERT_EQ(actual, expected) \
    do { \
        if ((actual) == (expected)) { printf("  ✓ PASS\n"); tests_passed++; } \
        else { printf("  ✗ FAIL: got %d, expected %d\n", actual, expected); tests_failed++; } \
    } while(0)

void test_factorial() {
    printf("\nTest: Factorial\n");
    ASSERT_EQ(factorial(0), 1);
    ASSERT_EQ(factorial(1), 1);
    ASSERT_EQ(factorial(5), 120);
    ASSERT_EQ(factorial(10), 3628800);
}

void test_fibonacci() {
    printf("\nTest: Fibonacci\n");
    ASSERT_EQ(fibonacci(0), 0);
    ASSERT_EQ(fibonacci(1), 1);
    ASSERT_EQ(fibonacci(5), 5);
    ASSERT_EQ(fibonacci(10), 55);
}

void test_power() {
    printf("\nTest: Power\n");
    ASSERT_EQ(power(2, 0), 1);
    ASSERT_EQ(power(2, 5), 32);
    ASSERT_EQ(power(3, 4), 81);
    ASSERT_EQ(power(10, 3), 1000);
}

void test_sum_digits() {
    printf("\nTest: Sum of Digits\n");
    ASSERT_EQ(sum_digits(0), 0);
    ASSERT_EQ(sum_digits(123), 6);
    ASSERT_EQ(sum_digits(9876), 30);
}

void test_palindrome() {
    printf("\nTest: Palindrome (Recursive)\n");
    ASSERT_EQ(is_palindrome_recursive("racecar", 0, 6), 1);
    ASSERT_EQ(is_palindrome_recursive("hello", 0, 4), 0);
    ASSERT_EQ(is_palindrome_recursive("a", 0, 0), 1);
}

void test_binary_search() {
    printf("\nTest: Binary Search (Recursive)\n");
    int arr[] = {1, 3, 5, 7, 9, 11, 13};
    ASSERT_EQ(binary_search(arr, 0, 6, 7), 3);
    ASSERT_EQ(binary_search(arr, 0, 6, 1), 0);
    ASSERT_EQ(binary_search(arr, 0, 6, 13), 6);
    ASSERT_EQ(binary_search(arr, 0, 6, 8), -1);
}

void test_tower_of_hanoi() {
    printf("\nTest: Tower of Hanoi\n");
    printf("  Solving for 3 disks:\n");
    tower_of_hanoi(3, 'A', 'C', 'B');
    printf("  (Manual verification required)\n");
}

void test_permutations() {
    printf("\nTest: Permutations\n");
    char str[] = "ABC";
    printf("  Permutations of 'ABC':\n");
    permute(str, 0, 2);
    printf("  (Manual verification required - should see 6 permutations)\n");
}

int main() {
    printf("========================================\n");
    printf("  Recursion Test Suite\n");
    printf("========================================\n");

    test_factorial();
    test_fibonacci();
    test_power();
    test_sum_digits();
    test_palindrome();
    test_binary_search();
    test_tower_of_hanoi();
    test_permutations();

    printf("\n========================================\n");
    printf("  Results: %d passed, %d failed\n", tests_passed, tests_failed);
    printf("========================================\n");

    return tests_failed > 0 ? 1 : 0;
}
