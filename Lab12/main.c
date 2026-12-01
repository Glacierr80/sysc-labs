#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "sput.h"
#include "lab12.h"

#define EPSILON 0.001

static void free_remaining_queue(queue_t* queue)
{
    Product temp;

    if (queue == NULL)
    {
        return;
    }

    while (dequeue(queue, &temp))
    {
        /* remove all remaining nodes */
    }

    free(queue);
}

static void test_alloc_queue(void)
{
    queue_t* queue = alloc_queue();

    sput_fail_unless(queue != NULL, "alloc_queue() returns a non-NULL pointer");
    printf("Expected queue pointer: not NULL, actual pointer: %p\n", (void*)queue);

    if (queue != NULL)
    {
        sput_fail_unless(queue->front == NULL, "new queue front is NULL");
        printf("Expected front: NULL, actual front: %p\n", (void*)queue->front);

        sput_fail_unless(queue->rear == NULL, "new queue rear is NULL");
        printf("Expected rear: NULL, actual rear: %p\n", (void*)queue->rear);

        sput_fail_unless(queue->size == 0, "new queue size is 0");
        printf("Expected size: 0, actual size: %d\n", queue->size);
    }

    free_remaining_queue(queue);
}

static void test_enqueue_empty_queue(void)
{
    queue_t* queue = alloc_queue();

    enqueue(queue, "Keyboard", 49.99);

    sput_fail_unless(queue->front != NULL, "enqueue() creates a front node in an empty queue");
    printf("Expected front pointer: not NULL, actual pointer: %p\n", (void*)queue->front);

    sput_fail_unless(queue->rear != NULL, "enqueue() creates a rear node in an empty queue");
    printf("Expected rear pointer: not NULL, actual pointer: %p\n", (void*)queue->rear);

    sput_fail_unless(queue->front == queue->rear, "front and rear point to same node after one enqueue");
    printf("Expected front and rear same address, front: %p, rear: %p\n",
           (void*)queue->front, (void*)queue->rear);

    sput_fail_unless(queue->size == 1, "queue size is 1 after one enqueue");
    printf("Expected size: 1, actual size: %d\n", queue->size);

    if (queue->front != NULL)
    {
        sput_fail_unless(strcmp(queue->front->data.name, "Keyboard") == 0,
                         "first node stores product name Keyboard");
        printf("Expected name: Keyboard, actual name: %s\n", queue->front->data.name);

        sput_fail_unless(fabs(queue->front->data.price - 49.99) < EPSILON,
                         "first node stores product price 49.99");
        printf("Expected price: 49.99, actual price: %.2f\n", queue->front->data.price);

        sput_fail_unless(queue->front->next == NULL, "single node next pointer is NULL");
        printf("Expected next: NULL, actual next: %p\n", (void*)queue->front->next);
    }

    free_remaining_queue(queue);
}

static void test_enqueue_multiple_products(void)
{
    queue_t* queue = alloc_queue();

    enqueue(queue, "Keyboard", 49.99);
    node_t* first = queue->front;

    enqueue(queue, "Mouse", 24.50);
    node_t* second = queue->rear;

    enqueue(queue, "Monitor", 199.99);
    node_t* third = queue->rear;

    sput_fail_unless(queue->size == 3, "queue size is 3 after three enqueues");
    printf("Expected size: 3, actual size: %d\n", queue->size);

    sput_fail_unless(first != NULL && second != NULL && third != NULL,
                     "enqueue() creates three nodes");
    printf("Node addresses: first=%p, second=%p, third=%p\n",
           (void*)first, (void*)second, (void*)third);

    sput_fail_unless(first != second && second != third && first != third,
                     "each enqueue() creates a different node address");

    sput_fail_unless(queue->front == first, "front remains first inserted node");
    sput_fail_unless(queue->rear == third, "rear becomes last inserted node");

    if (first != NULL && second != NULL && third != NULL)
    {
        sput_fail_unless(first->next == second, "first node points to second node");
        sput_fail_unless(second->next == third, "second node points to third node");
        sput_fail_unless(third->next == NULL, "third node points to NULL");

        sput_fail_unless(strcmp(first->data.name, "Keyboard") == 0,
                         "first product is Keyboard");
        sput_fail_unless(strcmp(second->data.name, "Mouse") == 0,
                         "second product is Mouse");
        sput_fail_unless(strcmp(third->data.name, "Monitor") == 0,
                         "third product is Monitor");
    }

    free_remaining_queue(queue);
}

static void test_front_empty_queue(void)
{
    queue_t* queue = alloc_queue();
    Product product = {"unchanged", 123.45};

    _Bool result = front(queue, &product);

    sput_fail_unless(result == false, "front() returns false for empty queue");
    printf("Expected result: 0, actual result: %d\n", result);

    sput_fail_unless(queue->front == NULL, "front() does not change empty queue front");
    sput_fail_unless(queue->rear == NULL, "front() does not change empty queue rear");
    sput_fail_unless(queue->size == 0, "front() does not change empty queue size");

    free_remaining_queue(queue);
}

static void test_front_non_empty_queue(void)
{
    queue_t* queue = alloc_queue();
    Product product;

    enqueue(queue, "Keyboard", 49.99);
    enqueue(queue, "Mouse", 24.50);

    node_t* original_front = queue->front;
    node_t* original_rear = queue->rear;
    int original_size = queue->size;

    _Bool result = front(queue, &product);

    sput_fail_unless(result == true, "front() returns true for non-empty queue");
    printf("Expected result: 1, actual result: %d\n", result);

    sput_fail_unless(strcmp(product.name, "Keyboard") == 0,
                     "front() copies first product name");
    printf("Expected name: Keyboard, actual name: %s\n", product.name);

    sput_fail_unless(fabs(product.price - 49.99) < EPSILON,
                     "front() copies first product price");
    printf("Expected price: 49.99, actual price: %.2f\n", product.price);

    sput_fail_unless(queue->front == original_front, "front() does not remove the front node");
    sput_fail_unless(queue->rear == original_rear, "front() does not change rear pointer");
    sput_fail_unless(queue->size == original_size, "front() does not change queue size");

    free_remaining_queue(queue);
}

static void test_dequeue_empty_queue(void)
{
    queue_t* queue = alloc_queue();
    Product product = {"unchanged", 123.45};

    _Bool result = dequeue(queue, &product);

    sput_fail_unless(result == false, "dequeue() returns false for empty queue");
    printf("Expected result: 0, actual result: %d\n", result);

    sput_fail_unless(queue->front == NULL, "dequeue() keeps front NULL for empty queue");
    sput_fail_unless(queue->rear == NULL, "dequeue() keeps rear NULL for empty queue");
    sput_fail_unless(queue->size == 0, "dequeue() keeps size 0 for empty queue");

    free_remaining_queue(queue);
}

static void test_dequeue_single_product(void)
{
    queue_t* queue = alloc_queue();
    Product product;

    enqueue(queue, "Keyboard", 49.99);

    _Bool result = dequeue(queue, &product);

    sput_fail_unless(result == true, "dequeue() returns true for single-item queue");
    printf("Expected result: 1, actual result: %d\n", result);

    sput_fail_unless(strcmp(product.name, "Keyboard") == 0,
                     "dequeue() copies removed product name");
    printf("Expected name: Keyboard, actual name: %s\n", product.name);

    sput_fail_unless(fabs(product.price - 49.99) < EPSILON,
                     "dequeue() copies removed product price");
    printf("Expected price: 49.99, actual price: %.2f\n", product.price);

    sput_fail_unless(queue->front == NULL, "front is NULL after removing only product");
    sput_fail_unless(queue->rear == NULL, "rear is NULL after removing only product");
    sput_fail_unless(queue->size == 0, "size is 0 after removing only product");

    free_remaining_queue(queue);
}

static void test_dequeue_fifo_order(void)
{
    queue_t* queue = alloc_queue();
    Product product;

    enqueue(queue, "Keyboard", 49.99);
    enqueue(queue, "Mouse", 24.50);
    enqueue(queue, "Monitor", 199.99);

    sput_fail_unless(dequeue(queue, &product) == true, "first dequeue succeeds");
    sput_fail_unless(strcmp(product.name, "Keyboard") == 0, "first dequeue returns Keyboard");
    printf("Expected first removed: Keyboard, actual: %s\n", product.name);
    sput_fail_unless(queue->size == 2, "size is 2 after first dequeue");

    sput_fail_unless(dequeue(queue, &product) == true, "second dequeue succeeds");
    sput_fail_unless(strcmp(product.name, "Mouse") == 0, "second dequeue returns Mouse");
    printf("Expected second removed: Mouse, actual: %s\n", product.name);
    sput_fail_unless(queue->size == 1, "size is 1 after second dequeue");
    sput_fail_unless(queue->front == queue->rear, "front and rear same when one product remains");

    sput_fail_unless(dequeue(queue, &product) == true, "third dequeue succeeds");
    sput_fail_unless(strcmp(product.name, "Monitor") == 0, "third dequeue returns Monitor");
    printf("Expected third removed: Monitor, actual: %s\n", product.name);
    sput_fail_unless(queue->size == 0, "size is 0 after third dequeue");
    sput_fail_unless(queue->front == NULL, "front is NULL after queue becomes empty");
    sput_fail_unless(queue->rear == NULL, "rear is NULL after queue becomes empty");

    sput_fail_unless(dequeue(queue, &product) == false, "dequeue() returns false after queue is empty");

    free_remaining_queue(queue);
}

int main(void)
{
    printf("Running test harness for SYSC1006 Lab 12\n\n");

    sput_start_testing();

    sput_enter_suite("Testing alloc_queue()");
    sput_run_test(test_alloc_queue);
    sput_leave_suite();

    sput_enter_suite("Testing enqueue()");
    sput_run_test(test_enqueue_empty_queue);
    sput_run_test(test_enqueue_multiple_products);
    sput_leave_suite();

    sput_enter_suite("Testing front()");
    sput_run_test(test_front_empty_queue);
    sput_run_test(test_front_non_empty_queue);
    sput_leave_suite();

    sput_enter_suite("Testing dequeue()");
    sput_run_test(test_dequeue_empty_queue);
    sput_run_test(test_dequeue_single_product);
    sput_run_test(test_dequeue_fifo_order);
    sput_leave_suite();

    sput_finish_testing();

    return sput_get_return_value();
}
