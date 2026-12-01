#include <stdio.h>
#include <string.h>
#include <math.h>
#include "sput.h"
#include "lab11.h"

static void test_create_product_node(void)
{
    node_t* node = create_product_node("Keyboard", 49.99);

    sput_fail_unless(node != NULL, "create_product_node() returns non-NULL pointer");
    printf("Expected pointer: not NULL, actual pointer: %p\n", (void*)node);

    if (node != NULL)
    {
        sput_fail_unless(strcmp(node->data.name, "Keyboard") == 0,
                         "create_product_node() stores product name");
        printf("Expected name: Keyboard, actual name: %s\n", node->data.name);

        sput_fail_unless(fabs(node->data.price - 49.99) < 0.001,
                         "create_product_node() stores product price");
        printf("Expected price: 49.99, actual price: %.2f\n", node->data.price);

        sput_fail_unless(node->next == NULL,
                         "create_product_node() sets next to NULL");
        printf("Expected next: NULL, actual next: %p\n", (void*)node->next);

    }
}

static void test_push_product_empty_list(void)
{
    node_t* head = NULL;

    head = push_product(head, "Mouse", 19.99);

    sput_fail_unless(head != NULL, "push_product() creates head for empty list");
    printf("Expected head: not NULL, actual head: %p\n", (void*)head);

    if (head != NULL)
    {
        sput_fail_unless(strcmp(head->data.name, "Mouse") == 0,
                         "push_product() stores product name in new head");
        printf("Expected head name: Mouse, actual head name: %s\n", head->data.name);

        sput_fail_unless(fabs(head->data.price - 19.99) < 0.001,
                         "push_product() stores product price in new head");
        printf("Expected head price: 19.99, actual head price: %.2f\n", head->data.price);

        sput_fail_unless(head->next == NULL,
                         "push_product() new head points to NULL for one-node list");
        printf("Expected head->next: NULL, actual head->next: %p\n", (void*)head->next);


    }
}

static void test_push_product_multiple_nodes(void)
{
    node_t* head = NULL;

    head = push_product(head, "Mouse", 19.99);
    node_t* old_head = head;
    head = push_product(head, "Keyboard", 49.99);

    sput_fail_unless(head != NULL, "push_product() returns new head");
    printf("Expected new head: not NULL, actual head: %p\n", (void*)head);

    if (head != NULL)
    {
        sput_fail_unless(strcmp(head->data.name, "Keyboard") == 0,
                         "push_product() inserts new node at beginning");
        printf("Expected head name: Keyboard, actual head name: %s\n", head->data.name);

        sput_fail_unless(head->next == old_head,
                         "push_product() links new head to old head");
        printf("Expected head->next: %p, actual head->next: %p\n",
               (void*)old_head, (void*)head->next);

        if (head->next != NULL)
        {
            sput_fail_unless(strcmp(head->next->data.name, "Mouse") == 0,
                             "old head remains second node");
            printf("Expected second node name: Mouse, actual second node name: %s\n",
                   head->next->data.name);
        }


    }
}

static void test_count_products(void)
{
    node_t* head = NULL;

    sput_fail_unless(count_products(head) == 0,
                     "count_products() returns 0 for empty list");
    printf("Expected count: 0, actual count: %d\n", count_products(head));

    head = push_product(head, "Mouse", 19.99);
    sput_fail_unless(count_products(head) == 1,
                     "count_products() returns 1 for one-node list");
    printf("Expected count: 1, actual count: %d\n", count_products(head));

    head = push_product(head, "Keyboard", 49.99);
    head = push_product(head, "Monitor", 199.99);

    sput_fail_unless(count_products(head) == 3,
                     "count_products() returns 3 for three-node list");
    printf("Expected count: 3, actual count: %d\n", count_products(head));

}

int main(void)
{
    printf("Running test harness for SYSC1006 Lab 10\n\n");

    sput_start_testing();

    sput_enter_suite("Testing create_product_node()");
    sput_run_test(test_create_product_node);
    sput_leave_suite();

    sput_enter_suite("Testing push_product()");
    sput_run_test(test_push_product_empty_list);
    sput_run_test(test_push_product_multiple_nodes);
    sput_leave_suite();

    sput_enter_suite("Testing count_products()");
    sput_run_test(test_count_products);
    sput_leave_suite();

    sput_finish_testing();

    return sput_get_return_value();
}
