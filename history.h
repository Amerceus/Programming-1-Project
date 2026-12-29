#ifndef HISTORY_H
#define HISTORY_H

#include "definitions.h"

void initHistory(Game *state);
void addmove(Game *state, int row, int col, char piece, int player, int points);
int canUndo(const Game *state);
int canRedo(const Game *state);
int undoMove(Game *state);
int redoMove(Game *state);
void restartGame(Game *state);

#endif