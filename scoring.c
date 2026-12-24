#include "scoring.h"
static int inBounds(int r, int c) {
    return (r >= 0 && r < ROWS && c >= 0 && c < COLS);
}
static int pointsForChain(int length) {
    if (length == 4) {
        return 100;
    } else if (length == 5) {
        return 150;
    } else if (length >= 6) {
        return 200;
    }
    return 0;
}

int calculatePlayerScore(const char board[ROWS][COLS], char piece) {
    /* Four unique scan directions: right, down, diag-down-right, diag-down-left */
    const int dr[4] = {0, 1, 1, 1};
    const int dc[4] = {1, 0, 1, -1};

    int totalScore = 0;

    for (int d = 0; d < 4; d++) {
        for (int r = 0; r < ROWS; r++) {
            for (int c = 0; c < COLS; c++) {
                if (board[r][c] != piece) {
                    continue;
                }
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
void recalculateScores(const char board[ROWS][COLS], int *scoreP1, int *scoreP2) {
    *scoreP1 = calculatePlayerScore(board, P1_PIECE);
    *scoreP2 = calculatePlayerScore(board, P2_PIECE);
}