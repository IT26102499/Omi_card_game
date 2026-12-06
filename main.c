#include <stdlib.h>
#include <time.h>
#include "game.h"

int main(void)
{
    // Initialize the random number generator
    srand(time(NULL));

    // Display the main menu
    mainMenu();

    return 0;
}
