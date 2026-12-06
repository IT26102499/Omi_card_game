#include <stdio.h>
#include <stdlib.h>

#include "game.h"
#include "player.h"
#include "file.h"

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

//Find the current winning card

int currentTrickWinner (Card playedCards[], int playedCount, int trumpSuit)
{
	if (playedCount == 0)
	{
		return -1;
	}

	int winner = 0;

	for (int i = 1; i < playedCount; i++)
	{
		//A trump card beats a non trump card
		if (playedCards[i].suit == trumpSuit && playedCards[winner].suit != trumpSuit)
		{
			winner = i;
		}

		//Compare cards of the same suit

		else if (playedCards[i].suit == playedCards[winner].suit && playedCards[i].rank > playedCards [winner].rank)
		{
			winner = i;
		}
	}
	
	return winner;
}

//Manage one complete trick

int playTrick(Player players [], int leader, int trumpSuit)
{
	Card playedCards[4];

	int leadingSuit = -1;
	int winingPlayer = -1;
        
	//All four players to play a card
	for (int i = 0; i < 4; i ++)
	{
		int currentPlayer = (leader + i) % 4;
		int cardposition = -1;

		printf ("\nPlayer %d's Turn\n", currentPlayer + 1);

		//Human player
		if (currentPlayer == 0)
		{
			displayHand(players[0]);

			cardposition = cardSelect(players[0]);

			if (cardposition == -1)
			{
				return -1;
			}

			//Repeat until a valid catd is selected

			while (validCard(players[0], cardposition, leadingSuit) == 0)
			{
				printf("\nInvalid Card. Try again.\n");

				cardposition = cardSelect(players[0]);

				if (cardposition == -1)
				{
					return -1;
				}
			}
		}

		//Computer partner

		else if (currentPlayer == 2)
		{
			//loard partner cards
			players[2] = loadCards ();
			
			//Select a partner card

			cardposition = partnerCard (players[2], leadingSuit, winingPlayer);
		}

		//Computer opponents
		
		else
		{
			cardposition = opponentCard(players[currentPlayer], leadingSuit, winingPlayer);
		}

		//Check the selected card position

		if (cardposition < 0 || cardposition >= players[currentPlayer].cardCount)
		{
			return -1;
		}

		//Store the played card

		playedCards[i] = players[currentPlayer].hand[cardposition];

		//Set leading suit using the first card

		if (i == 0)
		{
			leadingSuit = playedCards[i].suit;
		}

		//Display the played card

		printf("Played Card : ");
		showCard(playedCards [i]);

		//Remove the played card and update the partner file

		if (currentPlayer == 2)
		{
			players[2] = updateCards(players[2], cardposition);
		}
		else
		{

			players[currentPlayer] = cardRemove(players[currentPlayer], cardposition);
		}

		//Find the current winning card

		int winner = trickWinner(playedCards, i + 1, trumpSuit);

		//Find the actual wining player
		winingPlayer = (leader + winner ) %4;
	}

	//Find the final trick winner
	
	int winner = trickWinner(playedCards, leadingSuit, trumpSuit);

	int gameWinner = (leader + winner) % 4;

	printf ("\nTrick Winner : Player %d\n", gameWinner + 1);

	return gameWinner;
}

// Manage all eight tricks in a deal
int playDeal(Player players[], int leader, int trumpSuit)
{
    int team1Tricks = 0;
    int team2Tricks = 0;

    // Play eight tricks
    for (int i = 0; i < HAND_SIZE; i++)
    {
        printf("\n====== TRICK %d ======\n", i + 1);

        int gameWinner = playTrick(players, leader, trumpSuit);

        // Check for errors
        if (gameWinner == -1)
        {
            return -1;
        }

        // Update team trick counts
        if (gameWinner == 0 || gameWinner == 2)
        {
            team1Tricks++;
        }
        else
        {
            team2Tricks++;
        }

        // Set the next leading player
        leader = gameWinner;

        // Display current trick counts
        printf("\nTeam 1 Tricks: %d\n", team1Tricks);
        printf("Team 2 Tricks: %d\n", team2Tricks);
    }

    // Display the deal results
    printf("\n====== DEAL RESULTS ======\n");

    printf("Team 1 Tricks: %d\n", team1Tricks);
    printf("Team 2 Tricks: %d\n", team2Tricks);

    return team1Tricks;
}
