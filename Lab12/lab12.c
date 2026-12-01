#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include "lab12.h"

/* Replace these lines with your information */
const char* author = "Gabriel Giobbe";
const char* student_number = "101342039";

/*
 * Helper function.
 * Dynamically allocates one node, initializes the product data,
 * sets next to NULL, and returns the new node.
 *
 * Do not modify this function.
 */
node_t* create_product_node(char name[], double price)
{
    node_t* newnode = malloc(sizeof(node_t));
    assert(newnode != NULL);

    strcpy(newnode->data.name, name);
    newnode->data.price = price;
    newnode->next = NULL;

    return newnode;
}

/*
 * Exercise 1
 * Dynamically allocate and initialize an empty queue.
 */
queue_t* alloc_queue(void)
{
    queue_t *new_queue = malloc(sizeof(queue_t));
    assert(new_queue != NULL);
    new_queue->front = NULL;
    new_queue->rear = NULL;
    new_queue->size = 0;

    return new_queue;
}

/*
 * Exercise 2
 * Add a new product node to the rear of the queue.
 */
void enqueue(queue_t* queue, char name[], double price)
{
    assert(queue != NULL);

    node_t *new_node = create_product_node(name, price);

    assert(new_node != NULL);
    if (queue->size > 0) {
        queue->rear->next = new_node;
        queue->rear = new_node;
    } else {
        queue->rear = new_node;
        queue->front = new_node;
    }
    queue->size++;

}

/*
 * Exercise 3
 * Copy the product at the front of the queue into the output parameter.
 * Do not remove the product from the queue.
 */
_Bool front(queue_t* queue, Product* product)
{
    if (queue->size > 0) {
        node_t *front = queue->front;
        strcpy(product->name, front->data.name);
        product->price = front->data.price;
        return true;
    }

    return false;
}

/*
 * Exercise 4
 * Remove the product at the front of the queue and copy it into
 * the output parameter.
 */
_Bool dequeue(queue_t* queue, Product* product)
{
    assert(queue != NULL);

    if (queue->size == 0) {
        return 0;
    }

    node_t *node = queue->front;
    if (queue->size > 1) {
        queue->front = queue->front->next;
        node->next = NULL;

        strcpy(product->name, node->data.name);
        product->price = node->data.price;

        free(node);
    } else if (queue->size == 1) {
        strcpy(product->name, node->data.name);
        product->price = node->data.price;

        free(node);
        queue->front = queue->rear = NULL;
    }

    queue->size--;
    return true;
}
