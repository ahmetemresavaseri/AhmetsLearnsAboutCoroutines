#ifndef QUEUE_H
#define QUEUE_H

#include <stddef.h>

typedef struct Queue Queue;

Queue* create_queue();
void enqueue(Queue* queue, int value);
int dequeue(Queue* queue, int* success);
int front(Queue* queue, int* success);
int is_empty(Queue* queue);
size_t size(Queue* queue);
void destroy_queue(Queue* queue);

#endif
