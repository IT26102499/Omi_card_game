#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "card.h"



//Main function
int main ()
{
	//Create an arry to store 32 cards
	Card deck[TOTAL_CARDS];

	//Create four players
	Player players[4];

	//Store the dexk position
	int deckposition = 0;

        //Set random number seed
	srand(time(NULL));

        //Create all 32 cards
	createDeck(deck);

	//Shuffle all cards
	shuffleDeck(deck);

	//Display all cards
	printf("\n====== OMI CARD DECK ======\n\n");

	for (int i = 0; i < TOTAL_CARDS; i++)
	{
		printf ("%d. ", i + 1);

		showCard(deck[i]);

	}

	//Initialize players in the game
	
	initializeplayers(players);

	//Distribute the first four cards
	
	deckposition = distributeFirstCards(deck, players);

	printf ("\nFrist distribution completed.\n");
	printf ("Deck position : %d\n", deckposition);

	//Display each players card count
	
	for (int j = 0; j < 4; j++)
	{
		printf("Players %d : %d card\n", j + 1, players[j].cardCount);
	}

	printf("Deck position : %d\n", deckposition);

	//Trump selection
	
	printf("\n --Trump Selection --\n");

	//Distribute the remaining four cards
	
	deckposition = distributeRemainingCards(deck, players);

	printf ("\nRemaining distribution completed. \n");

	//Display all players hand for testing
	
	for (int j = 0; j < 4; j++)
	{
		printf("\nPlayer %d (%d cards): \n", j + 1, players[j].cardCount);

		for(int i = 0; i < players[j].cardCount; i++)
		{
			printf("%d. ", i + 1);

			showCard(players[j].hand[i]);

			printf ("\n");
		}
	}


	return 0;
}
