/*************************************************
 * Student Name: Gabriel Giobbe
 * Student Number: 101342039
 * SYSC1006 - Assignment 03
 *************************************************/

#include <stdio.h>
#include <stdlib.h>
#include "declarations.h"
#include "data_structures.h"

int main(void)
{
    printf("Welcome to the Multiplayer Matchmaking Queue\n\n");
    printf("\n");
    printf("Loading players from file...\n");
    printf("\n");

    queue_t *queue = NULL; //initializing queue to null
    char front_name[25]; //initializing necessary strings and integers
    int front_id, front_level;

    char del1_name[50]; //integers for the dequeued values
    int del1_id, del1_lvl;

    char del2_name[50];
    int del2_id, del2_lvl;

    queue = alloc_queue();

    load_players(queue, "players.txt");

    printf("--------------------\n");

    print_queue(queue);

    printf("Players waiting: %d\n", queue_size(queue));

    printf("Average player level: %.2f\n", average_level(queue));

    if (queue->size > 0) { //code only runs if size > 0 as function returns structure
        player_t *max_level = highest_level_player(queue);
        printf("Highest level player: %s\n", max_level->name);
        printf("\n");
    }

    printf("Next player waiting:\n");

    if (queue->size > 0) { //code only runs if size > 0 as function requires proper parameter values
        front_player(queue, &front_id, front_name, &front_level);
        printf("Player ID: %d\n", front_id);
        printf("Name: %s\n", front_name);
        printf("Level: %d\n", front_level);
    }

    dequeue_player(queue, &del1_id, del1_name, &del1_lvl); //dequeue players
    dequeue_player(queue, &del2_id, del2_name, &del2_lvl);

    printf("\n");
    printf("Updated Matchmaking Queue\n");
    printf("--------------------\n");

    print_queue(queue);
    printf("Players waiting: %d\n", queue_size(queue));

    printf("Average player level: %.2f\n", average_level(queue));

    printf("\n");
    printf("Freeing queue\n");

    free_queue(queue); //freeing the memory

    return EXIT_SUCCESS;
}
