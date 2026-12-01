#include <stdio.h>
#include <stdlib.h>
#include "card.h"

//create all 32 cards

void createDeck(Card deck[])
{
	int i = 0;

	// Create 4 suits
	
	for (int suit = 0; suit <4; suit ++)
	{
		//craete card ranks from 7 t0 14
		for (int rank = 7; rank <=14; rank ++)
		{
			deck[i].rank = rank;
			deck[i].suit = suit;

			//Move to next card position

			i++;
		}
	}
}

// Shuffle the card deck

void shuffleDeck(Card deck[])
{
	Card temp;
	int j;

	//Randomly swap card positions
	for (int i = TOTAL_CARDS - 1; i > 0; i--)
	{
		j = rand() % (i + 1);

		// swap to cards

		temp = deck[i];
		deck[i] = deck [j];
		deck [j] = temp;

	}
}

//Display one card 

void showCard(Card card)
{
	//card rank names
	
	const char *ranks[] =
	{
		"7", "8", "9", "10", "J", "Q", "K", "A"
	};

	//Card suit names
	

	const char *suits[] =
	{
		"Hearts", "Diamonds", "Clubs", "Spades"
	};

	//Display card details
	
	printf ("%s of %s\n",
	       ranks[card.rank - 7],
	       suits[card.suit]);
}
			
