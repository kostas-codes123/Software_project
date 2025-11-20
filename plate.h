#ifndef PLATE_H
#define PLATE_H


/* ------------------ Types ------------------ */

typedef struct {
    int day;
    int month;
    int year;
} Date;

/* Function prototypes will go here */
int compute_age_identifier(Date d);
void generate_random_letters(char out[4]);
void generate_plate(const char *memory_tag, Date reg_date, char out[9]);

#endif
