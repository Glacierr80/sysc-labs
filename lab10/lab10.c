#include <stdlib.h>
#include <string.h>
#include "lab10.h"
#include <assert.h>

/* Replace these lines with your information */
const char* author = "Gabriel Giobbe";
const char* student_number = "101342039";

/*
 * Exercise 1
 *
 * Dynamically allocate memory for one Product.
 * Copy name into the product's name field using strcpy().
 * Store price in the product's price field.
 * Return a pointer to the allocated Product.
 * Terminate the application if allocation fails.
 */
Product* create_product(char name[], double price)
{
    Product *new_product = malloc(sizeof(Product));
    assert(new_product != NULL);

    strcpy(new_product->name, name);
    new_product->price = price;

    return new_product;
}

/*
 * Exercise 2
 *
 * Apply a discount to the product price.
 * Formula:
 * new price = old price - (old price * percent / 100)
 */
void apply_discount(Product* p, double percent)
{
    if (p == NULL) {
        return;
    }

    p->price = p->price - (p->price * percent / 100);
}

/*
 * Exercise 3
 *
 * Calculate the tax and final price using output parameters.
 * tax = 13% of product price
 * final_price = product price + tax
 */
void product_summary(Product* p, double* tax, double* final_price)
{
    *tax = (p->price / 100) * 13;
    *final_price = p->price + *tax;
}

/*
 ******* DON'T MODIFY *******
 *
 * Free the dynamically allocated Product and set the caller's pointer to NULL.
 * The function should safely handle:
 * free_product(NULL);
 * and
 * Product* p = NULL;
 * free_product(&p);
 */
void free_product(Product** p)
{
    if (p != NULL && *p != NULL){
        free(*p);
        *p = NULL;
    }
}
