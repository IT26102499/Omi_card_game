#include <stdio.h>
#include <stdlib.h>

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

//Determine the winner of a trick

int trickWinner(Card playedCards[], int leadingSuit, int trumpSuit)
{
	int winner = 0;
        
	//Compare thr remaing three cards
	for (int i = 1; i < 4; i++)
	{
		//check the current card is a trump card
		if (playedCards[i].suit == trumpSuit)
		{
			if(playedCards[winner].suit != trumpSuit)
			{
				winner = i;
			}
                        //Compare two trump cards
			else if (playedCards[i].rank > playedCards[winner].rank)
			{
				winner = i;
			}
		}
                
		//Compare leading suit cards
		else if (playedCards[i].suit == leadingSuit && playedCards[winner].suit != trumpSuit)
		{
			if (playedCards[i].rank > playedCards[winner].rank)
			{
				winner = i;
			}
		}
	}

	return winner;
}

//Valid cards select form computer player
int computerCard(Player player, int leadingSuit)
{
	int vPositions [HAND_SIZE];
	int vCount = 0;
        
	//Check valid card positions
	for (int i = 0; i < player.cardCount; i ++)
	{
		if (validCard(player, i, leadingSuit) == 1)
		{
			vPositions[vCount] = i;
			vCount ++;
		}
	}

        //Check the  valid cards
	if (vCount == 0)

	{
		return -1;
	}

	//Select a valid card position randomly
	int  randomCard = rand () % vCount;

	return vPositions[randomCard];
}

//Computer player card strategy

int partnerCard (Player player, int leadingSuit, int winingPlayer)
{
	//Selected card position
	int selectedPosition = -1;

	//Check all cards in player's hand
	for (int i = 0; i < player.cardCount; i++)
	{
		//Skip invalid cards
		if(validCard(player, i, leadingSuit) == 0)
		{
			continue;
		}
                
		//select first valid card
		if (selectedPosition == -1)
		{
			selectedPosition = i;
		}

                //lowest rank when the human is wining
		else if (winingPlayer == 0 && player.hand [i].rank < player.hand[selectedPosition].rank)
		{
			selectedPosition = i;
		}
                
		//Highest rank when the human is wining
		else if (winingPlayer != 0 && player.hand[i].rank > player.hand[selectedPosition].rank)
		{
			selectedPosition = i;
		}
	}
	return selectedPosition;
}

//Computer opponent stratergy

int opponentCard(Player player, int leadingSuit, int winingPlayer)
{
	int selectedPosition = -1;

	for (int i = 0; i < player.cardCount; i++)
	{
		//Skip invalid cards
		if (validCard(player, i, leadingSuit) == 0)
		{
			continue;
		}
		
		//First valid card

		if (selectedPosition == -1)
		{
			selectedPosition = i;
		}

		//Lowest rank when the same team is winning
		else if (winingPlayer == 1 || winingPlayer == 3)
		{
			if (player.hand [i].rank < player.hand[selectedPosition].rank)
			{
				selectedPosition = i;
			}
		}

		//Highest rank otherwise
		else if (player.hand[i].rank > player.hand[selectedPosition].rank)
		{
			selectedPosition = i;
		}
	}

	return selectedPosition ;
}
