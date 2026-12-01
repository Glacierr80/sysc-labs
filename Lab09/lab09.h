#ifndef LAB09_H
#define LAB09_H

#include <stdbool.h>

typedef struct
{
    int x;
    int y;
} Point;

typedef struct
{
    int width;
    int height;
} Rectangle;

typedef struct
{
    char name[50];
    int grade;
} Student;

int count_words(char str[]);

Point translate_point(Point p, int dx, int dy);

Rectangle largest_rectangle(Rectangle rects[], int n);

int find_student(Student students[], int n, char name[]);

#endif
