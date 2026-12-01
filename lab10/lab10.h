#ifndef PRODUCT_H
#define PRODUCT_H

typedef struct
{
    char name[50];
    double price;
} Product;

Product* create_product(char name[], double price);
void apply_discount(Product* p, double percent);
void product_summary(Product* p, double* tax, double* final_price);
void free_product(Product** p);

#endif
