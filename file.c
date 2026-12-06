#include <stdio.h>
#include "file.h"
#include "player.h"

// Save the partner's cards to a file
void saveCards(Player player)
{
    FILE *fp = fopen("partner_cards.txt", "w");

    if (fp == NULL)
    {
        printf("Unable to open partner card file.\n");
        return;
    }

    // Save the number of cards
    fprintf(fp, "%d\n", player.cardCount);

    // Save the rank and suit of each card
    for (int i = 0; i < player.cardCount; i++)
    {
        fprintf(fp, "%d %d\n",
                player.hand[i].rank,
                player.hand[i].suit);
    }

    fclose(fp);
}

// Load the partner's cards from the file
Player loadCards(void)
{
    Player player = {0};

    FILE *fp = fopen("partner_cards.txt", "r");

    if (fp == NULL)
    {
        printf("Unable to read partner cards file.\n");
        return player;
    }

    // Read and validate the number of cards
    if (fscanf(fp, "%d", &player.cardCount) != 1 ||
        player.cardCount < 0 ||
        player.cardCount > HAND_SIZE)
    {
        player.cardCount = 0;
        fclose(fp);
        return player;
    }

    // Read the rank and suit of each card
    for (int i = 0; i < player.cardCount; i++)
    {
        if (fscanf(fp, "%d %d",
                   &player.hand[i].rank,
                   &player.hand[i].suit) != 2)
        {
            player.cardCount = 0;
            break;
        }
    }

    fclose(fp);

    return player;
}

// Remove the played card and update the file
Player updateCards(Player player, int cardposition)
{
    player = cardRemove(player, cardposition);

    saveCards(player);

    return player;
}

// Initialize the game log file
void clearLog(void)
{
    FILE *fp = fopen("game_log.txt", "w");

    if (fp == NULL)
    {
        printf("Unable to create game log.\n");
        return;
    }

    fprintf(fp, "====== OMI GAME LOG ======\n");

    fclose(fp);
}

// Append a message to the game log
void writeLog(const char message[])
{
    FILE *fp = fopen("game_log.txt", "a");

    if (fp == NULL)
    {
        printf("Unable to open game log.\n");
        return;
    }

    fprintf(fp, "%s\n", message);

    fclose(fp);
}
