#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "queries.h"
#include "definitions.h"
#include "input.h"
#include "storage.h"

int longestNameFromPlayers(Profile players[], int playerCount)
{
    int maxLength = 0;
    for(int i=0; i<playerCount; i++)
    {
        if((int)strlen(players[i].name) > maxLength)
            maxLength = (int)strlen(players[i].name);
    }
    return maxLength;
}

int longestNameFromMatches(Match matches[], int matchCount)
{
    int maxLength = 0;
    for(int i=0; i<matchCount; i++)
    {
        if((int)strlen(matches[i].p1Name) > maxLength)
            maxLength = (int)strlen(matches[i].p1Name);
        if((int)strlen(matches[i].p2Name) > maxLength)
            maxLength = (int)strlen(matches[i].p2Name);
    }
    return maxLength;
}

static void formatColName(const char *name, char *out, int width)
{
    if((int)strlen(name) > width)
    {
        strncpy(out, name, width - 3);
        strcpy(out + (width - 3), "...");
    }
    else
    {
        strcpy(out, name);
    }
}

Profile *sortByHighestScore(int *playerCount)
{
    Profile *players=malloc(sizeof(Profile) * MAX_PLAYERS);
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
            if(players[i].highScore < players[j].highScore)
            {
                Profile temp = players[i];
                players[i] = players[j];
                players[j] = temp;
            }
            else if(players[i].highScore == players[j].highScore && players[i].wins < players[j].wins)
            {
                Profile temp = players[i];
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
    Profile *players=sortByHighestScore(&playerCount);
    if(playerCount <= 0)
    {
        printf(YELLOW "No players recorded yet.\n" RESET);
        free(players);
        return;
    }

    int maxLength = longestNameFromPlayers(players, playerCount);
    if(maxLength < 8)
        maxLength = 8;
    if(maxLength > COL_WIDTH)
        maxLength = COL_WIDTH;

    printf(YELLOW "=== Leaderboard ===" RESET "\n");
    printf(BLUE "| %-4s | %-*s | %-3s | %-13s | %-9s | %-13s |" RESET "\n", "Rank", maxLength, "Name", "Age", "Matches Played", "W  - L  - D", "Highest Score");
    printf(RED "+------+" RESET);
    for (int i=0; i<maxLength+2; i++)
        printf(RED "-");
    printf(RED "+-----+----------------+-------------+---------------+" RESET "\n");

    char playerFormat[COL_WIDTH + 1];
    for (int i=0; i<playerCount; i++)
    {
        formatColName(players[i].name, playerFormat, maxLength);
        printf(RED "|" WHITE " %-5d" RED "|" BLUE " %-*s " RED "|" WHITE " %-3d " RED "|" WHITE " %-14d " RED "|" WHITE " %-2d - %-2d - %-1d " RED "|" WHITE " %-13d " RED "|" RESET "\n", i+1, maxLength, playerFormat, players[i].age, players[i].played, players[i].wins, players[i].losses, players[i].draws, players[i].highScore);
    }
    free(players);
}

void searchByPlayerName(void)
{
    char searchName[NAME_LEN + 1];
    printf(YELLOW "Enter player's name (full, first, middle, or last): " RESET);

    int nameLen = read_line(searchName, NAME_LEN);
    if(nameLen == 0 || nameLen > NAME_LEN)
    {
        printf(RED "Player not found." RESET "\n");
        return;
    }

    Profile players[MAX_PLAYERS];
    int playerCount = 0;
    storage_load_profiles(players, &playerCount);

    int i;
    int matched[MAX_PLAYERS];
    int foundCount = 0;
    char playerName[NAME_LEN + 1];
    char firstName[NAME_LEN + 1];
    char middleName[NAME_LEN + 1];
    char lastName[NAME_LEN + 1];

    toLowerStr(searchName, searchName);
    for (i=0; i<playerCount; i++)
    {
        toLowerStr(players[i].name, playerName);
        firstName[0] = '\0';
        middleName[0] = '\0';
        lastName[0] = '\0';
        int parts = sscanf(playerName, "%99s %99s %99s", firstName, middleName, lastName);

        if(strcmp(searchName, playerName) == 0 || (parts >= 1 && strcmp(searchName, firstName) == 0) || (parts >= 2 && strcmp(searchName, middleName) == 0) || (parts >= 3 && strcmp(searchName, lastName) == 0))
            matched[foundCount++] = i;
    }

    if(foundCount == 0)
    {
        printf(RED "Player not found.\n" RESET);
        return;
    }

    int chosen = matched[0];
    if(foundCount > 1)
    {
        printf(YELLOW "\nMultiple players found:\n" RESET);
        for (i=0; i<foundCount; i++)
        {
            printf(BLUE " [%d] " RESET "%s (Age: %d)\n", i+1, players[matched[i]].name, players[matched[i]].age);
        }
        int pick = read_int(YELLOW "Select a player: " RESET, 1, foundCount);
        chosen = matched[pick - 1];
    }

    toLowerStr(players[chosen].name, searchName);

    clear_screen();
    printf(YELLOW "=== Player Profile ===" RESET "\n");
    printf(WHITE "Name: " BLUE "%s" RESET "\n", players[chosen].name);
    printf(WHITE "Age: " BLUE "%d" RESET "\n", players[chosen].age);
    printf(WHITE "Matches Played: " WHITE "%d" RESET "\n", players[chosen].played);
    printf(WHITE "Wins: " GREEN "%d" RESET "\n", players[chosen].wins);
    printf(WHITE "Losses: " RED "%d" RESET "\n", players[chosen].losses);
    printf(WHITE "Draws: " WHITE "%d" RESET "\n", players[chosen].draws);
    printf(WHITE "Highest Score: " GREEN "%d" RESET "\n\n", players[chosen].highScore);

    Match matches[MAX_MATCHES];
    int matchCount = 0;
    storage_load_match_records(matches, &matchCount);
    Match playerMatches[MAX_MATCHES];
    int playerMatchCount = 0;
    char player1Name[NAME_LEN + 1];
    char player2Name[NAME_LEN + 1];
    for (i=0; i<matchCount; i++)
    {
        toLowerStr(matches[i].p1Name, player1Name);
        toLowerStr(matches[i].p2Name, player2Name);
        if(strcmp(searchName, player1Name) == 0 || strcmp(searchName, player2Name) == 0)
        {
            playerMatches[playerMatchCount++] = matches[i];
        }
    }

    if(playerMatchCount == 0)
    {
        printf(YELLOW "No matches recorded for this player yet.\n" RESET);
        return;
    }

    for (i=0; i<playerMatchCount-1; i++)
    {
        for (int j=i+1; j<playerMatchCount; j++)
        {
            if(strcmp(playerMatches[i].timestamp, playerMatches[j].timestamp) > 0)
            {
                Match temp = playerMatches[i];
                playerMatches[i] = playerMatches[j];
                playerMatches[j] = temp;
            }
        }
    }

    int maxLength = longestNameFromMatches(playerMatches, playerMatchCount);
    if(maxLength < 8)
        maxLength = 8;
    if(maxLength > COL_WIDTH)
        maxLength = COL_WIDTH;

    printf(YELLOW "=== Match History ===" RESET "\n");
    printf(BLUE "| %-4s | %-19s | %-4s | %-*s | %-5s | %-*s | %-5s | %-7s |" RESET "\n", "ID", "Timestamp", "Mode", maxLength, "Player 1", "Score", maxLength, "Player 2", "Score", "Outcome");
    printf(RED "+------+---------------------+------+");
    for (i = 0; i < maxLength + 2; i++)
        printf("-");
    printf("+-------+");
    for (i = 0; i < maxLength + 2; i++)
        printf("-");
    printf("+-------+---------+" RESET "\n");

    char player1Format[COL_WIDTH + 1];
    char player2Format[COL_WIDTH + 1];

    for (i=0; i<playerMatchCount; i++)
    {
        const char *modeStr = (playerMatches[i].mode == PVP) ? "PVP" : "PVC";
        const char *outcomeStr;
        formatColName(playerMatches[i].p1Name, player1Format, maxLength);
        formatColName(playerMatches[i].p2Name, player2Format, maxLength);
        if(playerMatches[i].outcome == DRAW)
            outcomeStr = "Draw";
        else if(playerMatches[i].outcome == P1_WIN)
            outcomeStr = "P1 Win";
        else
            outcomeStr = "P2 Win";

        toLowerStr(playerMatches[i].p1Name, player1Name);
        toLowerStr(playerMatches[i].p2Name, player2Name);

        if(strcmp(searchName,player1Name)==0 && playerMatches[i].p1Score > playerMatches[i].p2Score)
            printf(RED "| " WHITE "%-4d " RED "|" WHITE " %-19s " RED "|" WHITE " %-5s" RED "|" BLUE " %-*s " RED "|" GREEN " %-5d " RED "|" BLUE " %-*s " RED "|" WHITE " %-5d " RED "|" GREEN " %-7s " RED "|" RESET "\n", playerMatches[i].id, playerMatches[i].timestamp, modeStr, maxLength, player1Format, playerMatches[i].p1Score, maxLength, player2Format, playerMatches[i].p2Score, outcomeStr);
        else if(strcmp(searchName,player2Name)==0 && playerMatches[i].p1Score < playerMatches[i].p2Score)
            printf(RED "| " WHITE "%-4d " RED "|" WHITE " %-19s " RED "|" WHITE " %-5s" RED "|" BLUE " %-*s " RED "|" WHITE " %-5d " RED "|" BLUE " %-*s " RED "|" GREEN " %-5d " RED "|" GREEN " %-7s " RED "|" RESET "\n", playerMatches[i].id, playerMatches[i].timestamp, modeStr, maxLength, player1Format, playerMatches[i].p1Score, maxLength, player2Format, playerMatches[i].p2Score, outcomeStr);
        else if(strcmp(searchName,player1Name)==0 && playerMatches[i].p1Score < playerMatches[i].p2Score)
            printf(RED "| " WHITE "%-4d " RED "|" WHITE " %-19s " RED "|" WHITE " %-5s" RED "|" BLUE " %-*s " RED "|" RED " %-5d " RED "|" BLUE " %-*s " RED "|" WHITE " %-5d " RED "|" RED " %-7s " RED "|" RESET "\n", playerMatches[i].id, playerMatches[i].timestamp, modeStr, maxLength, player1Format, playerMatches[i].p1Score, maxLength, player2Format, playerMatches[i].p2Score, outcomeStr);
        else if(strcmp(searchName,player2Name)==0 && playerMatches[i].p1Score > playerMatches[i].p2Score)
            printf(RED "| " WHITE "%-4d " RED "|" WHITE " %-19s " RED "|" WHITE " %-5s" RED "|" BLUE " %-*s " RED "|" WHITE " %-5d " RED "|" BLUE " %-*s " RED "|" RED " %-5d " RED "|" RED " %-7s " RED "|" RESET "\n", playerMatches[i].id, playerMatches[i].timestamp, modeStr, maxLength, player1Format, playerMatches[i].p1Score, maxLength, player2Format, playerMatches[i].p2Score, outcomeStr);
        else
            printf(RED "| " WHITE "%-4d " RED "|" WHITE " %-19s " RED "|" WHITE " %-5s" RED "|" BLUE " %-*s " RED "|" WHITE " %-5d " RED "|" BLUE " %-*s " RED "|" WHITE " %-5d " RED "|" WHITE " %-7s " RED "|" RESET "\n", playerMatches[i].id, playerMatches[i].timestamp, modeStr, maxLength, player1Format, playerMatches[i].p1Score, maxLength, player2Format, playerMatches[i].p2Score, outcomeStr);
    }
}

void highestScoreLookup(void)
{
    Match matches[MAX_MATCHES];
    int matchCount = 0;
    storage_load_match_records(matches, &matchCount);
    if(matchCount == 0)
    {
        printf(RED "No recorded matches yet.\n" RESET);
        return;
    }

    int i=0, maxScore=0;
    for (i=0; i<matchCount; i++)
    {
        if(matches[i].p1Score > maxScore)
            maxScore = matches[i].p1Score;
        if(matches[i].p2Score > maxScore)
            maxScore = matches[i].p2Score;
    }

    char player1Format[COL_WIDTH + 1];
    char player2Format[COL_WIDTH + 1];

    int maxLength = longestNameFromMatches(matches, matchCount);
    if(maxLength < 8)
        maxLength = 8;
    if(maxLength > COL_WIDTH)
        maxLength = COL_WIDTH;

    printf(YELLOW "=== Highest Score Lookup ===" RESET "\n");
    printf(BLUE "Highest Single-Match Score: " GREEN "%d" RESET "\n\n", maxScore);
    printf(YELLOW "=== Player(s) who got the Highest Single-Match Score ===" RESET "\n");
    for (i=0; i < matchCount; i++)
    {
        formatColName(matches[i].p1Name, player1Format, COL_WIDTH);
        formatColName(matches[i].p2Name, player2Format, COL_WIDTH);
        if(matches[i].p1Score == maxScore)
        {
            printf(RED "| " BLUE "%-*s" RED " |" WHITE " Game ID: %-4d" RED " |" WHITE " Opponent: " BLUE "%-*s" RED " | " WHITE "%-20s" RESET "\n", maxLength, player1Format, matches[i].id, maxLength, player2Format, matches[i].timestamp);
        }
        if(matches[i].p2Score == maxScore)
        {
            printf(RED "| " BLUE "%-*s" RED " |" WHITE " Game ID: %-4d" RED " |" WHITE " Opponent: " BLUE "%-*s" RED " | " WHITE "%-20s" RESET "\n", maxLength, player2Format, matches[i].id, maxLength, player1Format, matches[i].timestamp);
        }
    }
}

void filterMatchesByDate(void)
{
    int daysInMonth[12]={31,28,31,30,31,30,31,31,30,31,30,31};
    int day, month, year, lastDayOfMonth;
    char targetDate[DATE_LEN + 1];
    do{
        day = 0; month = 0; year = 0; lastDayOfMonth = 0;
        printf(YELLOW "Enter the date (DD/MM/YYYY): " RESET);
        int dateLen = read_line(targetDate, DATE_LEN);

        int parsed = 0;
        if(dateLen <= DATE_LEN && sscanf(targetDate, "%d/%d/%d%n", &day, &month, &year, &parsed) == 3 && targetDate[parsed] == '\0' && year >= 1970 && year <= 2100 && month >= 1 && month <= 12)
        {
            lastDayOfMonth = daysInMonth[month - 1];
            if(month == 2 && ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0)))
                lastDayOfMonth = 29;
        }

        if(day < 1 || day > lastDayOfMonth)
            printf(RED "Invalid date. Please enter a valid date.\n" RESET);

    } while(day < 1 || day > lastDayOfMonth);
    sprintf(targetDate, "%02d/%02d/%04d", day, month, year);
    clear_screen();

    Match matches[MAX_MATCHES];
    int matchCount = 0;
    storage_load_match_records(matches, &matchCount);
    if(matchCount == 0)
    {
        printf(RED "No recorded matches yet.\n" RESET);
        return;
    }

    int maxLength = longestNameFromMatches(matches, matchCount);
    if(maxLength < 8)
        maxLength = 8;
    if(maxLength > COL_WIDTH)
        maxLength = COL_WIDTH;

    char player1Format[COL_WIDTH + 1];
    char player2Format[COL_WIDTH + 1];

    printf("\n" YELLOW "=== Matches on " WHITE "%s" YELLOW " ===" RESET "\n", targetDate);
    printf(BLUE "| %-4s | %-12s | %-5s | %-*s | %-5s | %-*s | %-5s | %-7s |" RESET "\n", "ID", "Date", "Mode", maxLength, "Player 1", "Score", maxLength, "Player 2", "Score", "Outcome");
    printf(RED "+------+--------------+-------+");
    for (int i = 0; i < maxLength + 2; i++)
        printf("-");
    printf("+-------+");
    for (int i = 0; i < maxLength + 2; i++)
        printf("-");
    printf("+-------+---------+" RESET "\n");

    int check=0;
    for (int i=0; i<matchCount; i++)
    {
        if(strcmp(matches[i].date, targetDate) != 0)
        {
            continue;
        }
        check=1;
        const char *modeStr = (matches[i].mode == PVP) ? "PVP" : "PVC";
        const char *outcomeStr;
        formatColName(matches[i].p1Name, player1Format, COL_WIDTH);
        formatColName(matches[i].p2Name, player2Format, COL_WIDTH);
        if(matches[i].outcome == DRAW)
            outcomeStr = "Draw";
        else if(matches[i].outcome == P1_WIN)
            outcomeStr = "P1 Win";
        else
            outcomeStr = "P2 Win";

        printf(RED "|" WHITE " %-4d " RED "|" WHITE " %-12s " RED "|" WHITE " %-6s" RED "|" BLUE " %-*s " RED "|" WHITE " %-5d " RED "|" BLUE " %-*s " RED "|" WHITE " %-5d " RED "|" WHITE " %-7s " RED "|" RESET "\n", matches[i].id, matches[i].date, modeStr, maxLength, player1Format, matches[i].p1Score, maxLength, player2Format, matches[i].p2Score, outcomeStr);
    }
    if(!check)
    {
        printf(RED "No matches found for the specified date.\n" RESET);
    }
}

void recentMatches(void)
{
    Match matches[MAX_MATCHES];
    int matchCount = 0;
    storage_load_match_records(matches, &matchCount);
    if(matchCount == 0)
    {
        printf(RED "No recorded matches yet.\n" RESET);
        return;
    }

    for (int i=0; i<matchCount-1; i++)
    {
        for (int j=i+1; j<matchCount; j++)
        {
            if(strcmp(matches[i].timestamp, matches[j].timestamp) < 0)
            {
                Match temp = matches[i];
                matches[i] = matches[j];
                matches[j] = temp;
            }
        }
    }

    int maxLength = longestNameFromMatches(matches, matchCount);
    if(maxLength < 8)
        maxLength = 8;
    if(maxLength > COL_WIDTH)
        maxLength = COL_WIDTH;

    char player1Format[COL_WIDTH + 1];
    char player2Format[COL_WIDTH + 1];

    printf(YELLOW "=== Recent Matches ===" RESET "\n");
    printf(BLUE "| %-4s | %-20s | %-5s | %-*s | %-5s | %-*s | %-5s | %-7s |" RESET "\n", "ID", "TimeStamp", "Mode", maxLength, "Player 1", "Score", maxLength, "Player 2", "Score", "Outcome");
    printf(RED "+------+----------------------+-------+");
    for (int i = 0; i < maxLength + 2; i++)
        printf("-");
    printf("+-------+");
    for (int i = 0; i < maxLength + 2; i++)
        printf("-");
    printf("+-------+---------+" RESET "\n");

    for (int i=0; i<5; i++)
    {
        if(i >= matchCount)
            break;

        const char *modeStr = (matches[i].mode == PVP) ? "PVP" : "PVC";
        const char *outcomeStr;
        formatColName(matches[i].p1Name, player1Format, COL_WIDTH);
        formatColName(matches[i].p2Name, player2Format, COL_WIDTH);

        if(matches[i].outcome == DRAW)
            outcomeStr = "Draw";
        else if(matches[i].outcome == P1_WIN)
            outcomeStr = "P1 Win";
        else
            outcomeStr = "P2 Win";
        printf(RED "|" WHITE " %-4d " RED "|" WHITE " %-20s " RED "|" WHITE " %-6s" RED "|" BLUE " %-*s " RED "|" WHITE " %-5d " RED "|" BLUE " %-*s " RED "|" WHITE " %-5d " RED "|" WHITE " %-7s " RED "|" RESET "\n", matches[i].id, matches[i].timestamp, modeStr, maxLength, player1Format, matches[i].p1Score, maxLength, player2Format, matches[i].p2Score, outcomeStr);
    }
}

void leaderboardMenu(void)
{
    int choice=0;

    while (choice!=6)
    {
        clear_screen();
        printf(YELLOW "==================================================\n");
        printf("      LEADERBOARD & MATCH HISTORY QUERIES\n");
        printf("==================================================" RESET "\n\n");
        printf(BLUE " [1] " RESET "Top Players Leaderboard\n");
        printf(BLUE " [2] " RESET "Search by Player Name (Profile & History)\n");
        printf(BLUE " [3] " RESET "Highest Score Record Lookup\n");
        printf(BLUE " [4] " RESET "Recent 5 Matches\n");
        printf(BLUE " [5] " RESET "Filter Matches by Date (DD/MM/YYYY)\n");
        printf(BLUE " [6] " RESET "Back to Main Menu\n\n");

        choice = read_int(YELLOW "Please select an option [1-6]: " RESET, 1, 6);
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
