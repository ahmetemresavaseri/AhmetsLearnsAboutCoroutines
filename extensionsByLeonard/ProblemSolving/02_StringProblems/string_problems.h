#ifndef STRING_PROBLEMS_H
#define STRING_PROBLEMS_H

int my_strlen(const char* str);
char* my_strcpy(char* dest, const char* src);
int my_strcmp(const char* s1, const char* s2);
int is_palindrome(const char* str);
void reverse_words(char* str);
int are_anagrams(const char* s1, const char* s2);
char first_non_repeating(const char* str);

#endif
