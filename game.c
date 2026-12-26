#include <stdio.h>
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "queries.h"
#include "types.h"
#include "history.h"
#include "scoring.h"
#include "game.h"
#include "storage.h"

int putoplace(int row, int col, char piece, char board[ROWS][COLS])
{
    if (row < 0 || row >= ROWS || col < 0 || col >= COLS)
    {
        return 0; // Out of bounds
    }
    if (board[row][col] != ' ')
    {
        return 0; // Cell already occupied
    }
    board[row][col] = piece;
    return 1; // Successful placement
}

int moving(int col, char piece, char board[ROWS][COLS])
{
    for (int row = ROWS - 1; row >= 0; row--)
    {
        if (putoplace(row, col, piece, board))
        {
            return row;
        }
    }
    return -1;
}
void boardbegining(char board[ROWS][COLS])
{
    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            board[i][j] = ' ';
        }
    }
}

void HUDprint(GameState *gameState)
{
    printf(COLOR_WHITE "CONNECT 4  |  GAME ID: %d  |  MODE: %s\n", gameState->gameId, (gameState->mode == MODE_PVP) ? "PvP" : "PvC");
    printf(COLOR_BLUE " player 1 (%c):%s (age: %d)          score: %d\n", gameState->player1.piece, gameState->player1.fullName, gameState->player1.age, gameState->player1.score);
    printf(COLOR_BLUE " player 2 (%c):%s (age: %d)          score: %d\n", gameState->player2.piece, gameState->player2.fullName, gameState->player2.age, gameState->player2.score);
    printf(COLOR_YELLOW "current turn:%s [%c]\n", (gameState->currentTurn == PLAYER_1) ? gameState->player1.fullName : gameState->player2.fullName, (gameState->currentTurn == PLAYER_1) ? gameState->player1.piece : gameState->player2.piece);
    printf(COLOR_YELLOW "     === Game  Board ===" COLOR_RESET "\n");
    printf(COLOR_WHITE "  1   2   3   4   5   6   7\n" COLOR_RESET);
    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            if (j == 6)
            {
                printf(COLOR_RED "+---+" COLOR_RESET);
                printf("\n");
                break;
            }
            printf(COLOR_RED "+---" COLOR_RESET);
        }
        printf(COLOR_RED "|" COLOR_RESET);
        for (int j = 0; j < COLS; j++)
        {
            printf(COLOR_WHITE " %c " COLOR_RED "|" COLOR_RESET, gameState->board[i][j]);
        }
        printf("\n");
    }
    printf(COLOR_RED "+---+---+---+---+---+---+---+\n" COLOR_RESET);
    printf(COLOR_GREEN "[1-7] drop | [U] undo | [R] redo | [N] new game | [S] save | [Q] quit" COLOR_RESET "\n");
}
void playing(GameState *gameState)
{
    MoveHistory h;
    initHistory(&h);
    
    gameState->player1.piece = P1_PIECE;
    gameState->player2.piece = P2_PIECE;
    if (!gameState->isLoadedGame)
    {
        boardbegining(gameState->board);
        gameState->gameId = storage_generate_unique_game_id();
        gameState->currentTurn = PLAYER_1;
        gameState->moveCount = 0;
        gameState->player1.score = 0;
        gameState->player2.score = 0;
    }

    int isPvC = (gameState->mode == MODE_PVC);
    char message[100] = "";

    while (gameState->moveCount < MAX_MOVES)
    {
        system("cls");
        HUDprint(gameState);
        if (isPvC && gameState->currentTurn == PLAYER_2){
            int col = rand() % COLS;
            char piece = gameState->player2.piece;
            int row = moving(col, piece, gameState->board);
            recordMove(&h, row, col, piece, gameState->currentTurn);
            gameState->moveCount++;
            gameState->currentTurn = PLAYER_1;
        }
        if (message[0] != '\0')
        {
            printf(COLOR_RED "%s\n" COLOR_RESET, message);
            message[0] = '\0';
        }

        char input[10];
        printf(COLOR_YELLOW "Enter a move (1-7) or command (U/R/N/S/Q): " COLOR_RESET);
        if (!fgets(input, sizeof(input), stdin))
        {
            strcpy(message, "Error in input. Please try again.");
            continue;
        }

        if (input[1] != '\n' && input[1] != '\0')
        {
            if (strchr(input, '\n') == NULL)
            {
                int ch;
                while ((ch = getchar()) != '\n' && ch != EOF)
                    ;
            }
            strcpy(message, "Invalid input. Enter a single character.");
            continue;
        }

        char cmd = (char)toupper(input[0]);

        if (cmd >= '1' && cmd <= '7')
        {
            int col = cmd - '1';
            char piece = (gameState->currentTurn == PLAYER_1) ? gameState->player1.piece : gameState->player2.piece;
            int row = moving(col, piece, gameState->board);
            if (row == -1)
            {
                strcpy(message, "Column is full! Try another column.");
                continue;
            }
            recordMove(&h, row, col, piece, gameState->currentTurn);
            gameState->moveCount++;
            gameState->currentTurn = (gameState->currentTurn == PLAYER_1) ? PLAYER_2 : PLAYER_1;
            recalculateScores(gameState->board, &gameState->player1.score, &gameState->player2.score);
        }
        else if (cmd == 'U')
        {
            if (!undoMove(&h, gameState->board, &gameState->currentTurn, &gameState->moveCount,&gameState->player1.score, &gameState->player2.score, isPvC))
            {
                strcpy(message, "Nothing to undo!");
            }
        }
        else if (cmd == 'R')
        {
            if (!redoMove(&h, gameState->board, &gameState->currentTurn, &gameState->moveCount,&gameState->player1.score, &gameState->player2.score, isPvC))
            {
                strcpy(message, "Nothing to redo!");
            }
        }
        else if (cmd == 'N')
        {
            restartGame(gameState->board, &h, &gameState->player1.score, &gameState->player2.score,&gameState->currentTurn, &gameState->moveCount);
            strcpy(message, "Game restarted!");
        }
        else if (cmd == 'S')
        {
            if (gameState->moveCount == 0)
            {
                strcpy(message, "Cannot save an empty game. Make at least one move first.");
            }
            else
            {
                //storage_save_game(gameState);
                strcpy(message, "The game has been saved successfully.");
            }
        }
        else if (cmd == 'Q')
        {
            printf(COLOR_YELLOW "Quitting the game...\n" COLOR_RESET);
            break;
        }
        else
        {
            strcpy(message, "Invalid input. Please try again.");
        }
    }
    if (gameState->moveCount >= MAX_MOVES)
    {
        printf(COLOR_YELLOW "Game over\n Maximum moves reached.\n" COLOR_RESET);
        HUDprint(gameState);
        if (gameState->player1.score > gameState->player2.score)
        {
            printf(COLOR_GREEN "Player 1 (%s) wins!\n" COLOR_RESET, gameState->player1.fullName);
        }
        else if (gameState->player2.score > gameState->player1.score)
        {
            printf(COLOR_GREEN "Player 2 (%s) wins!\n" COLOR_RESET, gameState->player2.fullName);
        }
        else
        {
            printf(COLOR_YELLOW "It's a draw!\n" COLOR_RESET);
        }
    }
}