#ifndef SCORING_H
#define SCORING_H

#include "definitions.h"

int calculatecurrentscore(char board[ROWS][COLS], int row, int col, char piece);
int calculatePlayerScore(char board[ROWS][COLS], char piece);
void recalculateScores(char board[ROWS][COLS], int *scoreP1, int *scoreP2);

#endif