#include <stddef.h>
#include "history.h"

void initHistory(Game *state) {
    if (state == NULL) {
        return;
    }
    state->undoTop = -1;
    state->redoTop = -1;
}

void addmove(Game *state, int row, int col, char piece, int player, int points) {
    if (state == NULL || state->undoTop >= MAX_MOVES - 1) {
        return;
    }
    state->undoTop++;
    state->undoStack[state->undoTop].row = row;
    state->undoStack[state->undoTop].col = col;
    state->undoStack[state->undoTop].piece = piece;
    state->undoStack[state->undoTop].player = player;
    state->undoStack[state->undoTop].points = points;
    state->redoTop = -1;
}

int canUndo(const Game *state) {
    return (state != NULL && state->undoTop >= 0);
}

int canRedo(const Game *state) {
    return (state != NULL && state->redoTop >= 0);
}

static int undoSingleStep(Game *state) {
    if (!canUndo(state)) {
        return 0;
    }
    Move m = state->undoStack[state->undoTop];
    state->undoTop--;
    state->redoTop++;
    state->redoStack[state->redoTop] = m;
    state->board[m.row][m.col] = EMPTY;
    state->moves--;
    state->turn = m.player;

    if (m.player == P1) {
        state->p1.score -= m.points;
    } else {
        state->p2.score -= m.points;
    }
    return 1;
}

static int redoSingleStep(Game *state) {
    if (!canRedo(state)) {
        return 0;
    }
    Move m = state->redoStack[state->redoTop];
    state->redoTop--;
    state->undoTop++;
    state->undoStack[state->undoTop] = m;
    state->board[m.row][m.col] = m.piece;
    state->moves++;
    state->turn = (m.player == P1) ? P2 : P1;

    if (m.player == P1) {
        state->p1.score += m.points;
    } else {
        state->p2.score += m.points;
    }
    return 1;
}

int undoMove(Game *state) {
    if (!canUndo(state)) {
        return 0;
    }
    int isPvC = (state->mode == PVC);
    int undone = 0;
    undone += undoSingleStep(state);
    if (isPvC && undone == 1 &&
        state->redoStack[state->redoTop].player == P2 &&
        canUndo(state)) {
        undone += undoSingleStep(state);
    }
    return undone;
}

int redoMove(Game *state) {
    if (!canRedo(state)) {
        return 0;
    }
    int isPvC = (state->mode == PVC);
    int redone = 0;
    redone += redoSingleStep(state);
    if (isPvC && redone == 1 &&
        state->undoStack[state->undoTop].player == P1 &&
        canRedo(state)) {
        redone += redoSingleStep(state);
    }
    return redone;
}

void restartGame(Game *state) {
    if (state == NULL) {
        return;
    }
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            state->board[r][c] = EMPTY;
        }
    }

    initHistory(state);
    state->p1.score = 0;
    state->p2.score = 0;
    state->turn = P1;
    state->moves = 0;
}
