#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "leaderboard.h"
#include "types.h"

void sortByHighestScore(void)
{
    FILE *fplayers=fopen(PLAYERS_FILE, "r");
    if(fplayers==NULL)
    {
        printf("Error: Could not open players file.\n");
        return;
    }

    PlayerProfile players[MAX_PLAYERS];
    char playerLine[MAX_LINE_LEN + 1];
    int playerCount = 0;
    for(playerCount=0;playerCount<MAX_PLAYERS;playerCount++)
    {
        if(fgets(playerLine, sizeof(playerLine), fplayers)==NULL)
            break;
            
        if(sscanf(playerLine, "%99[^|]|%d|%d|%d|%d|%d|%d", players[playerCount].fullName, &players[playerCount].age, &players[playerCount].matchesPlayed, &players[playerCount].wins, &players[playerCount].losses, &players[playerCount].draws, &players[playerCount].highestScore) != 7)
        {
            printf("Error: Invalid player data format.\n");
            fclose(fplayers);
            return;
        }
    }
    fclose(fplayers);

    for(int i=0; i<playerCount-1; i++)
    {
        for(int j=i+1; j<playerCount; j++)
        {
            if(players[i].highestScore < players[j].highestScore)
            {
                PlayerProfile temp = players[i];
                players[i] = players[j];
                players[j] = temp;
            }
            else if(players[i].highestScore == players[j].highestScore && players[i].wins < players[j].wins)
            {
                PlayerProfile temp = players[i];
                players[i] = players[j];
                players[j] = temp;
            }
        }
    }

    printf("\nLeaderboard:\n");
    printf("%-4s | %-20s | %-3s | %-13s | %-9s | %-14s\n", "Rank", "Name", "Age", "Matches Played", "W  - L  - D", "Highest Score");
    printf("-----+----------------------+-----+----------------+--------------+--------------\n");

    for(int i=0; i<playerCount; i++)
    {
        printf("%-5d- %-20s | %-3d | %-14d | %-2d - %-2d - %-1d | %-14d\n", i+1, players[i].fullName, players[i].age, players[i].matchesPlayed, players[i].wins, players[i].losses, players[i].draws, players[i].highestScore);
    }
}
