#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "queries.h"
#include "definitions.h"
#include "input.h"
#include "storage.h"

int longestNameFromPlayers(PlayerProfile players[], int playerCount)
{
    int maxLength = 0;
    for(int i=0; i<playerCount; i++)
    { 
        if((int)strlen(players[i].fullName) > maxLength)
            maxLength = (int)strlen(players[i].fullName);
    }
    return maxLength;
}

int longestNameFromMatches(MatchRecord matches[], int matchCount)
{
    int maxLength = 0;
    for(int i=0; i<matchCount; i++)
    { 
        if((int)strlen(matches[i].player1Name) > maxLength)
            maxLength = (int)strlen(matches[i].player1Name);
        if((int)strlen(matches[i].player2Name) > maxLength)
            maxLength = (int)strlen(matches[i].player2Name);
    }
    return maxLength;
}

static void formatColName(const char *name, char *out, int width)
{
    if ((int)strlen(name) > width)
    {
        strncpy(out, name, width - 3);
        strcpy(out + (width - 3), "...");
    }
    else
    {
        strcpy(out, name);
    }
}

PlayerProfile *sortByHighestScore(int *playerCount)
{
    PlayerProfile *players=malloc(sizeof(PlayerProfile) * MAX_PLAYERS);
    if(players == NULL)
    {
        *playerCount = 0;
        return NULL;
    }
    storage_load_profiles(players, playerCount);

    for(int i=0; i<*playerCount-1; i++)
    {
        for(int j=i+1; j<*playerCount; j++)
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
    return players;
}

void printLeaderboard(void)
{
    int playerCount = 0;
    PlayerProfile *players=sortByHighestScore(&playerCount);
    if(playerCount <= 0)
    {
        printf(COLOR_YELLOW "No players recorded yet.\n" COLOR_RESET);
        free(players);
        return;
    }

    int maxLength = longestNameFromPlayers(players, playerCount);
    if(maxLength < 8)
        maxLength = 8;
    if(maxLength > MAX_COL_NAME)
        maxLength = MAX_COL_NAME;

    printf(COLOR_YELLOW  "=== Leaderboard ===" COLOR_RESET "\n");
    printf(COLOR_BLUE "| %-4s | %-*s | %-3s | %-13s | %-9s | %-13s |" COLOR_RESET "\n", "Rank", maxLength, "Name", "Age", "Matches Played", "W  - L  - D", "Highest Score");
    printf(COLOR_RED "+------+" COLOR_RESET);
    for (int i=0; i<maxLength+2; i++)
        printf(COLOR_RED "-");
    printf(COLOR_RED "+-----+----------------+-------------+---------------+" COLOR_RESET "\n");

    char playerFormat[MAX_COL_NAME + 1];
    for(int i=0; i<playerCount; i++)
    {
        formatColName(players[i].fullName, playerFormat, maxLength);
        printf(COLOR_RED "|"  COLOR_WHITE " %-5d" COLOR_RED "|" COLOR_BLUE " %-*s " COLOR_RED "|" COLOR_WHITE " %-3d " COLOR_RED "|" COLOR_WHITE " %-14d " COLOR_RED "|" COLOR_WHITE " %-2d - %-2d - %-1d " COLOR_RED "|" COLOR_WHITE " %-13d " COLOR_RED "|" COLOR_RESET "\n", i+1, maxLength, playerFormat, players[i].age, players[i].matchesPlayed, players[i].wins, players[i].losses, players[i].draws, players[i].highestScore);
    }
    free(players);
}

void searchByPlayerName(void)
{
    char searchName[MAX_FULL_NAME + 1];
    printf(COLOR_YELLOW "Enter player's name (full, first, middle, or last): " COLOR_RESET);

    int nameLen = read_line(searchName, MAX_FULL_NAME);
    if(nameLen == 0 || nameLen > MAX_FULL_NAME)
    {
        printf(COLOR_RED "Player not found." COLOR_RESET "\n");
        return;
    }

    PlayerProfile players[MAX_PLAYERS];
    int playerCount = 0;
    storage_load_profiles(players, &playerCount);

    int i;
    int matched[MAX_PLAYERS];
    int foundCount = 0;
    char playerName[MAX_FULL_NAME + 1];
    char firstName[MAX_FULL_NAME + 1];
    char middleName[MAX_FULL_NAME + 1];
    char lastName[MAX_FULL_NAME + 1];

    toLowerStr(searchName, searchName);
    for (i=0; i<playerCount; i++)
    {
        toLowerStr(players[i].fullName, playerName);
        firstName[0] = '\0';
        middleName[0] = '\0';
        lastName[0] = '\0';
        int parts = sscanf(playerName, "%99s %99s %99s", firstName, middleName, lastName);

        if(strcmp(searchName, playerName) == 0 || (parts >= 1 && strcmp(searchName, firstName) == 0) || (parts >= 2 && strcmp(searchName, middleName) == 0) || (parts >= 3 && strcmp(searchName, lastName) == 0))
            matched[foundCount++] = i;
    }

    if(foundCount == 0)
    {
        printf(COLOR_RED "Player not found.\n" COLOR_RESET);
        return;
    }

    int chosen = matched[0];
    if(foundCount > 1)
    {
        printf(COLOR_YELLOW "\nMultiple players found:\n" COLOR_RESET);
        for (i=0; i<foundCount; i++)
        {
            printf(COLOR_BLUE " [%d] " COLOR_RESET "%s (Age: %d)\n",
                   i + 1, players[matched[i]].fullName, players[matched[i]].age);
        }
        int pick = read_int(COLOR_YELLOW "Select a player: " COLOR_RESET, 1, foundCount);
        chosen = matched[pick - 1];
    }

    toLowerStr(players[chosen].fullName, searchName);

    printf(COLOR_YELLOW "\n=== Player Profile ===" COLOR_RESET "\n");
    printf(COLOR_WHITE "Name: " COLOR_BLUE "%s" COLOR_RESET "\n", players[chosen].fullName);
    printf(COLOR_WHITE "Age: " COLOR_BLUE "%d" COLOR_RESET "\n", players[chosen].age);
    printf(COLOR_WHITE "Matches Played: " COLOR_WHITE "%d" COLOR_RESET "\n", players[chosen].matchesPlayed);
    printf(COLOR_WHITE "Wins: " COLOR_GREEN "%d" COLOR_RESET "\n", players[chosen].wins);
    printf(COLOR_WHITE "Losses: " COLOR_RED "%d" COLOR_RESET "\n", players[chosen].losses);
    printf(COLOR_WHITE "Draws: " COLOR_WHITE "%d" COLOR_RESET "\n", players[chosen].draws);
    printf(COLOR_WHITE "Highest Score: " COLOR_GREEN "%d" COLOR_RESET "\n\n", players[chosen].highestScore);

    MatchRecord matches[MAX_MATCHES];
    int matchCount = 0;
    storage_load_match_records(matches, &matchCount);
    MatchRecord playerMatches[MAX_MATCHES];
    int playerMatchCount = 0;
    char player1Name[MAX_FULL_NAME + 1];
    char player2Name[MAX_FULL_NAME + 1];
    for (i=0; i<matchCount; i++)
    {
        toLowerStr(matches[i].player1Name, player1Name);
        toLowerStr(matches[i].player2Name, player2Name);
        if(strcmp(searchName, player1Name) == 0 || strcmp(searchName, player2Name) == 0)
        {
            playerMatches[playerMatchCount++] = matches[i];
        }
    }

    if(playerMatchCount == 0)
    {
        printf(COLOR_YELLOW "No matches recorded for this player yet.\n" COLOR_RESET);
        return;
    }

    for (i=0; i<playerMatchCount-1; i++)
    {
        for (int j=i+1; j<playerMatchCount; j++)
        {
            if(strcmp(playerMatches[i].timestamp, playerMatches[j].timestamp) > 0)
            {
                MatchRecord temp = playerMatches[i];
                playerMatches[i] = playerMatches[j];
                playerMatches[j] = temp;
            }
        }
    }

    int maxLength = longestNameFromMatches(playerMatches, playerMatchCount);
    if(maxLength < 8)
        maxLength = 8;
    if(maxLength > MAX_COL_NAME)
        maxLength = MAX_COL_NAME;

    printf(COLOR_YELLOW "=== Match History ===" COLOR_RESET "\n");
    printf(COLOR_BLUE "| %-4s | %-19s | %-4s | %-*s | %-5s | %-*s | %-5s | %-7s |" COLOR_RESET "\n", "ID", "Timestamp", "Mode", maxLength, "Player 1", "Score", maxLength, "Player 2", "Score", "Outcome");
    printf(COLOR_RED "+------+---------------------+------+");
    for (i = 0; i < maxLength + 2; i++)
        printf("-");
    printf("+-------+");
    for (i = 0; i < maxLength + 2; i++)
        printf("-");
    printf("+-------+---------+" COLOR_RESET "\n");

    char player1Format[MAX_COL_NAME + 1];
    char player2Format[MAX_COL_NAME + 1];

    for (i=0; i<playerMatchCount; i++)
    {
        const char *modeStr = (playerMatches[i].mode == MODE_PVP) ? "PVP" : "PVC";
        const char *outcomeStr;
        formatColName(playerMatches[i].player1Name, player1Format, maxLength);
        formatColName(playerMatches[i].player2Name, player2Format, maxLength);
        if(playerMatches[i].outcome == DRAW)
            outcomeStr = "Draw";
        else if(playerMatches[i].outcome == P1_WIN)
            outcomeStr = "P1 Win";
        else
            outcomeStr = "P2 Win";

        toLowerStr(playerMatches[i].player1Name, player1Name);
        toLowerStr(playerMatches[i].player2Name, player2Name);

        if(strcmp(searchName,player1Name)==0 && playerMatches[i].player1Score > playerMatches[i].player2Score)
            printf(COLOR_RED "| "COLOR_WHITE "%-4d " COLOR_RED "|" COLOR_WHITE " %-19s " COLOR_RED "|" COLOR_WHITE " %-5s" COLOR_RED "|" COLOR_BLUE " %-*s " COLOR_RED "|" COLOR_GREEN " %-5d " COLOR_RED "|" COLOR_BLUE " %-*s " COLOR_RED "|" COLOR_WHITE " %-5d " COLOR_RED "|" COLOR_GREEN " %-7s " COLOR_RED "|"COLOR_RESET "\n", playerMatches[i].gameId, playerMatches[i].timestamp, modeStr, maxLength, player1Format, playerMatches[i].player1Score, maxLength, player2Format, playerMatches[i].player2Score, outcomeStr);
        else if(strcmp(searchName,player2Name)==0 && playerMatches[i].player1Score < playerMatches[i].player2Score)
            printf(COLOR_RED "| "COLOR_WHITE "%-4d " COLOR_RED "|" COLOR_WHITE " %-19s " COLOR_RED "|" COLOR_WHITE " %-5s" COLOR_RED "|" COLOR_BLUE " %-*s " COLOR_RED "|" COLOR_WHITE " %-5d " COLOR_RED "|" COLOR_BLUE " %-*s " COLOR_RED "|" COLOR_GREEN " %-5d " COLOR_RED "|" COLOR_GREEN " %-7s " COLOR_RED "|"COLOR_RESET "\n", playerMatches[i].gameId, playerMatches[i].timestamp, modeStr, maxLength, player1Format, playerMatches[i].player1Score, maxLength, player2Format, playerMatches[i].player2Score, outcomeStr);
        else if(strcmp(searchName,player1Name)==0 && playerMatches[i].player1Score < playerMatches[i].player2Score)
            printf(COLOR_RED "| "COLOR_WHITE "%-4d " COLOR_RED "|" COLOR_WHITE " %-19s " COLOR_RED "|" COLOR_WHITE " %-5s" COLOR_RED "|" COLOR_BLUE " %-*s " COLOR_RED "|" COLOR_RED " %-5d " COLOR_RED "|" COLOR_BLUE " %-*s " COLOR_RED "|" COLOR_WHITE " %-5d " COLOR_RED "|" COLOR_RED " %-7s " COLOR_RED "|"COLOR_RESET "\n", playerMatches[i].gameId, playerMatches[i].timestamp, modeStr, maxLength, player1Format, playerMatches[i].player1Score, maxLength, player2Format, playerMatches[i].player2Score, outcomeStr);
        else if(strcmp(searchName,player2Name)==0 && playerMatches[i].player1Score > playerMatches[i].player2Score)
            printf(COLOR_RED "| "COLOR_WHITE "%-4d " COLOR_RED "|" COLOR_WHITE " %-19s " COLOR_RED "|" COLOR_WHITE " %-5s" COLOR_RED "|" COLOR_BLUE " %-*s " COLOR_RED "|" COLOR_WHITE " %-5d " COLOR_RED "|" COLOR_BLUE " %-*s " COLOR_RED "|" COLOR_RED " %-5d " COLOR_RED "|" COLOR_RED " %-7s " COLOR_RED "|"COLOR_RESET "\n", playerMatches[i].gameId, playerMatches[i].timestamp, modeStr, maxLength, player1Format, playerMatches[i].player1Score, maxLength, player2Format, playerMatches[i].player2Score, outcomeStr);
        else
            printf(COLOR_RED "| "COLOR_WHITE "%-4d " COLOR_RED "|" COLOR_WHITE " %-19s " COLOR_RED "|" COLOR_WHITE " %-5s" COLOR_RED "|" COLOR_BLUE " %-*s " COLOR_RED "|" COLOR_WHITE " %-5d " COLOR_RED "|" COLOR_BLUE " %-*s " COLOR_RED "|" COLOR_WHITE " %-5d " COLOR_RED "|" COLOR_WHITE " %-7s " COLOR_RED "|"COLOR_RESET "\n", playerMatches[i].gameId, playerMatches[i].timestamp, modeStr, maxLength, player1Format, playerMatches[i].player1Score, maxLength, player2Format, playerMatches[i].player2Score, outcomeStr);
    }
}

void highestScoreLookup(void)
{   
    MatchRecord matches[MAX_MATCHES];
    int matchCount = 0;
    storage_load_match_records(matches, &matchCount);
    if(matchCount == 0)
    {
        printf(COLOR_RED "No recorded matches yet.\n" COLOR_RESET);
        return;
    }

    int i=0, maxScore=0;
    for (i=0; i<matchCount; i++)
    {
        if(matches[i].player1Score > maxScore)
            maxScore = matches[i].player1Score;
        if(matches[i].player2Score > maxScore)
            maxScore = matches[i].player2Score;
    }

    char player1Format[MAX_COL_NAME + 1];
    char player2Format[MAX_COL_NAME + 1];

    int maxLength = longestNameFromMatches(matches, matchCount);
    if(maxLength < 8)
        maxLength = 8;
    if(maxLength > MAX_COL_NAME)
        maxLength = MAX_COL_NAME;

    printf(COLOR_YELLOW "=== Highest Score Lookup ===" COLOR_RESET "\n");
    printf(COLOR_BLUE "Highest Single-Match Score: " COLOR_GREEN "%d" COLOR_RESET "\n\n", maxScore);
    printf(COLOR_YELLOW "=== Player(s) who got the Highest Single-Match Score ===" COLOR_RESET "\n");
    for (i=0; i < matchCount; i++)
    {
        formatColName(matches[i].player1Name, player1Format, MAX_COL_NAME);
        formatColName(matches[i].player2Name, player2Format, MAX_COL_NAME);
        if(matches[i].player1Score == maxScore)
        {
            printf(COLOR_RED "| " COLOR_BLUE "%-*s" COLOR_RED " |" COLOR_WHITE " Game ID: %-4d" COLOR_RED " |" COLOR_WHITE " Opponent: " COLOR_BLUE "%-*s" COLOR_RED " | " COLOR_WHITE "%-20s" COLOR_RESET "\n", maxLength, player1Format, matches[i].gameId, maxLength, player2Format, matches[i].timestamp);
        }
        if(matches[i].player2Score == maxScore)
        {
            printf(COLOR_RED "| " COLOR_BLUE "%-*s" COLOR_RED " |" COLOR_WHITE " Game ID: %-4d" COLOR_RED " |" COLOR_WHITE " Opponent: " COLOR_BLUE "%-*s" COLOR_RED " | " COLOR_WHITE "%-20s" COLOR_RESET "\n", maxLength, player2Format, matches[i].gameId, maxLength, player1Format, matches[i].timestamp);
        }
    }
}

void filterMatchesByDate(void)
{
    int daysInMonth[12]={31,28,31,30,31,30,31,31,30,31,30,31};
    int day, month, year, lastDayOfMonth;
    char targetDate[MAX_DATE + 1]; // "DD/MM/YYYY" + null terminator
    do{
        day = 0; month = 0; year = 0; lastDayOfMonth = 0;
        printf(COLOR_YELLOW "Enter the date (DD/MM/YYYY): " COLOR_RESET);
        int dateLen = read_line(targetDate, MAX_DATE);

        int parsed = 0;
        if(dateLen <= MAX_DATE && sscanf(targetDate, "%d/%d/%d%n", &day, &month, &year, &parsed) == 3 && targetDate[parsed] == '\0' && year >= 1970 && year <= 2100 && month >= 1 && month <= 12)
        {
            lastDayOfMonth = daysInMonth[month - 1];
            if(month == 2 && ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0)))
                lastDayOfMonth = 29;
        }

        if(day < 1 || day > lastDayOfMonth)
            printf(COLOR_RED "Invalid date. Please enter a valid date.\n" COLOR_RESET);

    } while(day < 1 || day > lastDayOfMonth);
    sprintf(targetDate, "%02d/%02d/%04d", day, month, year);

    MatchRecord matches[MAX_MATCHES];
    int matchCount = 0;
    storage_load_match_records(matches, &matchCount);
    if(matchCount == 0)
    {
        printf(COLOR_RED "No recorded matches yet.\n" COLOR_RESET);
        return;
    }

    int maxLength = longestNameFromMatches(matches, matchCount);
    if(maxLength < 8)
        maxLength = 8;
    if(maxLength > MAX_COL_NAME)
        maxLength = MAX_COL_NAME;

    char player1Format[MAX_COL_NAME + 1];
    char player2Format[MAX_COL_NAME + 1];

    printf("\n" COLOR_YELLOW "=== Matches on " COLOR_WHITE "%s" COLOR_YELLOW " ===" COLOR_RESET "\n", targetDate);
    printf(COLOR_BLUE "| %-4s | %-12s | %-5s | %-*s | %-5s | %-*s | %-5s | %-7s |" COLOR_RESET "\n", "ID", "Date", "Mode", maxLength, "Player 1", "Score", maxLength, "Player 2", "Score", "Outcome");
    printf(COLOR_RED "+------+--------------+-------+");
    for (int i = 0; i < maxLength + 2; i++)
        printf("-");
    printf("+-------+");
    for (int i = 0; i < maxLength + 2; i++)
        printf("-");
    printf("+-------+---------+" COLOR_RESET "\n");

    int check=0;
    for (int i=0; i<matchCount; i++)
    {
        if(strcmp(matches[i].date, targetDate) != 0)
        {
            continue;
        }
        check=1;
        const char *modeStr = (matches[i].mode == MODE_PVP) ? "PVP" : "PVC";
        const char *outcomeStr;
        formatColName(matches[i].player1Name, player1Format, MAX_COL_NAME);
        formatColName(matches[i].player2Name, player2Format, MAX_COL_NAME);
        if(matches[i].outcome == DRAW)
            outcomeStr = "Draw";
        else if(matches[i].outcome == P1_WIN)
            outcomeStr = "P1 Win";
        else
            outcomeStr = "P2 Win";

        printf(COLOR_RED "|" COLOR_WHITE " %-4d " COLOR_RED "|" COLOR_WHITE " %-12s " COLOR_RED "|" COLOR_WHITE " %-6s" COLOR_RED "|" COLOR_BLUE " %-*s " COLOR_RED "|" COLOR_WHITE " %-5d " COLOR_RED "|" COLOR_BLUE " %-*s " COLOR_RED "|" COLOR_WHITE " %-5d " COLOR_RED "|" COLOR_WHITE " %-7s " COLOR_RED "|" COLOR_RESET "\n", matches[i].gameId, matches[i].date, modeStr, maxLength, player1Format, matches[i].player1Score, maxLength, player2Format, matches[i].player2Score, outcomeStr);
    }
    if(!check)
    {
        printf(COLOR_RED "No matches found for the specified date.\n" COLOR_RESET);
    }
}

void recentMatches(void)
{
    MatchRecord matches[MAX_MATCHES];
    int matchCount = 0;
    storage_load_match_records(matches, &matchCount);
    if(matchCount == 0)
    {
        printf(COLOR_RED "No recorded matches yet.\n" COLOR_RESET);
        return;
    }

    for (int i=0; i<matchCount-1; i++)
    {
        for (int j=i+1; j<matchCount; j++)
        {
            if(strcmp(matches[i].timestamp, matches[j].timestamp) < 0)
            {
                MatchRecord temp = matches[i];
                matches[i] = matches[j];
                matches[j] = temp;
            }
        }
    }

    int maxLength = longestNameFromMatches(matches, matchCount);
    if(maxLength < 8)
        maxLength = 8;
    if(maxLength > MAX_COL_NAME)
        maxLength = MAX_COL_NAME;

    char player1Format[MAX_COL_NAME + 1];
    char player2Format[MAX_COL_NAME + 1];

    printf(COLOR_YELLOW "=== Recent Matches ===" COLOR_RESET "\n");
    printf(COLOR_BLUE "| %-4s | %-20s | %-5s | %-*s | %-5s | %-*s | %-5s | %-7s |" COLOR_RESET "\n", "ID", "TimeStamp", "Mode", maxLength, "Player 1", "Score", maxLength, "Player 2", "Score", "Outcome");
    printf(COLOR_RED "+------+----------------------+-------+");
    for (int i = 0; i < maxLength + 2; i++)
        printf("-");
    printf("+-------+");
    for (int i = 0; i < maxLength + 2; i++)
        printf("-");
    printf("+-------+---------+" COLOR_RESET "\n");

    for (int i=0; i<5; i++)
    {
        if(i >= matchCount)
            break;

        const char *modeStr = (matches[i].mode == MODE_PVP) ? "PVP" : "PVC";
        const char *outcomeStr;
        formatColName(matches[i].player1Name, player1Format, MAX_COL_NAME);
        formatColName(matches[i].player2Name, player2Format, MAX_COL_NAME);

        if(matches[i].outcome == DRAW)
            outcomeStr = "Draw";
        else if(matches[i].outcome == P1_WIN)
            outcomeStr = "P1 Win";
        else
            outcomeStr = "P2 Win";
        printf(COLOR_RED "|" COLOR_WHITE " %-4d " COLOR_RED "|" COLOR_WHITE " %-20s " COLOR_RED "|" COLOR_WHITE " %-6s" COLOR_RED "|" COLOR_BLUE " %-*s " COLOR_RED "|" COLOR_WHITE " %-5d " COLOR_RED "|" COLOR_BLUE " %-*s " COLOR_RED "|" COLOR_WHITE " %-5d " COLOR_RED "|" COLOR_WHITE " %-7s " COLOR_RED "|" COLOR_RESET "\n", matches[i].gameId, matches[i].timestamp, modeStr, maxLength, player1Format, matches[i].player1Score, maxLength, player2Format, matches[i].player2Score, outcomeStr);
    }
}

void leaderboardMenu(void)
{
    int choice = 0;

    while (choice != 6)
    {
        clear_screen();
        printf(COLOR_YELLOW "==================================================\n");
        printf("      LEADERBOARD & MATCH HISTORY QUERIES\n");
        printf("==================================================" COLOR_RESET "\n\n");
        printf(COLOR_BLUE " [1] " COLOR_RESET "Top Players Leaderboard\n");
        printf(COLOR_BLUE " [2] " COLOR_RESET "Search by Player Name (Profile & History)\n");
        printf(COLOR_BLUE " [3] " COLOR_RESET "Highest Score Record Lookup\n");
        printf(COLOR_BLUE " [4] " COLOR_RESET "Recent 5 Matches\n");
        printf(COLOR_BLUE " [5] " COLOR_RESET "Filter Matches by Date (DD/MM/YYYY)\n");
        printf(COLOR_BLUE " [6] " COLOR_RESET "Back to Main Menu\n\n");

        choice = read_int(COLOR_YELLOW "Please select an option [1-6]: " COLOR_RESET, 1, 6);
        clear_screen();

        switch (choice)
        {
            case 1:
                printLeaderboard();
                pause_screen();
                break;
            case 2:
                searchByPlayerName();
                pause_screen();
                break;
            case 3:
                highestScoreLookup();
                pause_screen();
                break;
            case 4:
                recentMatches();
                pause_screen();
                break;
            case 5:
                filterMatchesByDate();
                pause_screen();
                break;
            case 6:
                break;
        }
    }
}