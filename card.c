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
		"Clubs", "Diamonds", "Hearts", "Spades"
	};

	//Display card details
	
	printf ("%s of %s\n",
	       ranks[card.rank - 7],
	       suits[card.suit]);
}

//Initialize players

void initializeplayers(Player players[])
{
	for (int i = 0; i < 4 ; i ++)
	{
		players[i].cardCount = 0;

	}
}

// Distribute cards to game players

int distributeCards(Card deck[], Player players[], int deckposition, int playercards)
{
	for (int round = 0; round < playercards; round ++)
	{
		for(int j = 0; j < 4; j ++)
		{
			//check the available space and cards
			if (deckposition >= TOTAL_CARDS || players[j].cardCount >= HAND_SIZE)
			{
				return deckposition;
			}

			//Find the next empty position in game

			int handposition = players[j].cardCount;

			//Copy the current deck card

			//Give the card to the player

			players[j].hand[handposition] = deck[deckposition];

			//Increse the player's card count

			players[j].cardCount++;

			//Move the next card

			deckposition ++;
		}
	}

	//Return the deck position
	
	return deckposition;
}

//Distribute the intial four card

int distributeFirstCards (Card deck [], Player players[])
{
	return distributeCards (deck, players, 0, 4);
}

//Distribute the remaining four cards

int distributeRemainingCards (Card deck [], Player players[])
{
	return distributeCards (deck, players, 16, 4);
}
