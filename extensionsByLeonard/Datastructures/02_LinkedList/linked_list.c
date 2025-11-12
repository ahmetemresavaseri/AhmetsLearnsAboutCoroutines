#include "linked_list.h"
#include <stdlib.h>

// TODO: Implement all functions from linked_list.h here

LinkedList* create_list() {
    LinkedList *newList = malloc(sizeof(LinkedList));
    return newList;
}

void insert_front(LinkedList* list, int value) {
    // Your implementation here
    Node *newHead = malloc(sizeof(Node));
    newHead->data = value;
    newHead->next = list->head;
    list->head    = newHead;
    list->length++;
}

void insert_back(LinkedList* list, int value) {
    // Your implementation here
    Node *newTail = malloc(sizeof(Node));
    if()
    
}

void insert_at(LinkedList* list, size_t index, int value) {
    // Your implementation here
}

int delete_front(LinkedList* list, int* success) {
    // Your implementation here
    return 0;
}

int delete_back(LinkedList* list, int* success) {
    // Your implementation here
    return 0;
}

int find(LinkedList* list, int value) {
    // Your implementation here
    return 0;
}

size_t length(LinkedList* list) {
    // Your implementation here
    return 0;
}

void reverse(LinkedList* list) {
    // Your implementation here
}

void destroy_list(LinkedList* list) {
    // Your implementation here
}
