#ifndef GAME_H
#define GAME_H

#include "definitions.h"

int putoplace(int row, int col, char piece, char board[ROWS][COLS]);
int moving(int col, char piece, char board[ROWS][COLS]);
void boardbeginning(char board[ROWS][COLS]);
void HUDprint(GameState *gameState);
void setup_new_game(GameState *gameState, int mode);
void playing(GameState *gameState);
#endif