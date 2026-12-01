#ifndef CARD_H
#define CARD_H

//Total card in the game

#define TOTAL_CARDS 32

//Structure to store card details

typedef struct
{
	int rank; //card value(7 to 14)
	int suit;  //card suit (0 to 3)
        

} Card;

//Function to create 32 cards

void createDeck(Card deck[]);

//Function to shuffle cards

void shuffleDeck(Card deck[]);

//Function to display a card 

void showCard(Card card);

#endif
