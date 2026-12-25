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