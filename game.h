#ifndef GAME_H
#define GAME_H

#include "types.h"

int putoplace(int row, int col, char piece, char board[ROWS][COLS]);
int moving(int col, char piece);
#endif