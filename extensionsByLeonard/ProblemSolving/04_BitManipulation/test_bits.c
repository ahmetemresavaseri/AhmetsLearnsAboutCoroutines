#include "bits.h"
#include <stdio.h>

static int tests_passed = 0;
static int tests_failed = 0;

#define ASSERT_EQ(actual, expected) \
    do { \
        if ((actual) == (expected)) { printf("  ✓ PASS\n"); tests_passed++; } \
        else { printf("  ✗ FAIL: got %d, expected %d\n", actual, expected); tests_failed++; } \
    } while(0)

void test_check_bit() {
    printf("\nTest: Check Bit\n");
    ASSERT_EQ(is_bit_set(5, 0), 1);  // 101
    ASSERT_EQ(is_bit_set(5, 1), 0);
    ASSERT_EQ(is_bit_set(5, 2), 1);
}

void test_set_bit() {
    printf("\nTest: Set Bit\n");
    ASSERT_EQ(set_bit(5, 1), 7);  // 101 -> 111
    ASSERT_EQ(set_bit(0, 3), 8);  // 0000 -> 1000
}

void test_clear_bit() {
    printf("\nTest: Clear Bit\n");
    ASSERT_EQ(clear_bit(7, 1), 5);  // 111 -> 101
    ASSERT_EQ(clear_bit(5, 0), 4);  // 101 -> 100
}

void test_toggle_bit() {
    printf("\nTest: Toggle Bit\n");
    ASSERT_EQ(toggle_bit(5, 1), 7);  // 101 -> 111
    ASSERT_EQ(toggle_bit(7, 1), 5);  // 111 -> 101
}

void test_count_bits() {
    printf("\nTest: Count Set Bits\n");
    ASSERT_EQ(count_set_bits(0), 0);
    ASSERT_EQ(count_set_bits(7), 3);   // 111
    ASSERT_EQ(count_set_bits(13), 3);  // 1101
    ASSERT_EQ(count_set_bits(15), 4);  // 1111
}

void test_power_of_two() {
    printf("\nTest: Is Power of Two\n");
    ASSERT_EQ(is_power_of_two(1), 1);
    ASSERT_EQ(is_power_of_two(2), 1);
    ASSERT_EQ(is_power_of_two(4), 1);
    ASSERT_EQ(is_power_of_two(16), 1);
    ASSERT_EQ(is_power_of_two(3), 0);
    ASSERT_EQ(is_power_of_two(6), 0);
}

void test_swap() {
    printf("\nTest: Swap Without Temp\n");
    int a = 5, b = 10;
    swap_bits(&a, &b);
    ASSERT_EQ(a, 10);
    ASSERT_EQ(b, 5);
}

void test_reverse_bits() {
    printf("\nTest: Reverse Bits\n");
    // This is tricky to verify - test a simple case
    unsigned int n = 1;  // 00000001
    unsigned int reversed = reverse_bits(n);
    ASSERT_EQ(reversed, 0x80000000);  // 10000000...
}

void test_find_single() {
    printf("\nTest: Find Single Number\n");
    int arr1[] = {1, 2, 3, 2, 1};
    ASSERT_EQ(find_single(arr1, 5), 3);

    int arr2[] = {4, 1, 2, 1, 2};
    ASSERT_EQ(find_single(arr2, 5), 4);
}

void test_parity() {
    printf("\nTest: Parity\n");
    ASSERT_EQ(parity(7), 1);   // 111 - 3 bits (odd)
    ASSERT_EQ(parity(5), 0);   // 101 - 2 bits (even)
    ASSERT_EQ(parity(15), 0);  // 1111 - 4 bits (even)
}

int main() {
    printf("========================================\n");
    printf("  Bit Manipulation Test Suite\n");
    printf("========================================\n");

    test_check_bit();
    test_set_bit();
    test_clear_bit();
    test_toggle_bit();
    test_count_bits();
    test_power_of_two();
    test_swap();
    test_reverse_bits();
    test_find_single();
    test_parity();

    printf("\n========================================\n");
    printf("  Results: %d passed, %d failed\n", tests_passed, tests_failed);
    printf("========================================\n");

    return tests_failed > 0 ? 1 : 0;
}
