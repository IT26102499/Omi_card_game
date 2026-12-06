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

// select card human player hand

int cardSelect(Player player)
{
	int choice = 0;

        // Repeat until valid card number 
	while (choice < 1 || choice > player.cardCount)
	{
		printf("\n Pick a card : ");

                // check the input is an integer
		if (scanf("%d", &choice) != 1)
		{
			printf("Invalid input. Exiting game. \n");

			return -1;
		}
                
		//Check the card number is valid
		if (choice < 1 || choice > player.cardCount)
		{
			printf("Invalid choice. Try again.\n");

		}
	}

        // Return the selected card index
	return choice -1;
	
}

