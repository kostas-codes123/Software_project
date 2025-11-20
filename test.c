/*
    Number Plate Generation – Test Harness (single C file)

    HOW TO USE THIS FILE
    --------------------
    1. Replace the bodies of the THREE placeholder functions:
         - compute_age_identifier(...)
         - generate_random_letters(...)
         - generate_plate(...)
       with YOUR OWN implementations for the assignment.

    2. Compile and run. The program will:
         - Test your age identifier logic.
         - Test your plate formatting and letter rules.
         - Show PASS / FAIL messages for each test.

    ASSUMPTIONS USED BY THIS TEST HARNESS
    -------------------------------------
    1. Date format: DD/MM/YYYY (e.g. 04/07/2019 means 4th July 2019).
    2. Plate format (expected):
           MemoryTag  Age  RandomLetters
           "LLDD LLL"
       Example: "PJ75 STC"
       - L = uppercase letter A–Z
       - D = digit 0–9
       - Space between age and final 3 letters.
       - Total length including space = 8 characters + '\0' terminator.
    3. Random letters:
       - Must be uppercase A–Z.
       - Must NOT include 'I' or 'Q'.
       - Exactly 3 letters.
    4. Age identifier:
       - We DO NOT encode the rule here; we only hard-code *expected*
         age identifiers for specific test dates.

       From the brief and examples, we pre-calculated:
         - 04/07/2019  -> 19
         - 23/01/2003  -> 52
         - 30/05/2032  -> 32
         - 21/10/2025  -> 75 (given example "PJ75 STC")
         - And some extra edge cases (see below).

    5. Uniqueness across executions:
       - This harness does NOT test "never reuse a plate across runs".
         You must implement persistence yourself (e.g. a file of used plates).
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "C:\Software_project\plate.h"


/* ------------------ Test Infrastructure ------------------ */

typedef struct {
    const char *name;
    const char *memory_tag;
    Date        date;
    int         expected_age;
} PlateTestCase;

/* Small helper to print a Date neatly */
void print_date(Date d)
{
    printf("%02d/%02d/%04d", d.day, d.month, d.year);
}

/* Validate that the 3 random letters follow the rules:
 *  - uppercase A–Z
 *  - not 'I' or 'Q'
 */
int validate_letters_3(const char letters[4])
{
    int i;
    for (i = 0; i < 3; ++i) {
        char c = letters[i];
        if (c < 'A' || c > 'Z') {
            return 0;
        }
        if (c == 'I' || c == 'Q') {
            return 0;
        }
    }
    if (letters[3] != '\0') {
        return 0;
    }
    return 1;
}

/* Validate a full plate string against one test case */
int validate_plate_against_test(const PlateTestCase *tc, const char *plate)
{
    int ok = 1;
    size_t len = strlen(plate);

    printf("  Plate generated: \"%s\"\n", plate);

    if (len != 8) {
        printf("    [FAIL] Plate length is %zu, expected 8.\n", len);
        ok = 0;
    }

    if (len >= 2) {
        if (plate[0] != tc->memory_tag[0] || plate[1] != tc->memory_tag[1]) {
            printf("    [FAIL] Memory tag mismatch. Expected \"%s\" at start.\n",
                   tc->memory_tag);
            ok = 0;
        }
    } else {
        printf("    [FAIL] Plate too short to contain memory tag.\n");
        ok = 0;
    }

    if (len >= 4) {
        if (!isdigit((unsigned char)plate[2]) ||
            !isdigit((unsigned char)plate[3])) {
            printf("    [FAIL] Age identifier characters are not both digits.\n");
            ok = 0;
        } else {
            int age_from_plate = (plate[2] - '0') * 10 + (plate[3] - '0');
            if (age_from_plate != tc->expected_age) {
                printf("    [FAIL] Age identifier %02d does not match expected %02d.\n",
                       age_from_plate, tc->expected_age);
                ok = 0;
            }
        }
    } else {
        printf("    [FAIL] Plate too short to contain age identifier.\n");
        ok = 0;
    }

    if (len >= 5) {
        if (plate[4] != ' ') {
            printf("    [FAIL] Missing space after age identifier (expected ' ').\n");
            ok = 0;
        }
    } else {
        printf("    [FAIL] Plate too short to contain space and letters.\n");
        ok = 0;
    }

    if (len >= 8) {
        char letters[4];
        letters[0] = plate[5];
        letters[1] = plate[6];
        letters[2] = plate[7];
        letters[3] = '\0';

        if (!validate_letters_3(letters)) {
            printf("    [FAIL] Random letters \"%s\" are invalid (must be A–Z, not I/Q).\n",
                   letters);
            ok = 0;
        }
    }

    if (ok) {
        printf("    [PASS] Plate format, memory tag, age identifier and letters look OK.\n");
    }

    return ok;
}

/* ------------------ Specific Test Sets ------------------ */

void run_age_identifier_tests(void)
{
    /* Pre-calculated expected ages based on the brief and example */
    PlateTestCase age_tests[] = {
        /* Required test cases from the brief */
        { "Brief: YC 04/07/2019", "YC", {  4,  7, 2019 }, 19 },
        { "Brief: LT 23/01/2003", "LT", { 23,  1, 2003 }, 52 },
        { "Brief: FF 30/05/2032", "FF", { 30,  5, 2032 }, 32 },

        /* Example from problem statement */
        { "Example: PJ 21/10/2025", "PJ", { 21, 10, 2025 }, 75 },

        /* Extra edge cases you can use to check your logic */
        { "Edge: 01/03/2018", "AA", {  1,  3, 2018 }, 18 }, /* March 2018 */
        { "Edge: 31/08/2018", "BB", { 31,  8, 2018 }, 18 }, /* August 2018 */
        { "Edge: 01/09/2018", "CC", {  1,  9, 2018 }, 68 }, /* September 2018 */
        { "Edge: 28/02/2019", "DD", { 28,  2, 2019 }, 68 }, /* Feb 2019 (previous year logic) */
        { "Edge: 01/01/2018", "EE", {  1,  1, 2018 }, 67 }, /* Jan 2018 */
    };

    int num_tests = (int)(sizeof(age_tests) / sizeof(age_tests[0]));
    int i;
    int passed = 0;

    printf("==== Age Identifier Tests ====\n");

    for (i = 0; i < num_tests; ++i) {
        const PlateTestCase *tc = &age_tests[i];
        int got = compute_age_identifier(tc->date);

        printf("[%d] %s – Date ", i + 1, tc->name);
        print_date(tc->date);
        printf("\n");
        printf("    Expected age: %02d, Got: %02d\n", tc->expected_age, got);

        if (got == tc->expected_age) {
            printf("    [PASS]\n\n");
            ++passed;
        } else {
            printf("    [FAIL]\n\n");
        }
    }

    printf("Age identifier: %d/%d tests passed.\n\n", passed, num_tests);
}

void run_random_letters_tests(void)
{
    int i;
    int all_ok = 1;

    printf("==== Random Letters Tests ====\n");
    printf("(Note: These tests just check basic rules, not randomness quality.)\n");

    for (i = 0; i < 5; ++i) {
        char letters[4];
        generate_random_letters(letters);

        printf("  Call %d: \"%s\"\n", i + 1, letters);

        if (!validate_letters_3(letters)) {
            printf("    [FAIL] Letters are not valid.\n");
            all_ok = 0;
        } else {
            printf("    [PASS] Letters are valid (3 chars, A–Z, no I/Q).\n");
        }
    }

    if (all_ok) {
        printf("Random letters: All basic checks passed.\n\n");
    } else {
        printf("Random letters: Some checks FAILED – review your implementation.\n\n");
    }
}

void run_plate_generation_tests(void)
{
    PlateTestCase plate_tests[] = {
        /* Required from brief */
        { "Brief: YC 04/07/2019", "YC", {  4,  7, 2019 }, 19 },
        { "Brief: LT 23/01/2003", "LT", { 23,  1, 2003 }, 52 },
        { "Brief: FF 30/05/2032", "FF", { 30,  5, 2032 }, 32 },

        /* Example from problem */
        { "Example: PJ 21/10/2025", "PJ", { 21, 10, 2025 }, 75 },
    };

    int num_tests = (int)(sizeof(plate_tests) / sizeof(plate_tests[0]));
    int i;
    int passed = 0;

    printf("==== Full Plate Generation Tests ====\n");

    for (i = 0; i < num_tests; ++i) {
        const PlateTestCase *tc = &plate_tests[i];
        char plate[9];

        printf("[%d] %s\n", i + 1, tc->name);
        printf("  Memory tag: %s, Date: ", tc->memory_tag);
        print_date(tc->date);
        printf("\n");

        generate_plate(tc->memory_tag, tc->date, plate);

        if (validate_plate_against_test(tc, plate)) {
            ++passed;
        }

        printf("\n");
    }

    printf("Plate generation: %d/%d tests passed on basic checks.\n\n", passed, num_tests);

    /* Optional: attempt to generate multiple plates for same input and
       check they are not all identical (very basic uniqueness check). */
    {
        char previous[9] = {0};
        char current[9];
        int j;
        int all_same = 1;

        printf("Additional uniqueness sanity check (single run):\n");
        printf("  Generating 5 plates for memory tag \"%s\" on ", plate_tests[0].memory_tag);
        print_date(plate_tests[0].date);
        printf("\n");

        for (j = 0; j < 5; ++j) {
            generate_plate(plate_tests[0].memory_tag, plate_tests[0].date, current);
            printf("    #%d: %s\n", j + 1, current);
            if (j > 0 && strcmp(current, previous) != 0) {
                all_same = 0;
            }
            strcpy(previous, current);
        }

        if (all_same) {
            printf("  [WARN] All 5 plates are identical in this run.\n");
            printf("        This might mean your randomisation or uniqueness logic is weak.\n");
        } else {
            printf("  [INFO] At least some plates differ in this run.\n");
        }
        printf("\n");
    }
}

/* ------------------ main ------------------ */

int main(void)
{
    /* You may choose to seed the RNG here if your implementation uses rand(). */
    /* Example:
       srand((unsigned int)time(NULL));
       (Remember to #include <time.h> if you do this.)
    */

    run_age_identifier_tests();
    run_random_letters_tests();
    run_plate_generation_tests();

    return 0;
}
