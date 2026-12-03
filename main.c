#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "card.h"


//Main function
int main ()
{
	//Create an arry to store 32 cards
	Card deck[TOTAL_CARDS];

        //Set random number seed
	srand(time(NULL));

        //Create all 32 cards
	createDeck(deck);

	//Shuffle all cards
	shuffleDeck(deck);

	//Display all cards
	printf("\n====== OMI CARD DECK ======\n\n");

	for (int i=0; i < TOTAL_CARDS; i++)
	{
		printf ("%d. ", i + 1);

		showCard(deck[i]);

	}

	return 0;
}

