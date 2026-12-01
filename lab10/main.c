#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "sput.h"
#include "lab10.h"

static void test_create_product_keyboard(void)
{
    Product* p = create_product("Keyboard", 49.99);

    sput_fail_unless(p != NULL, "create_product() returns non-NULL pointer");
    printf("Expected pointer: not NULL, actual pointer: %p\n", (void*)p);

    if (p != NULL)
    {
        sput_fail_unless(strcmp(p->name, "Keyboard") == 0, "product name is Keyboard");
        printf("Expected name: Keyboard, actual name: %s\n", p->name);

        sput_fail_unless(fabs(p->price - 49.99) < 0.001, "product price is 49.99");
        printf("Expected price: 49.99, actual price: %.2f\n", p->price);

        free(p);
    }
}

static void test_create_product_independent_memory(void)
{
    Product* first = create_product("Mouse", 19.99);
    Product* second = create_product("Monitor", 200.00);

    sput_fail_unless(first != NULL, "first product pointer is not NULL");
    printf("Expected first pointer: not NULL, actual pointer: %p\n", (void*)first);

    sput_fail_unless(second != NULL, "second product pointer is not NULL");
    printf("Expected second pointer: not NULL, actual pointer: %p\n", (void*)second);

    if (first != NULL && second != NULL)
    {
        sput_fail_unless(first != second, "two products use different memory addresses");
        printf("Expected: different addresses, actual first: %p, second: %p\n",
               (void*)first, (void*)second);

        sput_fail_unless(strcmp(first->name, "Mouse") == 0, "first product name remains Mouse");
        sput_fail_unless(strcmp(second->name, "Monitor") == 0, "second product name remains Monitor");
        printf("Expected names: Mouse, Monitor; actual names: %s, %s\n",
               first->name, second->name);
    }

    free(first);
    free(second);
}

static void test_apply_discount(void)
{
    Product* p = create_product("Monitor", 200.00);

    sput_fail_unless(p != NULL, "product created before apply_discount()");

    if (p != NULL)
    {
        apply_discount(p, 25.0);

        sput_fail_unless(fabs(p->price - 150.00) < 0.001, "apply_discount() applies 25% discount");
        printf("Expected price after discount: 150.00, actual price: %.2f\n", p->price);

        sput_fail_unless(strcmp(p->name, "Monitor") == 0, "apply_discount() does not change product name");
        printf("Expected name after discount: Monitor, actual name: %s\n", p->name);

        free(p);
    }
}

static void test_apply_discount_zero_percent(void)
{
    Product* p = create_product("Cable", 12.50);

    sput_fail_unless(p != NULL, "product created before zero discount test");

    if (p != NULL)
    {
        apply_discount(p, 0.0);

        sput_fail_unless(fabs(p->price - 12.50) < 0.001, "apply_discount() with 0% leaves price unchanged");
        printf("Expected price after 0%% discount: 12.50, actual price: %.2f\n", p->price);

        free(p);
    }
}

static void test_apply_discount_null_product(void)
{
    apply_discount(NULL, 25.0);

    sput_fail_unless(1, "apply_discount(NULL, 25.0) does not crash");
    printf("Expected result: function returns safely when Product pointer is NULL\n");
}

static void test_product_summary(void)
{
    Product* p = create_product("Desk", 100.00);
    double tax = -1.0;
    double final_price = -1.0;

    sput_fail_unless(p != NULL, "product created before product_summary()");

    if (p != NULL)
    {
        product_summary(p, &tax, &final_price);

        sput_fail_unless(fabs(tax - 13.00) < 0.001, "product_summary() calculates 13% tax");
        printf("Expected tax: 13.00, actual tax: %.2f\n", tax);

        sput_fail_unless(fabs(final_price - 113.00) < 0.001, "product_summary() calculates final price");
        printf("Expected final price: 113.00, actual final price: %.2f\n", final_price);

        free(p);
    }
}

static void test_product_summary_after_discount(void)
{
    Product* p = create_product("Chair", 80.00);
    double tax = -1.0;
    double final_price = -1.0;

    sput_fail_unless(p != NULL, "product created before product_summary() after discount");

    if (p != NULL)
    {
        apply_discount(p, 50.0);
        product_summary(p, &tax, &final_price);

        sput_fail_unless(fabs(p->price - 40.00) < 0.001, "price after 50% discount is 40.00");
        printf("Expected discounted price: 40.00, actual price: %.2f\n", p->price);

        sput_fail_unless(fabs(tax - 5.20) < 0.001, "tax after discount is 5.20");
        printf("Expected tax: 5.20, actual tax: %.2f\n", tax);

        sput_fail_unless(fabs(final_price - 45.20) < 0.001, "final price after discount is 45.20");
        printf("Expected final price: 45.20, actual final price: %.2f\n", final_price);

        free(p);
    }
}



int main(void)
{
    printf("Running test harness for SYSC1006 Lab 9\n\n");

    sput_start_testing();

    sput_enter_suite("Testing create_product()");
    sput_run_test(test_create_product_keyboard);
    sput_run_test(test_create_product_independent_memory);
    sput_leave_suite();

    sput_enter_suite("Testing apply_discount()");
    sput_run_test(test_apply_discount);
    sput_run_test(test_apply_discount_zero_percent);
    sput_run_test(test_apply_discount_null_product);
    sput_leave_suite();

    sput_enter_suite("Testing product_summary()");
    sput_run_test(test_product_summary);
    sput_run_test(test_product_summary_after_discount);
    sput_leave_suite();

    sput_finish_testing();

    return sput_get_return_value();
}
