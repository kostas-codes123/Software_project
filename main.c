#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "plate.h"

int main(void) {
    /* Seed random generator once (for later use) */
    srand((unsigned) time(NULL));

    printf("Number plate project starting...\n");

    /* For now, just call generate_plate once */
    generate_plate();

    return 0;
}
