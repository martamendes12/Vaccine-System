/** 
 * Main function and commands
 * IAED 2024/2025
 * @file: inocaux.c 
 * @author: ist1114049 (Marta Mendes)
 */


#include "errors.h"
#include "dates.h"
#include "vaccines.h"


/**
 * @struct System
 * Represents the system as a whole, including all stored vaccines, 
 * inoculations, the current date, language setting, and counters.
 */
typedef struct{
    /**Array of all registered vaccines*/
    Vaccine vac[MAX_VACCINE];
    //**Pointer to the dynamic array of inoculations */
    Inoculation *inoc;
    /**Current date initilized in main as 01-01-2025 */
    Date current_date;
    /**Defined language (0 = Portuguese, 1 = English) */
    int lang;
    /**Counter for the number of registered vaccines */
    int cont_vac;
    /**Counter for the number of registered inoculations */
    int cont_inoc;
} System;


/**
 * Adds a new vaccine batch to the system after validating the input.
 * 
 * vaccine name can't start with a lowecase letter
 * 
 * @param sys Pointer to the System structure containing vaccine data.
 * @param buf Input command in the format: "c BATCH_NAME VACCINE_NAME DD-MM-YYYY DOSES".
 * @return None
 */
void create_batch(System *sys, char buf[]) {
    char batch_temp[MAX_BUF], name_temp[MAX_BUF];
    Date date;
    int doses;

    /* Read input data */
    sscanf(buf, "c %s %d-%d-%d %d %s", batch_temp, &date.day, &date.month, &date.year, &doses, name_temp);

    /* Check for maximum vaccine limit */
    if (sys->cont_vac >= MAX_VACCINE) {
        printf("%s\n", sys->lang ? EVACINAMAXPT : EVACINAMAX);
        return;
    }

    /* Check for duplicate batch */
    if (batch_exists(sys->vac, sys->cont_vac, batch_temp)) {
        printf("%s\n", sys->lang ? ELOTEDUPPT : ELOTEDUP);
        return;
    }

    /* Validate batch, vaccine name, date, and doses */
    if (!valid_batch(batch_temp)) {printf("%s\n", sys->lang ? ELOTEINVPT : ELOTEINV); return;}
    if (!valid_vac_name(name_temp)) { printf("%s\n", sys->lang ? ENOMEINVPT : ENOMEINV); return; }
    if (!valid_date(date.day, date.month, date.year) || compare_date(date, sys->current_date) < 0) {
        printf("%s\n", sys->lang ? EDATAINVPT : EDATAINV); return;
    }
    if (doses <= 0) { printf("%s\n", sys->lang ? EDOSEINVPT : EDOSEINV); return; }

    if (name_temp[0] >= 'a' && name_temp[0] <= 'z') {
        printf("%s\n", ENOMELOWER);
        return;
    }

    /* Insert vaccine into system */
    Vaccine *v = &sys->vac[sys->cont_vac++];
    v->vac_name = strdup(name_temp);
    v->batch = strdup(batch_temp);
    v->expiration = date;
    v->available_doses = doses;

    /* Print confirmation */
    printf("%s\n", batch_temp);
}


/**
 * Lists vaccines, either all or filtered by name, with their details.
 * If the command contains arguments, it lists specific vaccines by name.
 * If no arguments are provided, it lists all vaccines.
 * 
 * @param sys Pointer to the System structure containing system data.
 * @param buf Input command, which may include vaccine names to filter.
 * @return None
 */
void lists_vaccines(System *sys, char buf[]) {
    char *token;

    sort_vaccines(sys->vac, sys->cont_vac);

    if (buf[1] != '\0' && buf[2] != '\0') {
        token = strtok(buf + 2, " \n");
        while (token != NULL) {
            Vaccine *v = find_vaccine_by_name(sys->vac, sys->cont_vac, token);
            if (v) {
                printf("%s %s %02d-%02d-%04d %d %d\n",
                       v->vac_name, v->batch,
                       v->expiration.day, v->expiration.month, v->expiration.year,
                       v->available_doses, v->app_num);
            } else {
                printf("%s: %s\n", token, sys->lang ? ENAVACPT : ENAVAC);
            }
            token = strtok(NULL, " \n");
        }
    } else {
        for (int i = 0; i < sys->cont_vac; i++) {
            Vaccine *v = &sys->vac[i];
            printf("%s %s %02d-%02d-%04d %d %d\n",
                   v->vac_name, v->batch,
                   v->expiration.day, v->expiration.month, v->expiration.year,
                   v->available_doses, v->app_num);
        }
    }
}


/**
 * Applies a vaccine to a user by selecting an available vaccine batch.
 * The function first checks if the user has already been vaccinated today,
 * then it selects a valid vaccine and applies it, decreasing its available doses.
 * A new inoculation record is created for the user.
 * 
 * @param sys Pointer to the System structure containing system data.
 * @param buf Input command, which includes the user's name and vaccine name.
 * @return None
 */
void apply_vaccine(System *sys, char buf[]) {
    char username[MAX_BUF], vac_name[MAX_BUF];
    int lidos = sscanf(buf, "a \"%[^\"]\" %s", username, vac_name);
    if (lidos != 2) lidos = sscanf(buf, "a %s %s", username, vac_name);
    if (lidos != 2) return;

    if (already_vaccinated_today(sys->inoc, sys->cont_inoc, username, vac_name, sys->current_date)) {
        printf("%s\n", sys->lang ? EALRVACPT : EALRVAC);
        return;
    }

    Vaccine *selected = find_available_vaccine(sys->vac, sys->cont_vac, vac_name, sys->current_date);
    if (!selected) {
        printf("%s\n", sys->lang ? ENOSTOCKPT : ENOSTOCK);
        return;
    }

    if (!add_inoculation(&sys->inoc, &sys->cont_inoc, username, selected, sys->current_date)) return;

    selected->available_doses--;
    selected->app_num++;
    printf("%s\n", selected->batch);
}


/**
 * Removes a vaccine batch from the system or marks it as unavailable.
 * If no applications have been made from the batch, the batch isn't removed but it's doses are.
 * If applications have been made, the batch will have its available doses set to zero.
 * The function also prints the number of applications made with the batch.
 * 
 * @param sys Pointer to the System structure containing system data.
 * @param buf Input command, which includes the batch number to be removed.
 * @return None
 */

void remove_vaccine(System *sys, char buf[]) {
    char batch_remove[MAX_BATCH];
    int i, j, app = 0, found = 0;

    /* Read the batch number from the input */
    if (sscanf(buf, "r %s", batch_remove) != 1) return;

    /* Search for the batch in the vaccine list */
    for (i = 0; i < sys->cont_vac; i++) {
        if (strcmp(sys->vac[i].batch, batch_remove) == 0) {
            found = 1;

            /* Count how many times the batch has been used in inoculations */
            for (j = 0; j < sys->cont_inoc; j++) {
                if (sys->inoc[j].batch == &sys->vac[i]) {
                    app++;
                }
            }

            /* Update the application count for the batch */
            sys->vac[i].app_num = app;

            /* Set available doses to zero */
            sys->vac[i].available_doses = 0;

            /* Print the number of applications */
            printf("%d\n", app);
            return;
        }
    }

    /* If the batch was not found */
    if (!found) {
        printf("%s: %s\n", batch_remove, sys->lang ? ENABATCHPT : ENABATCH);
    }
}


/**
 * Removes inoculations from the system based on the given user, date, and optional batch.
 * The function supports three formats:
 * - d <user>                  : Remove all inoculations for the user.
 * - d <user> <date>           : Remove all inoculations for the user on the given date.
 * - d <user> <date> <batch>   : Remove the inoculation for the user, on the given date, and for the specific batch.
 * 
 * The function checks for the validity of the user, date, and batch before performing any removals.
 * It prints the number of inoculations that were removed.
 * 
 * @param sys Pointer to the System structure containing the system data.
 * @param buf Input command with the user, date, and optionally the batch to remove.
 * @return None
 */
void delete_inoculations(System *sys, char buf[]) {
    char arg1[MAX_BUF] = "", arg2[MAX_BUF] = "";
    Date date;
    int read;

    read = sscanf(buf, "d %s %d-%d-%d %s", arg1, &date.day, &date.month, &date.year, arg2);

    /* Validate username */
    if (!valid_username(arg1)) {
        printf("%s: %s\n", arg1, sys->lang ? ENAUSERPT : ENAUSER); return;
    }

    /* Check if user has inoculations */
    int found = 0;
    for (int i = 0; i < sys->cont_inoc; i++) {
        if (strcmp(sys->inoc[i].username, arg1) == 0) {
            found = 1; break;
        }
    }
    if (!found) {
        printf("%s: %s\n", arg1, sys->lang ? ENAUSERPT : ENAUSER); return;
    }

    /* Validate date if present */
    if (read >= 3 && (!valid_date(date.day, date.month, date.year) || 
                    compare_date(date, sys->current_date) > 0)) {
        printf("%s\n", sys->lang ? EDATAINVPT : EDATAINV); return;
    }

    /* Validate batch if present */
    if (read == 5 && (!valid_batch(arg2) || !batch_exists(sys->vac, sys->cont_vac, arg2))) {
        printf("%s: %s\n", arg2, sys->lang ? ENABATCHPT : ENABATCH); return;
    }

    /* Remove inoculations */
    int removed = remove_matching_inoculations(sys->inoc, &sys->cont_inoc, arg1, read, date, arg2);

    printf("%d\n", removed);
}


/**
 * Lists all inoculations, or inoculations of a specific user, sorted by date.
 * The function supports the following formats:
 * - u                         : Lists all inoculations in the system.
 * - u <user>                  : Lists all inoculations of the specified user.
 * 
 * The inoculations are sorted by the date of the vaccination in ascending order.
 * If the specified user has no inoculations, an error message is printed.
 * 
 * @param sys Pointer to the System structure containing the system data.
 * @param buf Input command with the username (optional).
 * @return None
 */
void user_inoculations(System *sys, char buf[]) {
    char username[MAX_BUF] = "";
    int lidos;

    /* Tenta ler o nome de usuário com aspas (para suportar espaços no nome) */
    lidos = sscanf(buf, "u \"%[^\"]\"", username);
    if (lidos != 1) {
        /* Caso contrário, tenta ler sem aspas */
        lidos = sscanf(buf, "u %s", username);
    }

    int found = 0;

    /* Ordena as inoculações por data */
    sort_inoculations_by_date(sys->inoc, sys->cont_inoc);

    /* Imprime as inoculações ou apenas as do usuário especificado */
    for (int i = 0; i < sys->cont_inoc; i++) {
        Inoculation *inoc = &sys->inoc[i];  // Acesso correto à memória dinâmica
        if (username[0] == '\0' || strcmp(inoc->username, username) == 0) {
            printf("%s %s %02d-%02d-%04d\n", inoc->username, inoc->batch->batch,
                   inoc->date_ap.day, inoc->date_ap.month, inoc->date_ap.year);
            found = 1;
        }
    }

    /* Se não encontrar inoculações para o usuário especificado */
    if (username[0] != '\0' && !found) {
        printf("%s: %s\n", username, sys->lang ? ENAUSERPT : ENAUSER);
    }
}


/**
 * Sets the system's current date after validating the input.
 * 
 * @param sys Pointer to the System structure containing system data.
 * @param buf Input command in the format: "t DD-MM-YYYY".
 * @return None
 */
void time_change(System *sys, char buf[]) {
    Date date;

    /* Try to read the date from input */
    sscanf(buf, "t %d-%d-%d", &date.day, &date.month, &date.year);

    /* Validate the date: must be valid and not earlier than current date */
    if (!valid_date(date.day, date.month, date.year) || compare_date(date, sys->current_date) < 0) {
        printf("%s\n", sys->lang ? EDATAINVPT : EDATAINV);
        return;
    }

    /* Update system's current date */
    sys->current_date = date;

    /* Print the updated current date */
    printf("%02d-%02d-%04d\n", sys->current_date.day, sys->current_date.month, sys->current_date.year);
}


/**
 * Changes the expiration date of a batch
 * 
 * @param sys Pointer to the System structure containing system data.
 * @param buf Input command in the format: "v BATCH DD-MM-YYYY".
 * @return None
 */
void comando_v(System *sys, char buf[]) {
    char batch[MAX_BUF];
    int d, m, y;
    int read = sscanf(buf, "v %s %d-%d-%d", batch, &d, &m, &y);

    if (read != 4) {
        printf("%s: %s\n", batch, ENABATCH);
        return;
    }

    Date new_date = {d, m, y};

    if (!valid_date(d,m,y) || compare_date(new_date, sys->current_date) < 0) {
        printf("%s\n", EDATAINV);
        return;
    }

    for (int i = 0; i < sys->cont_vac; i++) {
        if (strcmp(sys->vac[i].batch, batch) == 0) {
            sys->vac[i].expiration = new_date;
            printf("%d\n", sys->vac[i].available_doses);
            return;
        }
    }

    printf("%s: %s\n", batch, ENABATCH);
}



int main(int argc, char *argv[]) {
	char buf[MAX_BUF];
	System syst;
    
    syst.cont_vac = 0;
    syst.cont_inoc = 0;

    syst.current_date.day = 01;
    syst.current_date.month = 01;
    syst.current_date.year = 2025;

    if (argc > 1 && strcmp(argv[1], "pt") == 0)
        syst.lang = 1;
    else{
        syst.lang = 0;
    }
	while (fgets(buf, MAX_BUF, stdin))
    switch (buf[0]) {
        case 'q': return 0;
        case 'c': create_batch(&syst, buf); break;
        case 'l': lists_vaccines(&syst,buf); break;
        case 'a': apply_vaccine(&syst, buf); break;
        case 'r': remove_vaccine(&syst, buf); break;
        case 'd': delete_inoculations(&syst, buf); break;
        case 'u': user_inoculations(&syst, buf); break;
        case 't': time_change(&syst, buf); break;
        case 'v': comando_v(&syst, buf); break;
    }
	return 0;
}
