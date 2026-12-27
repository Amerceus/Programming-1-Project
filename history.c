#include <stddef.h>
#include "history.h"

void initHistory(GameState *state) {
    if (state == NULL) {
        return;
    }
    state->undoTop = -1;
    state->redoTop = -1;
}

void recordMove(GameState *state, int row, int col, char piece, int player, int pointsEarned) {
    if (state == NULL || state->undoTop >= MAX_MOVES - 1) {
        return;
    }
    state->undoTop++;
    state->undoStack[state->undoTop].row = row;
    state->undoStack[state->undoTop].col = col;
    state->undoStack[state->undoTop].piece = piece;
    state->undoStack[state->undoTop].player = player;
    state->undoStack[state->undoTop].pointsEarned = pointsEarned;
    state->redoTop = -1;
}

int canUndo(const GameState *state) {
    return (state != NULL && state->undoTop >= 0);
}

int canRedo(const GameState *state) {
    return (state != NULL && state->redoTop >= 0);
}

static int undoSingleStep(GameState *state) {
    if (!canUndo(state)) {
        return 0;
    }
    Move m = state->undoStack[state->undoTop];
    state->undoTop--;
    state->redoTop++;
    state->redoStack[state->redoTop] = m;
    state->board[m.row][m.col] = EMPTY_CELL;
    state->moveCount--;
    state->currentTurn = m.player;

    if (m.player == PLAYER_1) {
        state->player1.score -= m.pointsEarned;
    } else {
        state->player2.score -= m.pointsEarned;
    }
    return 1;
}

static int redoSingleStep(GameState *state) {
    if (!canRedo(state)) {
        return 0;
    }
    Move m = state->redoStack[state->redoTop];
    state->redoTop--;
    state->undoTop++;
    state->undoStack[state->undoTop] = m;
    state->board[m.row][m.col] = m.piece;
    state->moveCount++;
    state->currentTurn = (m.player == PLAYER_1) ? PLAYER_2 : PLAYER_1;

    if (m.player == PLAYER_1) {
        state->player1.score += m.pointsEarned;
    } else {
        state->player2.score += m.pointsEarned;
    }
    return 1;
}

int undoMove(GameState *state) {
    if (!canUndo(state)) {
        return 0;
    }
    int isPvC = (state->mode == MODE_PVC);
    int undone = 0;
    undone += undoSingleStep(state);
    if (isPvC && undone == 1 &&
        state->redoStack[state->redoTop].player == PLAYER_2 &&
        canUndo(state)) {
        undone += undoSingleStep(state);
    }
    return undone;
}

int redoMove(GameState *state) {
    if (!canRedo(state)) {
        return 0;
    }
    int isPvC = (state->mode == MODE_PVC);
    int redone = 0;
    redone += redoSingleStep(state);
    if (isPvC && redone == 1 &&
        state->undoStack[state->undoTop].player == PLAYER_1 &&
        canRedo(state)) {
        redone += redoSingleStep(state);
    }
    return redone;
}

void restartGame(GameState *state) {
    if (state == NULL) {
        return;
    }
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            state->board[r][c] = EMPTY_CELL;
        }
    }

    initHistory(state);
    state->player1.score = 0;
    state->player2.score = 0;
    state->currentTurn = PLAYER_1;
    state->moveCount = 0;
}