#ifndef LAB12_H
#define LAB12_H

#include <stdbool.h>

typedef struct
{
    char name[50];
    double price;
} Product;

typedef struct node
{
    Product data;
    struct node* next;
} node_t;

typedef struct queue
{
    node_t* front;
    node_t* rear;
    int size;
} queue_t;

queue_t* alloc_queue(void);
void enqueue(queue_t* queue, char name[], double price);
_Bool front(queue_t* queue, Product* product);
_Bool dequeue(queue_t* queue, Product* product);

#endif
