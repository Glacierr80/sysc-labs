#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "lab11.h"

/* Replace these lines with your information */
const char* author = "Gabriel Giobbe";
const char* student_number = "101342039";

/*
 * Exercise 1
 * Dynamically allocate one node, store the product name and price,
 * set next to NULL, and return the new node.
 */
node_t* create_product_node(char name[], double price)
{
    node_t *new_node = malloc(sizeof(node_t));
    assert(new_node != NULL);
    new_node->next = NULL;
    new_node->data.price = price;
    strcpy(new_node->data.name, name);

    return new_node;
}

/*
 * Exercise 2
 * Create a new product node and insert it at the beginning of the list.
 * Return the new head of the list.
 */
node_t* push_product(node_t* head, char name[], double price)
{
    node_t *new_node = create_product_node(name, price);
    assert(new_node != NULL);

    new_node->next = head;
    head = new_node;

    return head;
}

/*
 * Exercise 3
 * Traverse the linked list and return the number of nodes.
 */
int count_products(node_t* head)
{
    node_t *curr = head;
    int i = 0;
    while (curr != NULL) {
        i++;
        curr = curr->next;
    }
    return i;
}

