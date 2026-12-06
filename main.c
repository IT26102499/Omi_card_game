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

	//Initialize players in the game
	
	initializeplayers(players);

	//Distribute the first four cards
	
	int deckposition = distributeFirstCards(deck, players);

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

	//Display human player all eight cards
	
	displayHand(players[0]);

	//Select a card to play
	
	int cardposition = cardSelect(players[0]);

	if (cardposition == -1)
	{
		return 0;
	}
        
	//Set a leading suit 

	int leadingSuit = -1;

	// Repeat unlit valid card is selected
	
	while (validCard(players[0], cardposition, leadingSuit) == 0)
	{
		printf("\nIN=nvalid Crad \n");

		cardposition = cardSelect(players[0]);

		if (cardposition == -1)
	       	{
			return 0;
		}
        }

       //Display the selected card

       printf ("\nSelected Card :");

       showCard(players[0].hand[cardposition]);

       //Remove the player card

       players[0] = cardRemove(players[0], cardposition);

       //Display the remaining cards

       printf("\nRemaining Cards :\n");

       displayHand(players[0]);

       return 0;


}
