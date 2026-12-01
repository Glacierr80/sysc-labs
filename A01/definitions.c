/********* definitions.c ********
	
	Student Name 	= Gabriel Giobbe
	Student Number	= 101342039
*/

// Your solution goes here

#include <stdbool.h>
#include <stdio.h>

unsigned char Fall = 1;
unsigned char Winter = 2;
unsigned char Early_summer = 3;
unsigned char Late_summer = 4;


unsigned short int get_year(unsigned int date)
{
	unsigned int year = date;
	year /= 10000; //finds year through integer division and returns if greater or equal to 1000

	if (year >= 1000) {
		return year;
	} else {
		return 0;
	}
}

_Bool leap_year(unsigned short int year)
{
	if (year % 400 == 0) { //returns true if divisible by 400
		return true;
	} else if (year % 100 == 0) { //returns false if year is divisible by 100
		return false;
	} else if (year % 4 == 0) { //returns true if year is divisible by 4
		return true;
	} else {
		return false; //returns false if the year are not divisible
	}
}

unsigned short int get_month(unsigned int date)
{
	unsigned int month = date / 100; //first gets it to YYYYMM
	month = month % 100; //then gets rid of the YYYY to just MM

	if (month >= 1 && month <= 12 ) {
		return month;
	} else {
		return 0;
	}
}

unsigned short int get_day(unsigned int date)
{
	unsigned int year = get_year(date);
	unsigned int month = get_month(date);
	unsigned int day = date % 100;

	int days_in_month[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
	//sorting the amount of days in a month via an array

	if (leap_year(year) == true) {
		days_in_month[1] = 29; //changing February to 29 days if it's a leap year
	}

	for (int i = 0; i < 12; i++) {
		if (i+1 == month) { //using a for loop to check the days in the found month and return if in range
			if (day > 0 && day <= days_in_month[i]) {
				return day;
			} else {
				return 0;
			}
		}
	}

	return 0;

}

unsigned short int get_semester(unsigned int date)
{
	unsigned short int year = get_year(date);
	unsigned short int month = get_month(date);
	unsigned short int day = get_day(date);


	if (year == 0 || month == 0 || day == 0) {
		return 0;
	}

	printf("You entered: %d/%d/%d\n", year, month, day);

	if (1 <= month && month <= 4) {
		return Winter;
	} else if (5 <= month && month <= 6) {
		return Early_summer;
	} else if (7 <= month && month <= 8) {
		return Late_summer;
	} else if (9 <= month && month <= 12) {
		return Fall;
	}

	return 0;
}

void print_semester(unsigned short int semester_value)
{
	switch (semester_value) {
		case 1:
			printf("This date falls in Fall term\n");
			break;
		case 2:
			printf("This date falls in Winter term\n");
			break;
		case 3:
			printf("This date falls in Early summer term\n");
			break;
		case 4:
			printf("This date falls in Late summer term\n");
			break;
		default:
			printf("This date is an invalid date\n");
			break;
	}
}