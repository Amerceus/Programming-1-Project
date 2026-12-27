#include <stddef.h>
#include "scoring.h"

static int inBounds(int r, int c) {
    return (r >= 0 && r < ROWS && c >= 0 && c < COLS);
}

static int pointsForChain(int length) {
    if (length == 4) {
        return 100;
    } else if (length == 5) {
        return 150;
    } else if (length == 6) {
        return 200;
    } else if (length >= 7) {
        /* Change back to 200 if your rubric caps scores at 6 in a row */
        return 250;
    }
    return 0;
}

int calculateMoveScore(char board[ROWS][COLS], int row, int col, char piece) {
    if (board == NULL || piece == EMPTY_CELL || !inBounds(row, col)) {
        return 0;
    }

    const int dr[4] = {0, 1, 1, 1};
    const int dc[4] = {1, 0, 1, -1};
    int earned = 0;

    for (int d = 0; d < 4; d++) {
        int length = 1;

        int r = row + dr[d];
        int c = col + dc[d];
        while (inBounds(r, c) && board[r][c] == piece) {
            length++;
            r += dr[d];
            c += dc[d];
        }

        r = row - dr[d];
        c = col - dc[d];
        while (inBounds(r, c) && board[r][c] == piece) {
            length++;
            r -= dr[d];
            c -= dc[d];
        }

        earned += pointsForChain(length);
    }

    return earned;
}

int calculatePlayerScore(char board[ROWS][COLS], char piece) {
    if (board == NULL || piece == EMPTY_CELL) {
        return 0;
    }

    const int dr[4] = {0, 1, 1, 1};
    const int dc[4] = {1, 0, 1, -1};

    int totalScore = 0;

    for (int d = 0; d < 4; d++) {
        for (int r = 0; r < ROWS; r++) {
            for (int c = 0; c < COLS; c++) {
                if (board[r][c] != piece) {
                    continue;
                }

                /* Only start counting at the beginning of a contiguous chain */
                int prevR = r - dr[d];
                int prevC = c - dc[d];
                if (inBounds(prevR, prevC) && board[prevR][prevC] == piece) {
                    continue;
                }

                int length = 0;
                int currR = r;
                int currC = c;
                while (inBounds(currR, currC) && board[currR][currC] == piece) {
                    length++;
                    currR += dr[d];
                    currC += dc[d];
                }

                totalScore += pointsForChain(length);
            }
        }
    }

    return totalScore;
}

void recalculateScores(char board[ROWS][COLS], int *scoreP1, int *scoreP2) {
    if (board == NULL) {
        if (scoreP1 != NULL) {
            *scoreP1 = 0;
        }
        if (scoreP2 != NULL) {
            *scoreP2 = 0;
        }
        return;
    }

    if (scoreP1 != NULL) {
        *scoreP1 = calculatePlayerScore(board, P1_PIECE);
    }
    if (scoreP2 != NULL) {
        *scoreP2 = calculatePlayerScore(board, P2_PIECE);
    }
}