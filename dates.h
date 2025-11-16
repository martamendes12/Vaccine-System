/** 
 * All structures related to
 * dates (day,month,year). IAED 2024/2025
 * @file: dates.h 
 * @author: ist1114049 (Marta Mendes)
 */
#pragma once


/**
 * @struct date
 * Represents a real life date (day, month, year)
 */
typedef struct date {
    int day;
    int month;
    int year;
} Date;

/* Validate and compare dates */
int valid_date(int day, int month, int year);
int compare_date(Date date1, Date date2);

