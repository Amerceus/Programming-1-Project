#include <stddef.h>
#include "scoring.h"

static int inBounds(int row, int col) {
    return (row >= 0 && row < ROWS && col >= 0 && col < COLS);
}

static int pointsForChain(int chainLength) {
    if (chainLength == 4) {
        return SCORE_CHAIN_4;
    } else if (chainLength == 5) {
        return SCORE_CHAIN_5;
    } else if (chainLength == 6) {
        return SCORE_CHAIN_6;
    } else if (chainLength == 7) {
        return SCORE_CHAIN_7;
    }
    return 0;
}

static int countDirection(char board[ROWS][COLS], int startRow, int startCol, int rowStep, int colStep, char piece) {
    int matchingPieces = 0;
    int currentRow = startRow + rowStep;
    int currentCol = startCol + colStep;

    while (inBounds(currentRow, currentCol) && board[currentRow][currentCol] == piece) {
        matchingPieces++;
        currentRow += rowStep;
        currentCol += colStep;
    }

    return matchingPieces;
}

int calculatecurrentscore(char board[ROWS][COLS], int row, int col, char piece) {
    if (board == NULL || piece == EMPTY_CELL || !inBounds(row, col)) {
        return 0;
    }

    const int rowDirections[4] = {0, 1, 1, 1};
    const int colDirections[4] = {1, 0, 1, -1};
    int pointsEarned = 0;

    for (int dir = 0; dir < 4; dir++) {
        int chainLength = 1
                        + countDirection(board, row, col, rowDirections[dir], colDirections[dir], piece)
                        + countDirection(board, row, col, -rowDirections[dir], -colDirections[dir], piece);
        pointsEarned += pointsForChain(chainLength);
    }

    return pointsEarned;
}