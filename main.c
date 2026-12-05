#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "card.h"
#include "player.h"
#include "game.h"



//Main function
int main ()
{
	//Create an arry to store 32 cards
	Card deck[TOTAL_CARDS];

	//Create four players
	Player players[4];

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
	
	int deckposition = distributeFirstCards(deck, players);

	printf ("\nFrist distribution completed.\n");
	printf ("\nDeck position : %d\n", deckposition);

	//Display each players card count
	
	for (int j = 0; j < 4; j++)
	{
		printf("Players %d : %d card\n", j + 1, players[j].cardCount);
	}

	//Display the player1(human player) initial four cards
	
	displayHand(players[0]);

	//Trump selection
	
        int trumpSuit = selectTrump();
	
	//Stop the game if the input is invalid
	
	if (trumpSuit == -1)
	{
		return 0;
	}

	//Display the selected trump suit
	
	displayTrump(trumpSuit);

	//Distribute the remaining four cards
	
	deckposition = distributeRemainingCards(deck, players);

	printf ("\nRemaining distribution completed. \n");
	printf ("\nDeck position : %d\n", deckposition);

	//Display the player1's (human player) complete hand
	
	displayHand(players[0]);


	return 0;
}
