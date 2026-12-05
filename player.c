#include <stdio.h>
#include "player.h"

//Display the player cards  in his hand

void displayHand (Player player)
{
	printf("\nYour Cards [%d]:\n", player.cardCount);
	printf("\n");

	//Loop for the avilable cards
	
	for (int i = 0; i < player.cardCount; i++)
	{
		// card selection number
		printf ("%d. ", i + 1);

		//Card rank and suit
		showCard(player.hand[i]);

	        printf("\n");

	}

}
