#ifndef GAME_H
#define GAME_H

#include "card.h"

//Select the trump suit

int selectTrump (void);


//Display the selected trump suit

void displayTrump (int trumpSuit);

//Select trump suit for computer player

int selectComputerTrump(Player player);


#endif

