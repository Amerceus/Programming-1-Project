#ifndef GAME_H
#define GAME_H

#include "types.h"

int putoplace(int row, int col, char piece, char board[ROWS][COLS]);
int moving(int col, char piece, char board[ROWS][COLS]);
void boardbegining(char board[ROWS][COLS]);
void HUDprint(GameState *gameState);
void playing(GameState *gameState);
#endif