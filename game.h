#ifndef GAME_H
#define GAME_H

#include "card.h"

//Select the trump suit

int selectTrump (void);


//Display the selected trump suit

void displayTrump (int trumpSuit);

//Select trump suit for computer player

int selectComputerTrump(Player player);

//Check whether the player has the given suit

int findSuit (Player player, int suit);

//Validate selected card

int validCard(Player player, int cardposition, int leadingSuit);

//Determine the winner 

int trickWinner(Card playerCards[], int leadingSuit, int trumpSuit);

//Generating valid computer player moves

int computerCard(Player player, int leadingSuit);

//Computer partner stratergy

int partnerCard (Player player, int leadingSuit, int winingPlayer);

//Computer opponent stratergy

int opponentCard (Player player, int leadingSuit, int winingPlayer);

//Find the current winning card

int trickWinner(Card playedCards[], int playedCount, int trumpSuit);


//Manage one complete trick

int playTrick (Player players[], int leader, int trumpSuit);

//Manage all eight deal
int playDeal(Player players[], int leader, int trumpSuit);

//Update team scores 
void updateScores(int scores[], int team1Tricks, int trumpSelector, int specialDeal);

//Manage the game
void playMatch(void);
//Display the game instructions
void showInstructions(void);

//Display and mange the main menu
void mainMenu(void);
#endif

