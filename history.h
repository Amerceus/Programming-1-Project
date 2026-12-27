#ifndef HISTORY_H
#define HISTORY_H
#include "types.h"
#include "scoring.h"

typedef struct {
    Move undoStack[MAX_MOVES];
    int undoTop;
    Move redoStack[MAX_MOVES];
    int redoTop;
} MoveHistory;

void initHistory(MoveHistory *h);
void recordMove(MoveHistory *h, int row, int col, char piece, int player, int pointsEarned);
int canUndo(const MoveHistory *h);
int canRedo(const MoveHistory *h);
int undoMove(MoveHistory *h, char board[ROWS][COLS], int *currentTurn, int *movesCount, int *scoreP1, int *scoreP2, int isPvC);
int redoMove(MoveHistory *h, char board[ROWS][COLS], int *currentTurn, int *movesCount, int *scoreP1, int *scoreP2, int isPvC);
void restartGame(char board[ROWS][COLS], MoveHistory *h, int *scoreP1, int *scoreP2, int *currentTurn, int *movesCount);
#endif