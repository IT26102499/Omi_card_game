#include <stdio.h>
#include "game.h"

//Trump select by human player

int selectTrump ()
{
	int choice = 0;

        //Repeat until a valid suit is selected
	      
 	while (choice < 1 || choice > 4)
	{
                //Trump selection menu

		printf("\nSelect Trump Suit:\n");
		printf ("1. Clubs\n");
		printf ("2. Diamonds\n");
		printf ("3. Hearts\n");
		printf ("4. Spades\n");

                //Get player's choice

		printf ("Enter your choice : ");

		if (scanf ("%d", &choice) != 1)
		{
			printf ("Invalid input. Exiting game.\n");

			return -1;
		}

		//Error for an invalid choice
                
		if (choice < 1 || choice > 4)
		{
			printf ("Invalid choice. Try again.\n");
		}
	}

	//Return the selected trump suit
	
	return choice -1;
}

//Display the selected trump suit: ");

void displayTrump (int trumpSuit)
{
	printf("\n Selected Trump Suit : ");

	switch (trumpSuit)
	{
		case 0:
			printf("Clubs\n");
			break;

		case 1:
			printf("Diamonds\n");
			break;

		case 2:
			printf("Hearts\n");
			break;

		case 3:
			printf ("Spades\n");
			break;

		default:
			printf ("Invalid Suit\n");

	}
}

//Select trump for the computer player

int selectComputerTrump (Player player)
{
	//Store the number of cards in each  suit
	
	int suitCount[4] = {0,0,0,0};

	//Store the selected trump suit
	
	int trumpSuit = 0;

	//Count the cards in each suit
	
	for (int i = 0; i < player.cardCount; i++)
	{
		int suit = player.hand [i].suit;

		suitCount[suit]++;
	}

	//Highest card count in hand
	
	for (int i = 1; i < 4; i++)
	{
		if (suitCount[i] > suitCount[trumpSuit])
		{
			trumpSuit = i;
		}
	}

	//Return trump suit
	
	return trumpSuit;
}

//Check whether the player has that given card

int findCard(Player player, int suit)
{
	//check all cards in player's hand
	
	for (int i = 0; i < player.cardCount; i++)
	{
		if (player.hand[i].suit == suit)
		{
			return 1;
		}
	}


	
	return 0;
}

//Validate the selected card

int validCard(Player player, int cardposition, int leadingSuit)
{
	//Check the card position is valid
	
	if (cardposition < 0 || cardposition >= player.cardCount)
	{
		return 0;
	}
        
	if (leadingSuit == -1)
	{
		return 1;
	}
        
	//Get the suit value from the player selected
	int suitSelect = player.hand[cardposition].suit;

        
	if (suitSelect == leadingSuit)
	{
		return 1;
	}
       
       	//Reject other suits if player has leading suit
	if (findCard(player, leadingSuit) == 1)
	{
		return 0;
	}

	return 1;
}

