#include <string.h>
#include "lab09.h"

/* Replace these lines with your information */
const char* author = "Gabriel Giobbe";
const char* student_number = "101342039";

/*
 * Exercise 1
 *
 * Returns the number of words in str.
 * A word is a sequence of one or more non-space characters.
 */
int count_words(char str[])
{
    int count = 0;

    for (int i = 1; str[i] != '\0'; i++) {

        if (str[i] != ' ' && str[i-1] == ' ') {
            count++;
        } else if (i < 2 && str[i-1] != ' ') {
            count++;
        }
    }
    return count;
}

/*
 * Exercise 2
 *
 * Returns a new Point translated by dx and dy.
 */
Point translate_point(Point p, int dx, int dy)
{
    int x = p.x + dx;
    int y = p.y + dy;
    Point result = {x, y};
    return result;
}

/*
 * Exercise 3
 *
 * Returns the rectangle with the largest area from the first n elements.
 * You may assume n > 0.
 */
Rectangle largest_rectangle(Rectangle rects[], int n)
{
    int max_area = 0, max_width = 0, max_height = 0;

    for (int i = 0; i < n; i++) {
        int area = (rects[i].width * rects[i].height);
        if (area > max_area) {
            max_area = area;
            max_width = rects[i].width;
            max_height = rects[i].height;
        }
    }

    Rectangle result = {max_width, max_height};
    return result;
}

/*
 * Exercise 4
 *
 * Returns the index of the first student whose name matches name.
 * Returns -1 if no matching student is found.
 */
int find_student(Student students[], int n, char name[])
{
    for (int i = 0; i < n; i++) {
        if (strcmp(students[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}
