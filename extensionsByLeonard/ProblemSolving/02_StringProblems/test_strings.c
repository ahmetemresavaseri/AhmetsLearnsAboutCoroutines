#include "string_problems.h"
#include <stdio.h>
#include <string.h>

static int tests_passed = 0;
static int tests_failed = 0;

#define ASSERT_EQ(actual, expected) \
    do { \
        if ((actual) == (expected)) { printf("  ✓ PASS\n"); tests_passed++; } \
        else { printf("  ✗ FAIL: got %d, expected %d\n", actual, expected); tests_failed++; } \
    } while(0)

#define ASSERT_STR_EQ(s1, s2) \
    do { \
        if (strcmp(s1, s2) == 0) { printf("  ✓ PASS\n"); tests_passed++; } \
        else { printf("  ✗ FAIL: got '%s', expected '%s'\n", s1, s2); tests_failed++; } \
    } while(0)

#define ASSERT_CHAR_EQ(c1, c2) \
    do { \
        if ((c1) == (c2)) { printf("  ✓ PASS\n"); tests_passed++; } \
        else { printf("  ✗ FAIL: got '%c', expected '%c'\n", c1, c2); tests_failed++; } \
    } while(0)

void test_strlen() {
    printf("\nTest: String Length\n");
    ASSERT_EQ(my_strlen("hello"), 5);
    ASSERT_EQ(my_strlen(""), 0);
    ASSERT_EQ(my_strlen("C programming"), 13);
}

void test_strcpy() {
    printf("\nTest: String Copy\n");
    char dest[50];
    my_strcpy(dest, "hello");
    ASSERT_STR_EQ(dest, "hello");
}

void test_strcmp() {
    printf("\nTest: String Compare\n");
    ASSERT_EQ(my_strcmp("abc", "abc"), 0);
    ASSERT_EQ(my_strcmp("abc", "abd") < 0, 1);
    ASSERT_EQ(my_strcmp("abd", "abc") > 0, 1);
}

void test_palindrome() {
    printf("\nTest: Is Palindrome\n");
    ASSERT_EQ(is_palindrome("racecar"), 1);
    ASSERT_EQ(is_palindrome("A man a plan a canal Panama"), 1);
    ASSERT_EQ(is_palindrome("hello"), 0);
}

void test_reverse_words() {
    printf("\nTest: Reverse Words\n");
    char str[50] = "hello world";
    reverse_words(str);
    ASSERT_STR_EQ(str, "world hello");
}

void test_anagrams() {
    printf("\nTest: Anagram Check\n");
    ASSERT_EQ(are_anagrams("listen", "silent"), 1);
    ASSERT_EQ(are_anagrams("hello", "world"), 0);
    ASSERT_EQ(are_anagrams("triangle", "integral"), 1);
}

void test_first_non_repeating() {
    printf("\nTest: First Non-Repeating Character\n");
    ASSERT_CHAR_EQ(first_non_repeating("aabbcde"), 'c');
    ASSERT_CHAR_EQ(first_non_repeating("aabbcc"), '\0');
    ASSERT_CHAR_EQ(first_non_repeating("abcdef"), 'a');
}

int main() {
    printf("========================================\n");
    printf("  String Problems Test Suite\n");
    printf("========================================\n");

    test_strlen();
    test_strcpy();
    test_strcmp();
    test_palindrome();
    test_reverse_words();
    test_anagrams();
    test_first_non_repeating();

    printf("\n========================================\n");
    printf("  Results: %d passed, %d failed\n", tests_passed, tests_failed);
    printf("========================================\n");

    return tests_failed > 0 ? 1 : 0;
}
