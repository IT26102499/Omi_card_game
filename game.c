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

// Update team scores after a deal
void updateScores(int scores[], int team1Tricks,
                  int trumpSelector, int specialDeal)
{
    int winningTeam;
    int trumpTeam = trumpSelector % 2;
    int points;

    // Check for a draw
    if (team1Tricks == 4)
    {
        printf("\nDeal Draw!\n");
        return;
    }

    // Identify the winning team
    if (team1Tricks > 4)
    {
        winningTeam = 0;
    }
    else
    {
        winningTeam = 1;
    }

    // Calculate points
    if (specialDeal == 1)
    {
        points = 2;
    }
    else if (winningTeam == trumpTeam)
    {
        points = 1;
    }
    else
    {
        points = 2;
    }

    // Update the winning team's score
    scores[winningTeam] += points;

    // Display the deal winner and scores
    printf("\nTeam %d Wins the Deal!\n", winningTeam + 1);
    printf("Points Earned: %d\n", points);

    printf("\n====== TEAM SCORES ======\n");
    printf("Team 1: %d\n", scores[0]);
    printf("Team 2: %d\n", scores[1]);
}

// Manage a complete Omi match
void playMatch(void)
{
    Card deck[TOTAL_CARDS];
    Player players[4];

    int scores[2] = {0, 0};
    int trumpSelector = 0;
    int specialDeal = 0;
    int dealNumber = 1;

    // Continue until a team reaches 10 points
    while (scores[0] < 10 && scores[1] < 10)
    {
        printf("\n====== DEAL %d ======\n", dealNumber);

        // Prepare the deck and player hands
        createDeck(deck);
        shuffleDeck(deck);
        initializeplayers(players);

        // Distribute the first four cards
        distributeFirstCards(deck, players);

        int trumpSuit;

        printf("\nTrump Selector: Player %d\n",
               trumpSelector + 1);

        // Select the trump suit
        if (trumpSelector == 0)
        {
            displayHand(players[0]);
            trumpSuit = selectTrump();
        }
        else
        {
            trumpSuit = selectComputerTrump(
                players[trumpSelector]
            );
        }

        // Check for invalid input
        if (trumpSuit == -1)
        {
            return;
        }

        displayTrump(trumpSuit);

        // Distribute the remaining four cards
        distributeRemainingCards(deck, players);

        // Save the partner's cards
        saveCards(players[2]);

        // Set the leading player
        int leader = trumpSelector;

        // Play all eight tricks
        int team1Tricks = playDeal(
            players, leader, trumpSuit
        );

        // Check for errors
        if (team1Tricks == -1)
        {
            return;
        }

        // Update team scores
        updateScores(scores, team1Tricks,
                     trumpSelector, specialDeal);

        // Set the special deal indicator
        if (team1Tricks == 4)
        {
            specialDeal = 1;
        }
        else
        {
            specialDeal = 0;
        }

        // Rotate the trump selector
        trumpSelector = (trumpSelector + 1) % 4;

        dealNumber++;
    }

    // Display the final match results
    printf("\n====== MATCH RESULTS ======\n");

    printf("Team 1: %d\n", scores[0]);
    printf("Team 2: %d\n", scores[1]);

    if (scores[0] >= 10)
    {
        printf("\nTeam 1 Wins the Match!\n");
    }
    else
    {
        printf("\nTeam 2 Wins the Match!\n");
    }
}

// Display the Omi game instructions
void showInstructions(void)
{
    printf("\n====== GAME INSTRUCTIONS ======\n");

    printf("1. The game has four players and two teams.\n");
    printf("2. Players 1 and 3 belong to Team 1.\n");
    printf("3. Players 2 and 4 belong to Team 2.\n");
    printf("4. You control Player 1.\n");
    printf("5. Each player receives eight cards.\n");
    printf("6. Trump is selected after the first four cards.\n");
    printf("7. Players must follow the leading suit if possible.\n");
    printf("8. The highest trump card wins the trick.\n");
    printf("9. If no trump is played, the highest leading suit card wins.\n");
    printf("10. The trick winner leads the next trick.\n");
    printf("11. Each deal contains eight tricks.\n");
    printf("12. The team winning more tricks wins the deal.\n");
    printf("13. If the trump selecting team wins, it earns one point.\n");
    printf("14. If the opposing team wins, it earns two points.\n");
    printf("15. After a draw, the next deal winner earns two points.\n");
    printf("16. The first team to reach 10 or more points wins.\n");
}

// Display and manage the main menu
void mainMenu(void)
{
    int choice = 0;

    while (choice != 3)
    {
        printf("\n====== OMI CARD GAME ======\n");
        printf("1. Start Game\n");
        printf("2. Game Instructions\n");
        printf("3. Exit\n");

        printf("\nEnter your choice: ");

        // Read the user's choice
        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input. Exiting game.\n");
            return;
        }

        // Perform the selected action
        switch (choice)
        {
            case 1:
                playMatch();
                break;

            case 2:
                showInstructions();
                break;

            case 3:
                printf("\nThank you for playing Omi!\n");
                break;

            default:
                printf("\nInvalid choice. Try again.\n");
        }
    }
}
