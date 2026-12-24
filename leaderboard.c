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

    printf(COLOR_YELLOW "=== Leaderboard ===" COLOR_RESET "\n");
    printf(COLOR_BLUE "%-4s | %-20s | %-3s | %-13s | %-9s | %-14s" COLOR_RESET "\n", "Rank", "Name", "Age", "Matches Played", "W  - L  - D", "Highest Score");
    printf(COLOR_RED "-----+----------------------+-----+----------------+-------------+--------------" COLOR_RESET "\n");

    for(int i=0; i<playerCount; i++)
    {
        printf(COLOR_WHITE "%-5d" COLOR_RED "|" COLOR_BLUE " %-20s " COLOR_RED "|" COLOR_WHITE " %-3d " COLOR_RED "|" COLOR_WHITE " %-14d " COLOR_RED "|" COLOR_WHITE " %-2d - %-2d - %-1d " COLOR_RED "|" COLOR_WHITE " %-14d " COLOR_RESET "\n", i+1, players[i].fullName, players[i].age, players[i].matchesPlayed, players[i].wins, players[i].losses, players[i].draws, players[i].highestScore);
    }
    getchar();
}

void searchByPlayerName(void)
{
    char searchName[MAX_FULL_NAME + 1];
    printf(COLOR_YELLOW "Enter the full name of the player to search: " COLOR_RESET);
    gets(searchName);

    FILE *fplayers=fopen(PLAYERS_FILE, "r");
    if(fplayers==NULL)
    {
        printf("Error: Could not open players file.\n");
        return;
    }
    PlayerProfile players[MAX_PLAYERS];
    char playerLine[MAX_LINE_LEN + 1];
    char playerName[MAX_FULL_NAME + 1];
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

    int i, j, check=0;
    for(j=0; searchName[j] != '\0'; j++)
        {
            searchName[j] = tolower(searchName[j]);
        }
    for(i=0; i<playerCount; i++)
    {
        for(j=0; players[i].fullName[j] != '\0'; j++)
        {
            playerName[j] = tolower(players[i].fullName[j]);
        }
        playerName[j]='\0';

        if(strcmp(searchName, playerName) == 0)
        {
            check=1;
            printf(COLOR_YELLOW "=== Player Profile ===" COLOR_RESET "\n");
            printf(COLOR_BLUE "Name: %s\n" COLOR_RESET, players[i].fullName);
            printf(COLOR_BLUE "Age: %d\n" COLOR_RESET, players[i].age);
            printf(COLOR_BLUE "Matches Played: %d\n" COLOR_RESET, players[i].matchesPlayed);
            printf(COLOR_BLUE "Wins: %d\n" COLOR_RESET, players[i].wins);
            printf(COLOR_BLUE "Losses: %d\n" COLOR_RESET, players[i].losses);
            printf(COLOR_BLUE "Draws: %d\n" COLOR_RESET, players[i].draws);
            printf(COLOR_BLUE "Highest Score: %d\n\n" COLOR_RESET, players[i].highestScore);
            break;
        }
    }
    if(!check)
    {
        printf(COLOR_RED "Player not found.\n" COLOR_RESET);
        return;
    }

    MatchRecord matches[MAX_MATCHES];
    FILE *fmatches=fopen(MATCH_HISTORY_FILE, "r");
    if(fmatches==NULL)
    {
        printf("Error: Could not open match history file.\n");
        return;
    }
    int matchCount = 0;
    char matchLine[MAX_LINE_LEN + 1];
    for(matchCount=0;matchCount<MAX_MATCHES;matchCount++)
    {
        if(fgets(matchLine, sizeof(matchLine), fmatches)==NULL)
            break;

        if(sscanf(matchLine, "%d|%31[^|]|%15[^|]|%d|%99[^|]|%d|%99[^|]|%d|%d", &matches[matchCount].gameId, matches[matchCount].timestamp, matches[matchCount].date, &matches[matchCount].mode, matches[matchCount].player1Name, &matches[matchCount].player1Score, matches[matchCount].player2Name, &matches[matchCount].player2Score, &matches[matchCount].outcome) != 9)
        {
            printf("Error: Invalid match data format.\n");
            fclose(fmatches);
            return;
        }
    }
    fclose(fmatches);
    MatchRecord playerMatches[MAX_MATCHES];
    int playerMatchCount = 0;
    char player1Name[MAX_FULL_NAME + 1];
    char player2Name[MAX_FULL_NAME + 1];
    for(i=0; i<matchCount; i++)
    {
        for(j=0; matches[i].player1Name[j] != '\0'; j++)
        {
            player1Name[j] = tolower(matches[i].player1Name[j]);
        }
        player1Name[j]='\0';

        for(j=0; matches[i].player2Name[j] != '\0'; j++)
        {
            player2Name[j] = tolower(matches[i].player2Name[j]);
        }
        player2Name[j]='\0';

        if(strcmp(searchName, player1Name) == 0 || strcmp(searchName, player2Name) == 0)
        {
            playerMatches[playerMatchCount++] = matches[i];
        }
    }

    for(int i=0; i<playerMatchCount-1; i++)
    {
        for(int j=i+1; j<playerMatchCount; j++)
        {
            if(strcmp(playerMatches[i].timestamp, playerMatches[j].timestamp) > 0)
            {
                MatchRecord temp = playerMatches[i];
                playerMatches[i] = playerMatches[j];
                playerMatches[j] = temp;
            }
        }
    }
    printf(COLOR_YELLOW "=== Match History ===" COLOR_RESET "\n");
    printf(COLOR_BLUE "%-4s | %-19s | %-5s | %-20s | %-5s | %-20s | %-5s | %-7s" COLOR_RESET "\n", "ID", "Timestamp", "Mode", "Player 1", "Score", "Player 2", "Score", "Outcome");
    printf(COLOR_RED "-----+---------------------+-------+----------------------+-------+----------------------+-------+---------" COLOR_RESET "\n");
    for(i=0; i<playerMatchCount; i++)
    {
        const char *modeStr = (playerMatches[i].mode == MODE_PVP) ? "PVP" : "PVC";
        const char *outcomeStr;
        if(playerMatches[i].outcome == DRAW)
            outcomeStr = "Draw";
        else if(playerMatches[i].outcome == P1_WIN)
            outcomeStr = "P1 Win";
        else
            outcomeStr = "P2 Win";
        printf(COLOR_WHITE "%-4d " COLOR_RED "|" COLOR_WHITE " %-19s " COLOR_RED "|" COLOR_WHITE " %-6s" COLOR_RED "|" COLOR_BLUE " %-20s " COLOR_RED "|" COLOR_WHITE " %-5d " COLOR_RED "|" COLOR_BLUE " %-20s " COLOR_RED "|" COLOR_WHITE " %-5d " COLOR_RED "|" COLOR_WHITE " %-7s" COLOR_RESET "\n", playerMatches[i].gameId, playerMatches[i].timestamp, modeStr, playerMatches[i].player1Name, playerMatches[i].player1Score, playerMatches[i].player2Name, playerMatches[i].player2Score, outcomeStr);
    }

    getchar();
}

int main()
{
    sortByHighestScore();
    return 0;
}