#include "history.h"

void initHistory(MoveHistory *h) {
    h->undoTop = -1;
    h->redoTop = -1;
}

void recordMove(MoveHistory *h, int row, int col, char piece, int player, int pointsEarned) {
    if (h->undoTop >= MAX_MOVES - 1) {
        return;
    }
    h->undoTop++;
    h->undoStack[h->undoTop].row = row;
    h->undoStack[h->undoTop].col = col;
    h->undoStack[h->undoTop].piece = piece;
    h->undoStack[h->undoTop].player = player;
    h->undoStack[h->undoTop].pointsEarned = pointsEarned;
    h->redoTop = -1;
}

int canUndo(const MoveHistory *h) {
    return (h->undoTop >= 0);
}

int canRedo(const MoveHistory *h) {
    return (h->redoTop >= 0);
}

static int undoSingleStep(MoveHistory *h, char board[ROWS][COLS], int *currentTurn, int *movesCount, int *scoreP1, int *scoreP2) {
    if (!canUndo(h)) {
        return 0;
    }
    Move m = h->undoStack[h->undoTop];
    h->undoTop--;
    h->redoTop++;
    h->redoStack[h->redoTop] = m;
    board[m.row][m.col] = EMPTY;
    (*movesCount)--;
    *currentTurn = m.player;

    if (m.player == PLAYER_1) {
        *scoreP1 -= m.pointsEarned;
    } else {
        *scoreP2 -= m.pointsEarned;
    }
    return 1;
}

static int redoSingleStep(MoveHistory *h, char board[ROWS][COLS], int *currentTurn, int *movesCount, int *scoreP1, int *scoreP2) {
    if (!canRedo(h)) {
        return 0;
    }

    Move m = h->redoStack[h->redoTop];
    h->redoTop--;
    h->undoTop++;
    h->undoStack[h->undoTop] = m;
    board[m.row][m.col] = m.piece;
    (*movesCount)++;
    *currentTurn = (m.player == 1) ? 2 : 1;

    if (m.player == PLAYER_1) {
        *scoreP1 += m.pointsEarned;
    } else {
        *scoreP2 += m.pointsEarned;
    }
    return 1;
}

int undoMove(MoveHistory *h, char board[ROWS][COLS], int *currentTurn, int *movesCount, int *scoreP1, int *scoreP2, int isPvC) {
    if (!canUndo(h)) {
        return 0;
    }
    int undone = 0;
    undone += undoSingleStep(h, board, currentTurn, movesCount, scoreP1, scoreP2);
    if (isPvC && undone == 1 &&
        h->redoStack[h->redoTop].player == 2 &&
        canUndo(h)) {
        undone += undoSingleStep(h, board, currentTurn, movesCount, scoreP1, scoreP2);
    }
    return undone;
}

int redoMove(MoveHistory *h, char board[ROWS][COLS], int *currentTurn, int *movesCount, int *scoreP1, int *scoreP2, int isPvC) {
    if (!canRedo(h)) {
        return 0;
    }

    int redone = 0;
    redone += redoSingleStep(h, board, currentTurn, movesCount, scoreP1, scoreP2);
    if (isPvC && redone == 1 &&
        h->undoStack[h->undoTop].player == 1 &&
        canRedo(h)) {
        redone += redoSingleStep(h, board, currentTurn, movesCount, scoreP1, scoreP2);
    }
    return redone;
}

void restartGame(char board[ROWS][COLS], MoveHistory *h, int *scoreP1, int *scoreP2, int *currentTurn, int *movesCount) {
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            board[r][c] = EMPTY;
        }
    }

    initHistory(h);
    *scoreP1 = 0;
    *scoreP2 = 0;
    *currentTurn = 1;
    *movesCount = 0;
}