/* SYSC 1006 A01 Test Harness.
 *
 * DO NOT MODIFY THIS FILE!
 */

#include <stdio.h>
#include <stdbool.h>
#include "sput.h"
#include "declarations.h"

static void test_get_year(void)
{
    sput_fail_unless(get_year(20260516) == 2026, "get_year(20260516)");
    printf("Expected result: 2026, actual result: %hd\n", get_year(20260516));

    sput_fail_unless(get_year(9991231) == 0, "get_year(9991231) invalid year less than 1000");
    printf("Expected result: 0, actual result: %hd\n", get_year(9991231));

    sput_fail_unless(get_year(10000101) == 1000, "get_year(10000101) boundary valid year");
    printf("Expected result: 1000, actual result: %hd\n", get_year(10000101));

    sput_fail_unless(get_year(20240229) == 2024, "get_year(20240229)");
    printf("Expected result: 2024, actual result: %hd\n", get_year(20240229));
}

static void test_get_month(void)
{
    sput_fail_unless(get_month(20260516) == 5, "get_month(20260516)");
    printf("Expected result: 5, actual result: %hd\n", get_month(20260516));

    sput_fail_unless(get_month(20260016) == 0, "get_month(20260016) invalid month 0");
    printf("Expected result: 0, actual result: %hd\n", get_month(20260016));

    sput_fail_unless(get_month(20261316) == 0, "get_month(20261316) invalid month 13");
    printf("Expected result: 0, actual result: %hd\n", get_month(20261316));

    sput_fail_unless(get_month(20261231) == 12, "get_month(20261231)");
    printf("Expected result: 12, actual result: %hd\n", get_month(20261231));
}

static void test_leap_year(void)
{
    sput_fail_unless(leap_year(2024) == true, "leap_year(2024)");
    printf("Expected result: 1, actual result: %d\n", leap_year(2024));

    sput_fail_unless(leap_year(2023) == false, "leap_year(2023)");
    printf("Expected result: 0, actual result: %d\n", leap_year(2023));

    sput_fail_unless(leap_year(1900) == false, "leap_year(1900)");
    printf("Expected result: 0, actual result: %d\n", leap_year(1900));

    sput_fail_unless(leap_year(2000) == true, "leap_year(2000)");
    printf("Expected result: 1, actual result: %d\n", leap_year(2000));
}

static void test_get_day_valid_dates(void)
{
    sput_fail_unless(get_day(20260131) == 31, "get_day(20260131) January 31");
    printf("Expected result: 31, actual result: %hd\n", get_day(20260131));

    sput_fail_unless(get_day(20260430) == 30, "get_day(20260430) April 30");
    printf("Expected result: 30, actual result: %hd\n", get_day(20260430));

    sput_fail_unless(get_day(20260831) == 31, "get_day(20260831) August 31");
    printf("Expected result: 31, actual result: %hd\n", get_day(20260831));

    sput_fail_unless(get_day(20261130) == 30, "get_day(20261130) November 30");
    printf("Expected result: 30, actual result: %hd\n", get_day(20261130));
}

static void test_get_day_invalid_dates(void)
{
    sput_fail_unless(get_day(20260100) == 0, "get_day(20260100) invalid day 0");
    printf("Expected result: 0, actual result: %hd\n", get_day(20260100));

    sput_fail_unless(get_day(20260431) == 0, "get_day(20260431) April has 30 days");
    printf("Expected result: 0, actual result: %hd\n", get_day(20260431));

    sput_fail_unless(get_day(20260631) == 0, "get_day(20260631) June has 30 days");
    printf("Expected result: 0, actual result: %hd\n", get_day(20260631));

    sput_fail_unless(get_day(20261301) == 0, "get_day(20261301) invalid month");
    printf("Expected result: 0, actual result: %hd\n", get_day(20261301));
}

static void test_get_day_february(void)
{
    sput_fail_unless(get_day(20240229) == 29, "get_day(20240229) valid leap-year February 29");
    printf("Expected result: 29, actual result: %hd\n", get_day(20240229));

    sput_fail_unless(get_day(20230229) == 0, "get_day(20230229) invalid non-leap February 29");
    printf("Expected result: 0, actual result: %hd\n", get_day(20230229));

    sput_fail_unless(get_day(19000229) == 0, "get_day(19000229) 1900 is not leap year");
    printf("Expected result: 0, actual result: %hd\n", get_day(19000229));

    sput_fail_unless(get_day(20000229) == 29, "get_day(20000229) 2000 is leap year");
    printf("Expected result: 29, actual result: %hd\n", get_day(20000229));
}

static void test_get_semester_valid_dates(void)
{
    sput_fail_unless(get_semester(20260910) == 1, "get_semester(20260910) Fall");
    printf("Expected result: 1, actual result: %hd\n", get_semester(20260910));
    
    sput_fail_unless(get_semester(20260115) == 2, "get_semester(20260115) Winter");
    printf("Expected result: 2, actual result: %hd\n", get_semester(20260115));

    sput_fail_unless(get_semester(20260516) == 3, "get_semester(20260516) Early summer");
    printf("Expected result: 3, actual result: %hd\n", get_semester(20260516));

    sput_fail_unless(get_semester(20260701) == 4, "get_semester(20260701) Late summer");
    printf("Expected result: 4, actual result: %hd\n", get_semester(20260701));
}

static void test_get_semester_invalid_dates(void)
{
    sput_fail_unless(get_semester(9991231) == 0, "get_semester(9991231) invalid year");
    printf("Expected result: 0, actual result: %hd\n", get_semester(9991231));

    sput_fail_unless(get_semester(20260015) == 0, "get_semester(20260015) invalid month 0");
    printf("Expected result: 0, actual result: %hd\n", get_semester(20260015));

    sput_fail_unless(get_semester(20261315) == 0, "get_semester(20261315) invalid month 13");
    printf("Expected result: 0, actual result: %hd\n", get_semester(20261315));

    sput_fail_unless(get_semester(20260431) == 0, "get_semester(20260431) invalid day");
    printf("Expected result: 0, actual result: %hd\n", get_semester(20260431));
}

static void test_print_semester(void)
{
    /*
     * These tests mainly execute the function to make sure each switch/case branch runs.
     * SPUT cannot easily compare printed output without redirecting stdout.
     */
    print_semester(1);
    sput_fail_unless(1, "print_semester(1) executed");

    print_semester(2);
    sput_fail_unless(1, "print_semester(2) executed");

    print_semester(3);
    sput_fail_unless(1, "print_semester(3) executed");

    print_semester(4);
    sput_fail_unless(1, "print_semester(4) executed");

    print_semester(0);
    sput_fail_unless(1, "print_semester(0) executed invalid case");
}

int main(void)
{
    printf("Running test harness for Date/Semester Assignment\n\n");

    sput_start_testing();

    sput_enter_suite("Testing get_year()");
    sput_run_test(test_get_year);
    sput_leave_suite();

    sput_enter_suite("Testing get_month()");
    sput_run_test(test_get_month);
    sput_leave_suite();

    sput_enter_suite("Testing leap_year()");
    sput_run_test(test_leap_year);
    sput_leave_suite();

    sput_enter_suite("Testing get_day() with valid dates");
    sput_run_test(test_get_day_valid_dates);
    sput_leave_suite();

    sput_enter_suite("Testing get_day() with invalid dates");
    sput_run_test(test_get_day_invalid_dates);
    sput_leave_suite();

    sput_enter_suite("Testing get_day() with February and leap years");
    sput_run_test(test_get_day_february);
    sput_leave_suite();

    sput_enter_suite("Testing get_semester() with valid dates");
    sput_run_test(test_get_semester_valid_dates);
    sput_leave_suite();

    sput_enter_suite("Testing get_semester() with invalid dates");
    sput_run_test(test_get_semester_invalid_dates);
    sput_leave_suite();

    sput_enter_suite("Testing print_semester()");
    sput_run_test(test_print_semester);
    sput_leave_suite();

    sput_finish_testing();

    return sput_get_return_value();
}
