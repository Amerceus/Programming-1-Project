#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "input.h"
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

static void registerSinglePlayer(Player *p, int playerNum)
{
    char first[NAME_LEN + 1];
    char middle[NAME_LEN + 1];
    char last[NAME_LEN + 1];

    printf(COLOR_BLUE "\n--- Player %d Registration ---\n" COLOR_RESET, playerNum);
    read_name(COLOR_YELLOW "Enter First Name: " COLOR_RESET, first);
    read_name(COLOR_YELLOW "Enter Middle Name: " COLOR_RESET, middle);
    read_name(COLOR_YELLOW "Enter Last Name: " COLOR_RESET, last);

    strcpy(p->fullName, first);
    strcat(p->fullName, " ");
    strcat(p->fullName, middle);
    strcat(p->fullName, " ");
    strcat(p->fullName, last);
    p->age = read_int(COLOR_YELLOW "Enter Age (5-120): " COLOR_RESET, MIN_AGE, MAX_AGE);
    p->score = 0;
}

void setup_new_game(GameState *gameState, int mode)
{
    gameState->mode = mode;
    gameState->isLoadedGame = 0;

    registerSinglePlayer(&gameState->player1, 1);
    gameState->player1.piece = P1_PIECE;

    if (gameState->mode == MODE_PVP)
    {
        do
        {
            registerSinglePlayer(&gameState->player2, 2);
            if (strcmp(gameState->player1.fullName, gameState->player2.fullName) == 0)
            {
                printf(COLOR_RED "Player 2 must have a different name from Player 1.\n" COLOR_RESET);
            }
        } while (strcmp(gameState->player1.fullName, gameState->player2.fullName) == 0);
    }
    else
    {
        strcpy(gameState->player2.fullName, "Computer");
        gameState->player2.age = 0;
        gameState->player2.score = 0;
    }
    gameState->player2.piece = P2_PIECE;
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
        if (gameState->gameId == -1)
        {
            printf(COLOR_RED "Error: Could not generate a unique Game ID.\n" COLOR_RESET);
            return;
        }
        get_timestamp(gameState->timestamp);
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
        if (isPvC && gameState->currentTurn == PLAYER_2)
        {
            int col, row;
            char piece = gameState->player2.piece;
            do
            {
                col = rand() % COLS;
                row = moving(col, piece, gameState->board);
            } while (row == -1);

            int pts = calculateMoveScore(gameState->board, row, col, piece);
            gameState->player2.score += pts;
            recordMove(&h, row, col, piece, PLAYER_2, pts);
            gameState->moveCount++;
            gameState->currentTurn = PLAYER_1;
            continue;
        }
        if (message[0] != '\0')
        {
            printf(COLOR_RED "%s\n" COLOR_RESET, message);
            message[0] = '\0';
        }

        char input[10];
        printf(COLOR_YELLOW "Enter a move (1-7) or command (U/R/N/S/Q): " COLOR_RESET);
        int inputLen = read_line(input, 9);
        if (inputLen != 1)
        {
            strcpy(message, "Invalid input. Enter a single character.");
            continue;
        }

        char cmd = (char)toupper((unsigned char)input[0]);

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
            int pts = calculateMoveScore(gameState->board, row, col, piece);
            if (gameState->currentTurn == PLAYER_1)
            {
                gameState->player1.score += pts;
            }
            else
            {
                gameState->player2.score += pts;
            }
            recordMove(&h, row, col, piece, gameState->currentTurn, pts);
            gameState->moveCount++;
            gameState->currentTurn = (gameState->currentTurn == PLAYER_1) ? PLAYER_2 : PLAYER_1;
        }
        else if (cmd == 'U')
        {
            if (!undoMove(&h, gameState->board, &gameState->currentTurn, &gameState->moveCount, &gameState->player1.score, &gameState->player2.score, isPvC))
            {
                strcpy(message, "Nothing to undo!");
            }
        }
        else if (cmd == 'R')
        {
            if (!redoMove(&h, gameState->board, &gameState->currentTurn, &gameState->moveCount, &gameState->player1.score, &gameState->player2.score, isPvC))
            {
                strcpy(message, "Nothing to redo!");
            }
        }
        else if (cmd == 'N')
        {
            restartGame(gameState->board, &h, &gameState->player1.score, &gameState->player2.score, &gameState->currentTurn, &gameState->moveCount);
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
                get_timestamp(gameState->timestamp);
                if (storage_save_game(gameState) == 0)
                    strcpy(message, "The game has been saved successfully.");
                else
                    strcpy(message, "Error: Could not save the game.");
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
        system("cls");
        HUDprint(gameState);
        printf(COLOR_YELLOW "\nGame over! Maximum moves reached.\n" COLOR_RESET);
        int outcome = DRAW;
        if (gameState->player1.score > gameState->player2.score)
        {
            outcome = P1_WIN;
            printf(COLOR_GREEN "GAME OVER! Player 1 (%s) Wins!\n" COLOR_RESET, gameState->player1.fullName);
        }
        else if (gameState->player2.score > gameState->player1.score)
        {
            outcome = P2_WIN;
            printf(COLOR_GREEN "GAME OVER! Player 2 (%s) Wins!\n" COLOR_RESET, gameState->player2.fullName);
        }
        else
        {
            printf(COLOR_YELLOW "GAME OVER! It's a Draw!\n" COLOR_RESET);
        }
        printf(COLOR_BLUE "Final Scores -> %s: %d | %s: %d\n" COLOR_RESET,
               gameState->player1.fullName, gameState->player1.score,
               gameState->player2.fullName, gameState->player2.score);
        if (storage_record_finished_match(gameState, outcome) != 0)
        {
            printf(COLOR_RED "Warning: Could not record match statistics.\n" COLOR_RESET);
        }

        pause_screen();
    }
}