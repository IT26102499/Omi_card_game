#include <stdio.h>
#include "file.h"
#include "player.h"

//Save the partner's card to a file

void saveCards(Player player)
{
	FILE *fp = fopen("partner_cards.txt","w");

	//Check whether the file opened successfully
	
	if (fp == NULL)
	{
		printf("Unable to open partner card file.\n");
		
		return ;

	}

	//Write the number of cards
	fprintf(fp, "%d\n", player.cardCount);

	//Write the rank and suit of each card
	
	for (int i = 0; i < player.cardCount; i++)
	{
		fprintf(fp, "%d %d\n",player.hand[i].rank,player.hand[i].suit);
	}
	
	fclose(fp);
}

//Read the partner's card from a file

Player loadCards (void)
{
	Player player = {0};

	FILE *fp = fopen("partner_cards.txt", "r");

	if (fp == NULL)
	{
		printf("Unable to read partner cards file.\n");

		return player;
	}

	//Read the number of cards
	
	if (fscanf(fp, "%d", &player.cardCount) != 1 || player.cardCount < 0 || player.cardCount > HAND_SIZE)
	{
		player.cardCount = 0;

		fclose(fp);

		return player;
	}

	//Read the rank and suit of each card
	
	for (int i = 0; i < player.cardCount; i++)
	{
		if(fscanf(fp, "%d %d", &player.hand[i].rank, &player.hand[i].suit) != 2)
		{
			player.cardCount = 0;
			break;
		}
	}

	fclose (fp);

	return player;
}

//Remove a played card and update 

Player updateCards (Player player, int cardposition)
{
	//Remove the selected card
	player = cardRemove(player, cardposition);
	
	//Save the remaining cards
	
	saveCards(player);

	return player;
}
	
