#ifndef SCORING_H
#define SCORING_H

#include "types.h"

#ifndef ROWS
#define ROWS 6
#endif

#ifndef COLS
#define COLS 7
#endif

#ifndef EMPTY
#define EMPTY ' '
#endif

#ifndef P1_PIECE
#define P1_PIECE 'X'
#endif

#ifndef P2_PIECE
#define P2_PIECE 'O'
#endif

int calculatePlayerScore(char board[ROWS][COLS], char piece);
void recalculateScores(char board[ROWS][COLS], int *scoreP1, int *scoreP2);
int calculateMoveScore(char board[ROWS][COLS], int row, int col, char piece);
#endif