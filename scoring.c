#include <stddef.h>
#include "scoring.h"

static int inBounds(int r, int c) {
    return (r >= 0 && r < ROWS && c >= 0 && c < COLS);
}

static int pointsForChain(int length) {
    if (length == 4) {
        return SCORE_CHAIN_4;
    } else if (length == 5) {
        return SCORE_CHAIN_5;
    } else if (length == 6) {
        return SCORE_CHAIN_6;
    } else if (length >= 7) {
        /* Change to SCORE_CHAIN_6 if your rubric caps scores at 6 in a row */
        return 250;
    }
    return 0;
}

static int countDirection(char board[ROWS][COLS], int row, int col, int dr, int dc, char piece) {
    int count = 0;
    int r = row + dr;
    int c = col + dc;

    while (inBounds(r, c) && board[r][c] == piece) {
        count++;
        r += dr;
        c += dc;
    }

    return count;
}

int calculateMoveScore(char board[ROWS][COLS], int row, int col, char piece) {
    if (board == NULL || piece == EMPTY_CELL || !inBounds(row, col)) {
        return 0;
    }

    const int dr[4] = {0, 1, 1, 1};
    const int dc[4] = {1, 0, 1, -1};
    int earned = 0;

    for (int d = 0; d < 4; d++) {
        int length = 1
                   + countDirection(board, row, col, dr[d], dc[d], piece)
                   + countDirection(board, row, col, -dr[d], -dc[d], piece);
        earned += pointsForChain(length);
    }

    return earned;
}