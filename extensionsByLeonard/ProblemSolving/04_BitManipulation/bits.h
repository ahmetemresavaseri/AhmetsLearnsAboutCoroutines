#ifndef BITS_H
#define BITS_H

int is_bit_set(int num, int pos);
int set_bit(int num, int pos);
int clear_bit(int num, int pos);
int toggle_bit(int num, int pos);
int count_set_bits(unsigned int n);
int is_power_of_two(int n);
void swap_bits(int* a, int* b);
unsigned int reverse_bits(unsigned int n);
int find_single(int* arr, int size);
int parity(unsigned int n);

#endif
