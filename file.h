#ifndef FILE_H
#define FILE_H

#include "card.h"

//save the partner's card to file
void saveCards (Player player);

//Read the partner's card from a file
Player loadCards (void);

//Remove a played card update the partner file
Player updateCards (Player player, int cardposition);

//initialize the game log file
void clearLog(void);
//append a message to the game log
void writeLog(const char message[]);

#endif

