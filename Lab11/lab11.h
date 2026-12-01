#ifndef LAB11_H
#define LAB11_H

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

node_t* create_product_node(char name[], double price);
node_t* push_product(node_t* head, char name[], double price);
int count_products(node_t* head);

#endif
