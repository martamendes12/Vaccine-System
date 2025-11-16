/** 
 * All functions related to inoculations and
 * vaccines (name,batch,expiration, available doses). IAED 2024/2025
 * @file: inocaux.c 
 * @author: ist1114049 (Marta Mendes)
 */

#include "errors.h"
#include "dates.h"
#include "vaccines.h"



/**
 * Checks if a vaccine name is valid.
 *
 * A valid name must:
 *  - Have a length less than or equal to MAX_NAME
 *  - Contain only non-whitespace characters (no spaces, tabs, or newlines)
 *
 * @param s The string representing the vaccine name
 * @return 1 if the name is valid, 0 otherwise
 */
int valid_vac_name(char *s) {
    /* Reject if the name is longer than MAX_NAME */
    if (strlen(s) > MAX_NAME) return 0;

    /* Check for invalid characters: space, tab, newline, null */
    for (int i = 0; s[i]; i++) {
        if (s[i] == ' ' || s[i] == '\t' || s[i] == '\n' || s[i] == '\0') {
            return 0;
        }
    }

    /* The name passed all checks */
    return 1;
}


/**
 * Checks if a batch code is valid.
 *
 * A valid batch code must:
 *  - Have a length less than or equal to MAX_BATCH
 *  - Contain only digits (0-9) or uppercase letters from A to F
 *
 * @param s The string representing the batch code
 * @return 1 if the batch code is valid, 0 otherwise
 */
int valid_batch(char *s) {
    /* Reject if the batch code is longer than MAX_BATCH */
    if (strlen(s) > MAX_BATCH) return 0;

    /* Check that all characters are digits or uppercase letters A-F */
    for (int i = 0; s[i]; i++) {
        if (!isdigit(s[i]) && !(s[i] >= 'A' && s[i] <= 'F')) {
            return 0;
        }
    }

    /* The batch code passed all checks */
    return 1;
}


/**
 * Checks if a username is valid.
 *
 * A valid username must:
 *  - Have a length less than or equal to MAX_NAME
 *
 * @param s The string representing the username
 * @return 1 if the username is valid, 0 otherwise
 */
int valid_username(char *s) {
    /* Reject if the username is longer than MAX_NOME */
    if (strlen(s) > MAX_NAME) return 0;

    /* The username passed the length check */
    return 1;
}


/**
 * Sorts an array of vaccines based on their expiration date and batch number.
 *
 * The vaccines are sorted primarily by expiration date (ascending), and if two vaccines
 * have the same expiration date, they are sorted by batch number (alphabetically).
 *
 * @param vaccines The array of vaccines to be sorted
 * @param n The number of vaccines in the array
 */
void sort_vaccines(Vaccine vaccines[], int n) {
    /* Loop over each vaccine in the array */
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;

        /* Compare the current vaccine with the others */
        for (int j = i + 1; j < n; j++) {
            /* Compare expiration dates */
            int cmp = compare_date(vaccines[j].expiration, vaccines[min_idx].expiration);
            
            /* If the expiration date is earlier, or if dates are equal and batch number is smaller, update min_idx */
            if (cmp < 0 || (cmp == 0 && strcmp(vaccines[j].batch, vaccines[min_idx].batch) < 0)) {
                min_idx = j;
            }
        }

        /* Swap the vaccines if needed */
        if (min_idx != i) {
            Vaccine temp = vaccines[i];
            vaccines[i] = vaccines[min_idx];
            vaccines[min_idx] = temp;
        }
    }
}


/**
 * Checks if a batch code already exists in the vaccine list.
 *
 * This function searches through the list of vaccines in the system
 * and checks if the batch code already exists.
 *
 * @param vacinas The list of vaccines
 * @param n The number of vaccines in the list
 * @param batch The batch code to be checked
 * @return 1 if the batch code exists, 0 otherwise
 */
int batch_exists(Vaccine vaccines[], int n, const char *batch) {
    for (int i = 0; i < n; i++) {
        if (strcmp(vaccines[i].batch, batch) == 0) {
            return 1; // Batch exists
        }
    }
    return 0; // Batch does not exist
}


/**
 * Checks if a user has already been vaccinated on a specific day.
 * 
 * This function checks if a user has already been vaccinated today for a specific vaccine.
 * It compares the username, vaccine name, and vaccination date to see if there's a match.
 * 
 * @param inoc Array of inoculation records.
 * @param n The number of inoculations.
 * @param user The username of the person to check.
 * @param vac The name of the vaccine to check.
 * @param date The date to check if the user has been vaccinated.
 * @return 1 if the user has already been vaccinated today with the same vaccine, otherwise 0.
 */
int already_vaccinated_today(Inoculation *inoc, int n, const char *user, const char *vac, Date date) {
    for (int i = 0; i < n; i++) {
        if (strcmp(inoc[i].username, user) == 0 &&
            strcmp(inoc[i].batch->vac_name, vac) == 0 &&
            compare_date(inoc[i].date_ap, date) == 0)
            return 1;
    }
    return 0;
}


/**
 * Finds the first available vaccine based on vaccine name and expiration date.
 * 
 * This function looks for a vaccine that matches the provided vaccine name, is not expired,
 * and has available doses. It returns the vaccine with the earliest expiration date.
 * 
 * @param vac Array of vaccine records.
 * @param n The number of vaccines.
 * @param vac_name The name of the vaccine to search for.
 * @param today The current date used to check if the vaccine is expired.
 * @return A pointer to the best available vaccine, or NULL if no vaccine matches the criteria.
 */
Vaccine *find_available_vaccine(Vaccine *vac, int n, const char *vac_name, Date today) {
    Vaccine *best = NULL;
    for (int i = 0; i < n; i++) {
        if (strcasecmp(vac[i].vac_name, vac_name) == 0 &&
            compare_date(today, vac[i].expiration) <= 0 &&
            vac[i].available_doses > 0) {
            if (!best || compare_date(vac[i].expiration, best->expiration) < 0)
                best = &vac[i];
        }
    }
    return best;
}


/**
 * Finds a vaccine by its name.
 * 
 * This function searches for a vaccine by its name in the array of vaccines.
 * 
 * @param vac Array of vaccine records.
 * @param n The number of vaccines.
 * @param name The name of the vaccine to search for.
 * @return A pointer to the vaccine if found, or NULL if no vaccine matches the name.
 */
Vaccine *find_vaccine_by_name(Vaccine *vac, int n, const char *name) {
    for (int i = 0; i < n; i++) {
        if (strcmp(vac[i].vac_name, name) == 0)
            return &vac[i];
    }
    return NULL;
}


/**
 * Adds a new inoculation to the inoculation list.
 * 
 * This function creates a new inoculation record and adds it to the list of inoculations,
 * reallocating memory as necessary.
 * 
 * @param inoc Pointer to the array of inoculations.
 * @param count Pointer to the count of inoculations.
 * @param user The username of the person being inoculated.
 * @param batch A pointer to the vaccine batch used.
 * @param date The date of the inoculation.
 * @return 1 if the inoculation was successfully added, otherwise 0.
 */
int add_inoculation(Inoculation **inoc, int *count, const char *user, Vaccine *batch, Date date) {
    Inoculation new;
    new.username = strdup(user);
    if (!new.username) return 0;
    new.batch = batch;
    new.date_ap = date;

    Inoculation *tmp = realloc(*inoc, sizeof(Inoculation) * (*count + 1));
    if (!tmp) {
        free(new.username);
        return 0;
    }

    *inoc = tmp;
    (*inoc)[(*count)++] = new;
    return 1;
}


/**
 * Checks whether an inoculation should be removed based on given conditions.
 * 
 * This function checks if an inoculation should be removed based on matching username, date, and batch.
 * 
 * @param inoc A pointer to an inoculation record.
 * @param username The username to check.
 * @param read The number of arguments provided in the command.
 * @param date The date of inoculation to compare.
 * @param batch The batch to check.
 * @return 1 if the inoculation should be removed, otherwise 0.
 */
int should_remove_inoc(Inoculation *inoc, const char *username, int read, Date date, const char *batch) {
    if (strcmp(inoc->username, username) != 0) return 0;
    if (read >= 4 && compare_date(inoc->date_ap, date) != 0) return 0;
    if (read == 5 && strcmp(inoc->batch->batch, batch) != 0) return 0;
    return 1;
}


/**
 * Removes inoculations that match the given conditions.
 * 
 * This function removes all inoculations that match the specified username, date, and batch.
 * It also updates the inoculation list by shifting remaining records.
 * 
 * @param inoc_list Array of inoculation records.
 * @param num_inoc Pointer to the number of inoculations.
 * @param username The username to filter the inoculations by.
 * @param read The number of arguments provided in the command.
 * @param date The date to compare for removal.
 * @param batch The batch to filter the inoculations by.
 * @return The number of inoculations removed.
 */
int remove_matching_inoculations(Inoculation *inoc_list, int *num_inoc, const char *username,
    int read, Date date, const char *batch) {
        int removed = 0;
        for (int i = 0; i < *num_inoc; i++) {
            if (should_remove_inoc(&inoc_list[i], username, read, date, batch)) {
                free(inoc_list[i].username);
                inoc_list[i] = inoc_list[*num_inoc - 1];
                (*num_inoc)--;
                removed++;
                i--; // recheck the swapped entry
                }
            }
        return removed;
}


/**
 * Sorts the inoculation records by vaccination date.
 * 
 * This function sorts the inoculation records in ascending order based on the vaccination date.
 * It uses a simple bubble sort algorithm.
 * 
 * @param inoculations Array of inoculation records.
 * @param num_inoculations The number of inoculations to sort.
 */
void sort_inoculations_by_date(Inoculation *inoculations, int num_inoculations) {
    for (int i = 0; i < num_inoculations - 1; i++) {
        for (int j = i + 1; j < num_inoculations; j++) {
            if (compare_date(inoculations[i].date_ap, inoculations[j].date_ap) > 0) {
                Inoculation tmp = inoculations[i];
                inoculations[i] = inoculations[j];
                inoculations[j] = tmp;
            }
        }
    }
}
