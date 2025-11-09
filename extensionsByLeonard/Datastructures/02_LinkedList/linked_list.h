#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include <stddef.h>

typedef struct Node {
    int data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
    Node* tail;
    size_t length;
} LinkedList;

// TODO: Implement these functions in linked_list.c
LinkedList* create_list();
void insert_front(LinkedList* list, int value);
void insert_back(LinkedList* list, int value);
void insert_at(LinkedList* list, size_t index, int value);
int delete_front(LinkedList* list, int* success);
int delete_back(LinkedList* list, int* success);
int find(LinkedList* list, int value);
size_t length(LinkedList* list);
void reverse(LinkedList* list);
void destroy_list(LinkedList* list);

#endif // LINKED_LIST_H
