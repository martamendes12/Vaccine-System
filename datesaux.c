/** 
 * All functions related to
 * dates (day,month,year). IAED 2024/2025
 * @file: datesaux.h 
 * @author: ist1114049 (Marta Mendes)
 */
#include "errors.h"
#include "dates.h"




/**
 * Checks if a given date (day, month, year) is valid.
 *
 * @param day The day of the date
 * @param month The month of the date
 * @param year The year of the date
 * @return 1 if the date is valid, 0 otherwise
 */

 int valid_date(int day, int month, int year) {
    /* Check if month is between 1 and 12 */
    if (month < 1 || month > 12) {
        return 0;
    }

    /* Check if year is within a reasonable range */
    if (year < 1 || year > 10000) {
        return 0;
    }

    /* Default maximum number of days in a month */
    int max_day = 31;

    /* Adjust max_day based on the month */
    if (month == 2) {
        max_day = 28;
    }
     else if (month == 4 || month == 6 || month == 9 || month == 11) {
        max_day = 30;
    }

    /* Check if day is within valid range for the month */
    if (day < 1 || day > max_day) {
        return 0;
    }

    /* All components are valid */
    return 1;
}


/**
 * Compares two Date structs chronologically.
 *
 * @param date1 The first date to compare
 * @param date2 The second date to compare
 * @return A negative number if date1 is earlier than date2,
 *         0 if the dates are equal,
 *         A positive number if date1 is later than date2
 */
int compare_date(Date date1, Date date2) {
    /* Compare years first */
    if (date1.year != date2.year)
        return date1.year - date2.year;

    /* If years are equal, compare months */
    if (date1.month != date2.month)
        return date1.month - date2.month;

    /* If months are also equal, compare days */
    return date1.day - date2.day;
}

