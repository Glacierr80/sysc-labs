/*************************************************
 * Student Name: Gabriel Giobbe
 * Student Number: 101342039
 * SYSC1006 - Assignment 03
 *************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <stdbool.h>

#include "declarations.h"
#include "data_structures.h"

queue_t *alloc_queue(void)
{
    queue_t *new_queue = malloc(sizeof(queue_t)); //storing new_queue in heap
    assert(new_queue != NULL);

    new_queue->front = NULL; //initializing pointers to null and variables to 0
    new_queue->rear = NULL;
    new_queue->size = 0;

    return new_queue;
}

void enqueue_player(queue_t *queue, int id, char name[], int level)
{
    if (queue == NULL) { //returning function if queue is uninitialized
        return;
    }

    player_t *new_player = malloc(sizeof(player_t)); //creating new player structure
    assert(new_player != NULL);

    new_player->id = id; //storing name through strcpy, level, and id
    new_player->level = level;
    strcpy(new_player->name, name);
    new_player->next = NULL; //initializing next to null

    if (queue->size == 0) { //if queue is empty
        queue->rear = new_player; //setting front and rear to point to structure
        queue->front = new_player;
    } else { //if queue has 1 or more players
        queue->rear->next = new_player; //setting previous rear next to new_player instead of null
        queue->rear = new_player; //changing the rear to point to the new_player
    }
    queue->size++; //incrementing size

}

_Bool front_player(queue_t *queue, int *id, char name[], int *level)
{
    if (queue->size > 0) { //checking if queue size is 1 or more
        player_t *front =  queue->front; //storing address of front in ptr *front
        *id = front->id; //getting id, name, and level of front player structure
        strcpy(name, front->name);
        *level = front->level;
        return true; //returning true for success
    } else {
        return false; //returning false if no players are in queue
    }

}

_Bool dequeue_player(queue_t *queue, int *id, char name[], int *level)
{
    if (queue->size == 0) { //returning false if queue size is 0
        return false;
    }

    player_t *dequed_player = queue->front; //getting the address of player to be dequeued
    if (queue->size > 1) { //checking if there are more than one players
        *id = dequed_player->id; //copying values
        strcpy(name, dequed_player->name);
        *level = dequed_player->level;

        queue->front = dequed_player->next; //setting front to be the player after queue->front
        dequed_player->next = NULL; //setting next of the dequeued player to be null
        free(dequed_player); //freeing the memory

    } else if (queue->size == 1){ //if there is only 1 player in queue
        *id = dequed_player->id; //copying values again
        strcpy(name, dequed_player->name);
        *level = dequed_player->level;

        free(dequed_player);//freeing memory and setting queue pointer front and rear to null
        queue->front = queue->rear = NULL;
    }
    queue->size--; //decrementing size
    return true; //returning true
}

void load_players(queue_t *queue, char filename[])
{
    FILE *fptr = fopen(filename, "r");
    if (fptr == NULL) { //if file is not found, print statement will run and program will exit
        printf("Could not open input file\n");
        return;
    }

    char player_name[50]; //initializing variables to store file values
    int player_id;
    int level;
    //using a while loop and fscanf to get data per line. Each line holds 3 values (id, name, level) and will end loop if amt of values isn't 3
    while (fscanf(fptr, "%d %49s %d", &player_id, player_name, &level) == 3) { //storing the file text inside the variables
        if (player_id > 0 && level <= 100 && level > 0) {
            enqueue_player(queue, player_id, player_name, level); //calling enqueue_player for each text line to create a new player structure
        } else {
          printf("Invalid player skipped\n");
        }
    }

    fclose(fptr); //closing file after every player is stored
}

void print_queue(queue_t *queue)
{
    if (queue->size > 0) { //checking if there are 1 or more players in queue
        player_t *curr_player = queue->front; //getting curr player to run through queue
        while (curr_player != NULL) {  //stopping loop when pointer equals null
            printf("Player ID: %d\n", curr_player->id); //printing values
            printf("Name: %s\n", curr_player->name);
            printf("Level: %d\n", curr_player->level);
            printf("\n");

            curr_player = curr_player->next; //moving through each player node in queue
        }
    } else {
        printf("Queue is empty\n"); //if 0 players in queue
    }
    printf("--------------------\n");
}

int queue_size(queue_t *queue)
{
    if (queue->size > 0) {
        return queue->size; //returning queue size if there are more than 0 players in it
    } else {
        return 0;
    }
}

double average_level(queue_t *queue)
{
    if (queue->size == 0) { //returning 0 if size is set to 0
        return 0;
    }

    player_t *curr_player = queue->front; //getting curr pointer
    double hold = 0; //initializing variable to store level

    while (curr_player != NULL) {
        hold += curr_player->level; //adding each level of players in queue to hold
        curr_player = curr_player->next; //moving to next player
    }

    return hold / queue->size; //returning average of player level
}

player_t *highest_level_player(queue_t *queue)
{
    if (queue->size == 0) { //returning 0 if size is set to 0
        return 0;
    }

    player_t *curr_player = queue->front; //getting pointers curr player and max player to address of front player
    player_t *max_player = queue->front;

    while (curr_player != NULL) { //iterating through each player node
        if (curr_player->level > max_player->level) {
            max_player = curr_player; //setting max player to copy the curr player if curr player's level is greater than max players
        }
        curr_player = curr_player->next; //changing the curr player node to be the one after it
    }

    return max_player; //returning the structure
}

void free_queue(queue_t *queue)
{
    assert (queue != NULL);

    player_t *node_to_free = queue->front;
  
    while (node_to_free != NULL) { //iterating through the queue when node to free ptr isnt null
        queue->front = queue->front->next; //setting front to be 2nd struct in queue
        free(node_to_free); //freeing the first node in queue
        node_to_free = NULL; //resetting pointer to null

        node_to_free = queue->front; //setting the pointer back to the new front location
    }
    queue->size = 0; //resetting size of queue to zero
    queue->rear = NULL; //setting rear to null
}
