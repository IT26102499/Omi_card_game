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


#endif

