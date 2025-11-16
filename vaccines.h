/** 
 * All structures and constants related to inoculations and
 * vaccines (name,batch,expiration, available doses). IAED 2024/2025
 * @file: vaccines.h 
 * @author: ist1114049 (Marta Mendes)
 */
#pragma once

#define MAX_NAME   51
#define MAX_BATCH   21
#define MAX_VACCINE 1000
#define MAX_BUF    65535

/**
 * @struct vaccine
 * Represents a vaccine (name, batch, expiration, available doses, number of applications)
 */
typedef struct vaccine{
    /**Name for the vaccine */
    char *vac_name;
    /**Unique batch number for the vaccine */
    char *batch;
    /**Vaccine's expiration date */
    Date expiration;
    /**Number of available doses */
    int available_doses;
    /**Counter for the number of applications*/
    int app_num;
} Vaccine;


/**
 * @struct inoculation
 * Represents the inoculation (patient name, batch, application date)
 */
typedef struct inoculation{
    /**Patient's name*/
    char *username;  
    /**Batch number from the vaccine struct*/   
    Vaccine *batch;
    /**Application date*/
    Date date_ap;
} Inoculation;

/* Validations */
int valid_vac_name(char *s);
int valid_batch(char *s);
int valid_username(char *s);

/* Vaccines */
void sort_vaccines(Vaccine vaccines[], int n);
int batch_exists(Vaccine vaccines[], int n, const char *batch);
Vaccine *find_available_vaccine(Vaccine *vac, int n, const char *vac_name, Date today);
Vaccine *find_vaccine_by_name(Vaccine *vac, int n, const char *name);

/* Inoculations */
int already_vaccinated_today(Inoculation *inoc, int n, const char *user, const char *vac, Date date);
int add_inoculation(Inoculation **inoc, int *count, const char *user, Vaccine *batch, Date date);
int should_remove_inoc(Inoculation *inoc, const char *username, int read, Date date, const char *batch);
int remove_matching_inoculations(Inoculation *inoc_list, int *num_inoc, const char *username,
    int read, Date date, const char *batch);
void sort_inoculations_by_date(Inoculation *inoculations, int num_inoculations);


