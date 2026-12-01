#include <stdio.h>
#include "sput.h"
#include "lab09.h"

static void test_count_words(void)
{
    sput_fail_unless(count_words("Hello world") == 2, "count_words(\"Hello world\")");
    printf("Expected result: 2, actual result: %d\n", count_words("Hello world"));

    sput_fail_unless(count_words("C programming language") == 3, "count_words(\"C programming language\")");
    printf("Expected result: 3, actual result: %d\n", count_words("C programming language"));

    sput_fail_unless(count_words("Carleton") == 1, "count_words(\"Carleton\")");
    printf("Expected result: 1, actual result: %d\n", count_words("Carleton"));

    sput_fail_unless(count_words("") == 0, "count_words(\"\")");
    printf("Expected result: 0, actual result: %d\n", count_words(""));

    sput_fail_unless(count_words("  one   two three  ") == 3, "count_words with multiple spaces");
    printf("Expected result: 3, actual result: %d\n", count_words("  one   two three  "));
}

static void test_translate_point(void)
{
    Point p1 = {3, 4};
    Point r1 = translate_point(p1, 5, -2);
    sput_fail_unless(r1.x == 8 && r1.y == 2, "translate_point({3, 4}, 5, -2)");
    printf("Expected result: (8, 2), actual result: (%d, %d)\n", r1.x, r1.y);

    Point p2 = {-2, 10};
    Point r2 = translate_point(p2, 3, 5);
    sput_fail_unless(r2.x == 1 && r2.y == 15, "translate_point({-2, 10}, 3, 5)");
    printf("Expected result: (1, 15), actual result: (%d, %d)\n", r2.x, r2.y);

    Point p3 = {0, 0};
    Point r3 = translate_point(p3, -4, -6);
    sput_fail_unless(r3.x == -4 && r3.y == -6, "translate_point({0, 0}, -4, -6)");
    printf("Expected result: (-4, -6), actual result: (%d, %d)\n", r3.x, r3.y);

    Point p4 = {7, -3};
    Point r4 = translate_point(p4, 0, 0);
    sput_fail_unless(r4.x == 7 && r4.y == -3, "translate_point({7, -3}, 0, 0)");
    printf("Expected result: (7, -3), actual result: (%d, %d)\n", r4.x, r4.y);
}

static void test_largest_rectangle(void)
{
    Rectangle rects1[] = {{4, 5}, {3, 8}, {6, 3}};
    Rectangle result1 = largest_rectangle(rects1, 3);
    sput_fail_unless(result1.width == 3 && result1.height == 8, "largest_rectangle test 1");
    printf("Expected result: width=3, height=8; actual result: width=%d, height=%d\n", result1.width, result1.height);

    Rectangle rects2[] = {{10, 2}, {4, 4}, {5, 5}, {3, 6}};
    Rectangle result2 = largest_rectangle(rects2, 4);
    sput_fail_unless(result2.width == 5 && result2.height == 5, "largest_rectangle test 2");
    printf("Expected result: width=5, height=5; actual result: width=%d, height=%d\n", result2.width, result2.height);

    Rectangle rects3[] = {{7, 1}};
    Rectangle result3 = largest_rectangle(rects3, 1);
    sput_fail_unless(result3.width == 7 && result3.height == 1, "largest_rectangle single rectangle");
    printf("Expected result: width=7, height=1; actual result: width=%d, height=%d\n", result3.width, result3.height);

    Rectangle rects4[] = {{2, 10}, {5, 4}, {1, 30}};
    Rectangle result4 = largest_rectangle(rects4, 3);
    sput_fail_unless(result4.width == 1 && result4.height == 30, "largest_rectangle test 4");
    printf("Expected result: width=1, height=30; actual result: width=%d, height=%d\n", result4.width, result4.height);
}

static void test_find_student(void)
{
    Student students[] = {
        {"Ahmed", 81},
        {"Sarah", 92},
        {"John", 74},
        {"Maya", 88}
    };

    sput_fail_unless(find_student(students, 4, "Ahmed") == 0, "find_student Ahmed");
    printf("Expected result: 0, actual result: %d\n", find_student(students, 4, "Ahmed"));

    sput_fail_unless(find_student(students, 4, "Sarah") == 1, "find_student Sarah");
    printf("Expected result: 1, actual result: %d\n", find_student(students, 4, "Sarah"));

    sput_fail_unless(find_student(students, 4, "Maya") == 3, "find_student Maya");
    printf("Expected result: 3, actual result: %d\n", find_student(students, 4, "Maya"));

    sput_fail_unless(find_student(students, 4, "Michael") == -1, "find_student Michael not found");
    printf("Expected result: -1, actual result: %d\n", find_student(students, 4, "Michael"));

    sput_fail_unless(find_student(students, 2, "John") == -1, "find_student John outside search range");
    printf("Expected result: -1, actual result: %d\n", find_student(students, 2, "John"));
}

int main(void)
{
    printf("Running test harness for SYSC1006 Lab 8\n\n");

    sput_start_testing();

    sput_enter_suite("Testing count_words()");
    sput_run_test(test_count_words);
    sput_leave_suite();

    sput_enter_suite("Testing translate_point()");
    sput_run_test(test_translate_point);
    sput_leave_suite();

    sput_enter_suite("Testing largest_rectangle()");
    sput_run_test(test_largest_rectangle);
    sput_leave_suite();

    sput_enter_suite("Testing find_student()");
    sput_run_test(test_find_student);
    sput_leave_suite();

    sput_finish_testing();

    return sput_get_return_value();
}
