#ifndef PLAYER_H
#define PLAYER_H

#include "card.h"

//Display the player cards in hand

void displayHand (Player player);

//Select a crad on human's hand

int cardSelect (Player player);

//Remove a played card from player's hand

Player cardRemove(Player player, int cardposition);


#endif
