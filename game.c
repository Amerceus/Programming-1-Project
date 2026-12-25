#include <stdio.h>
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "queries.h"
#include "types.h"
#include "history.h"
#include "scoring.h"
#include "game.h"

GameState gameHistory[MAX_MOVES + 1];
int currentStep = 0;
int maxStep = 0;

int putoplace(int row, int col, char piece, char board[ROWS][COLS])
{
    if (row < 0 || row >= ROWS || col < 0 || col >= COLS)
    {
        return 0; // Out of bounds
    }
    if (board[row][col] != ' ')
    {
        return 0; // Cell already occupied
    }
    board[row][col] = piece;
    return 1; // Successful placement
}

int moving(int col, char piece)
{
    if (currentStep >= MAX_MOVES)
        return -1;

    gameHistory[currentStep + 1] = gameHistory[currentStep];

    for (int row = ROWS - 1; row >= 0; row--)
    {
        if (putoplace(row, col, piece, gameHistory[currentStep + 1].board))
        {
            currentStep++;
            maxStep = currentStep;
            gameHistory[currentStep].moveCount = currentStep;
            return row;
        }
    }
    return -1;
}
void boardbegining(char board[ROWS][COLS])
{
    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            board[i][j] = ' ';
        }
    }
}

void HUDprint(GameState *gameState)
{
    printf(COLOR_WHITE "CONNECT 4  |  GAME ID: %d  |  MODE: %s\n", gameState->gameId, (gameState->mode == 1) ? "PvP" : "PvC");
    printf(COLOR_BLUE " player 1 (%c):%s (age: %d)          score: %d\n", gameState->player1.piece, gameState->player1.fullName, gameState->player1.age, gameState->player1.score);
    printf(COLOR_BLUE " player 2 (%c):%s (age: %d)          score: %d\n", gameState->player2.piece, gameState->player2.fullName, gameState->player2.age, gameState->player2.score);
    printf(COLOR_YELLOW "current turn:%s [%c]\n", (gameState->currentTurn == 1) ? gameState->player1.fullName : gameState->player2.fullName, (gameState->currentTurn == 1) ? gameState->player1.piece : gameState->player2.piece);
    printf(COLOR_YELLOW "     === Game  Board ===" COLOR_RESET "\n");
    printf(COLOR_WHITE "  1   2   3   4   5   6   7\n" COLOR_RESET);
    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            if (j == 6)
            {
                printf(COLOR_RED "+---+" COLOR_RESET);
                printf("\n");
                break;
            }
            printf(COLOR_RED "+---" COLOR_RESET);
        }
        printf(COLOR_RED "|" COLOR_RESET);
        for (int j = 0; j < COLS; j++)
        {
            printf(COLOR_WHITE " %c " COLOR_RED "|" COLOR_RESET, gameState->board[i][j]);
        }
        printf("\n");
    }
    printf(COLOR_RED "+---+---+---+---+---+---+---+\n" COLOR_RESET);
    printf(COLOR_GREEN "[1-7] drop | [U] undo | [R] redo | [N] new game | [S] save | [Q] quit" COLOR_RESET "\n");
}
void playing(GameState *gameState)
{
 gameHistory[0] = *gameState;
boardbegining(gameHistory[0].board);
    currentStep = 0;
    maxStep = 0;
    gameHistory[0].currentTurn = PLAYER_1;
    gameHistory[0].player1.piece = 'X';
    gameHistory[0].player2.piece = 'O';
    while (currentStep < MAX_MOVES){
        HUDprint(&gameHistory[currentStep]); 
        char input[10];
        printf(COLOR_YELLOW "enter a move (1-7) or a commad for the last bar: " COLOR_RESET);
        if (!fgets(input, sizeof(input), stdin))
        {
            printf(COLOR_RED "error in the input\n please try again\n" COLOR_RESET);
            continue;
        }
         if (input[0] >= '1' && input[0] <= '7')
        {
            moving(input[0] - '1', (gameHistory[currentStep].currentTurn == PLAYER_1) ? gameHistory[currentStep].player1.piece : gameHistory[currentStep].player2.piece);
        }
        else if (input[0] =='q'||input[0]=='Q'){
            printf(COLOR_YELLOW "quitting the game...\n" COLOR_RESET);
            break;
        }
        else {
            printf(COLOR_RED "invalid input\n please try again\n" COLOR_RESET);
            continue;
        }
        gameHistory[currentStep].currentTurn = (currentStep % 2 == 0) ? PLAYER_1 : PLAYER_2;
        recalculateScores(gameHistory[currentStep].board,&gameHistory[currentStep].player1.score,&gameHistory[currentStep].player2.score);
    }
}