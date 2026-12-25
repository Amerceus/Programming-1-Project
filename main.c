#include <stdio.h>
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include "queries.h"
#include "types.h"
#include "history.h"
#include "scoring.h"
#include "game.h"
int main()
{
    char board[ROWS][COLS];
    GameState gameState={0};
    gameState.mode=MODE_PVP;
    boardbegining(gameState.board);
    HUDprint(&gameState);
    playing(&gameState);
    srand(time(NULL));
    return 0;
}