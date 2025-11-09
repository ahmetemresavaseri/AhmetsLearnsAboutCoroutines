#ifndef RECURSION_H
#define RECURSION_H

int factorial(int n);
int fibonacci(int n);
int power(int base, int exp);
int sum_digits(int n);
int is_palindrome_recursive(const char* str, int start, int end);
int binary_search(int* arr, int left, int right, int target);
void tower_of_hanoi(int n, char from, char to, char aux);
void permute(char* str, int left, int right);

#endif
