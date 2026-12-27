#ifndef HISTORY_H
#define HISTORY_H

#include "definitions.h"

void initHistory(GameState *state);
void recordMove(GameState *state, int row, int col, char piece, int player, int pointsEarned);
int canUndo(const GameState *state);
int canRedo(const GameState *state);
int undoMove(GameState *state);
int redoMove(GameState *state);
void restartGame(GameState *state);

#endif