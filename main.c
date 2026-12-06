#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "game.h"

int main(void)
{
    // Initialize the random number generator
    srand(time(NULL));

    printf("\n====== OMI CARD GAME ======\n");

    // Start the Omi match
    playMatch();

    return 0;
}
