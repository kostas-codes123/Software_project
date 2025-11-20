#include <stdio.h>#
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "C:\Software_project\plate.h"

/* ------------------ PLACEHOLDER FUNCTIONS (YOU IMPLEMENT THESE) ------------------ */

/*
 * compute_age_identifier
 *
 * INPUT:  Date of registration.
 * OUTPUT: Integer age identifier, e.g. 19, 52, 32, 75...
 *
 * TODO: Implement according to the rules in your brief.
 */
int compute_age_identifier(Date d)
{
    /* TODO: Replace this stub with your real implementation. */
    (void)d; /* silence unused-parameter warning for now */
    printf("[STUB] compute_age_identifier called – returning 0 for now.\n");
    return 0;
}

/*
 * generate_random_letters
 *
 * OUTPUT: out[0..2] = random uppercase letters A–Z, EXCEPT 'I' and 'Q'
 *         out[3]    = '\0'
 *
 * TODO: Use rand() or your chosen approach. You may want to call srand()
 *       once in main() or inside another function.
 */
void generate_random_letters(char out[4])
{
    /* TODO: Replace this stub with your real implementation. */
    out[0] = 'A';
    out[1] = 'A';
    out[2] = 'A';
    out[3] = '\0';
    printf("[STUB] generate_random_letters called – returning \"AAA\" for now.\n");
}

/*
 * generate_plate
 *
 * INPUT:
 *   - memory_tag: 2-letter memory tag, e.g. "YC"
 *   - reg_date:   date of registration
 * OUTPUT:
 *   - out: a null-terminated string containing the plate in the form "LLDD LLL"
 *
 * REQUIREMENTS:
 *   - First 2 letters: memory_tag
 *   - Next 2 chars: digits of age identifier (from compute_age_identifier)
 *   - 1 space ' '
 *   - 3 random letters from generate_random_letters (or similar logic)
 */
void generate_plate(const char *memory_tag, Date reg_date, char out[9])
{
    /* TODO: Replace this stub with your real implementation. */
    (void)memory_tag;
    (void)reg_date;

    strcpy(out, "AA00 AAA");  /* placeholder plate */
    printf("[STUB] generate_plate called – returning \"%s\" for now.\n", out);
}
