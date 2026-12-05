#ifndef CARD_H
#define CARD_H

//Total card in the game

#define TOTAL_CARDS 32
#define HAND_SIZE 8

//Structure to store card details

typedef struct
{
	int rank; //card value(7 to 14)
	int suit;  //card suit (0 to 3)
        

} Card;

//Structure to the game player
typedef struct 
{
	Card hand[HAND_SIZE];
	int cardCount;
}Player;



//Function to create 32 cards

void createDeck(Card deck[]);

//Function to shuffle cards

void shuffleDeck(Card deck[]);

//Function to display a card 

void showCard(Card card);

//Function to initialize players

void initializeplayers(Player players[]);

//Function to distribute cards

int distributeCards (Card deck [], Player players [], int deckposition, int playercards);

//Function to distribute first four cards

int distributeFirstCards (Card deck [], Player players []);

//Function to distribute remaining cards

int distributeRemainingCards (Card deck[], Player players []);



#endif
