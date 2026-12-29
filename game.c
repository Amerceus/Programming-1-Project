#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "input.h"
#include "definitions.h"
#include "history.h"
#include "scoring.h"
#include "game.h"
#include "storage.h"

int putoplace(int row, int col, char piece, char board[ROWS][COLS])
{
    if (row < 0 || row >= ROWS || col < 0 || col >= COLS)
    {
        return 0;
    }
    if (board[row][col] != EMPTY)
    {
        return 0;
    }
    board[row][col] = piece;
    return 1;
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

void boardbeginning(char board[ROWS][COLS])
{
    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            board[i][j] = EMPTY;
        }
    }
}

void HUDprint(Game *gameState)
{
    printf(WHITE "CONNECT 4  |  GAME ID: %d  |  MODE: %s\n", gameState->id, (gameState->mode == PVP) ? "PvP" : "PvC");
    printf(BLUE " player 1 (%c):%s (age: %d)          score: %d\n", gameState->p1.piece, gameState->p1.name, gameState->p1.age, gameState->p1.score);
    printf(BLUE " player 2 (%c):%s (age: %d)          score: %d\n", gameState->p2.piece, gameState->p2.name, gameState->p2.age, gameState->p2.score);
    printf(YELLOW "current turn:%s [%c]\n", (gameState->turn == P1) ? gameState->p1.name : gameState->p2.name, (gameState->turn == P1) ? gameState->p1.piece : gameState->p2.piece);
    printf(YELLOW "     === Game  Board ===" RESET "\n");
    printf(WHITE "  1   2   3   4   5   6   7\n" RESET);
    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            if (j == 6)
            {
                printf(RED "+---+" RESET);
                printf("\n");
                break;
            }
            printf(RED "+---" RESET);
        }
        printf(RED "|" RESET);
        for (int j = 0; j < COLS; j++)
        {
            printf(WHITE " %c " RED "|" RESET, gameState->board[i][j]);
        }
        printf("\n");
    }
    printf(RED "+---+---+---+---+---+---+---+\n" RESET);
    printf(GREEN "[1-7] drop | [U] undo | [R] redo | [N] new game | [S] save | [Q] quit" RESET "\n");
}

static void addoneplayer(Player *p, int playerNum)
{
    char first[PART_LEN + 1];
    char middle[PART_LEN + 1];
    char last[PART_LEN + 1];

    printf(BLUE "\n--- Player %d Registration ---\n" RESET, playerNum);
    read_name(YELLOW "Enter First Name: " RESET, first);
    read_middle_name(YELLOW "Enter Middle Name (or initial e.g. M.): " RESET, middle);
    read_name(YELLOW "Enter Last Name: " RESET, last);

    strcpy(p->name, first);
    strcat(p->name, " ");
    strcat(p->name, middle);
    strcat(p->name, " ");
    strcat(p->name, last);
    p->age = read_int(YELLOW "Enter Age (5-120): " RESET, MIN_AGE, MAX_AGE);
    p->score = 0;
}

void newgame(Game *gameState, int mode)
{
    gameState->mode = mode;
    gameState->loaded = 0;

    addoneplayer(&gameState->p1, 1);
    gameState->p1.piece = P1_SYM;

    if (gameState->mode == PVP)
    {
        do
        {
            clear_screen();
            addoneplayer(&gameState->p2, 2);
            if (strcmp(gameState->p1.name, gameState->p2.name) == 0)
            {
                printf(RED "Player 2 must have a different name from Player 1.\n" RESET);
                pause_screen();
            }
        } while (strcmp(gameState->p1.name, gameState->p2.name) == 0);
    }
    else
    {
        strcpy(gameState->p2.name, "Computer");
        gameState->p2.age = 0;
        gameState->p2.score = 0;
    }
    gameState->p2.piece = P2_SYM;
}

void playing(Game *gameState)
{
    initHistory(gameState);

    gameState->p1.piece = P1_SYM;
    gameState->p2.piece = P2_SYM;
    if (!gameState->loaded)
    {
        boardbeginning(gameState->board);
        gameState->id = storage_generate_unique_game_id();
        if (gameState->id == -1)
        {
            printf(RED "Error: Could not generate a unique Game ID.\n" RESET);
            pause_screen();
            return;
        }
        get_timestamp(gameState->timestamp);
        gameState->turn = P1;
        gameState->moves = 0;
        gameState->p1.score = 0;
        gameState->p2.score = 0;
    }

    int isPvC = (gameState->mode == PVC);
    char message[100] = "";

    while (gameState->moves < MAX_MOVES)
    {
        clear_screen();
        HUDprint(gameState);
        if (isPvC && gameState->turn == P2)
        {
            int col, row;
            char piece = gameState->p2.piece;
            do
            {
                col = rand() % COLS;
                row = moving(col, piece, gameState->board);
            } while (row == -1);

            int pts = calculatecurrentscore(gameState->board, row, col, piece);
            gameState->p2.score += pts;
            addmove(gameState, row, col, piece, P2, pts);
            gameState->moves++;
            gameState->turn = P1;
            continue;
        }
        if (message[0] != '\0')
        {
            printf(RED "%s\n" RESET, message);
            message[0] = '\0';
        }

        char input[10];
        printf(YELLOW "Enter a move (1-7) or command (U/R/N/S/Q): " RESET);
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
            char piece = (gameState->turn == P1) ? gameState->p1.piece : gameState->p2.piece;
            int row = moving(col, piece, gameState->board);
            if (row == -1)
            {
                strcpy(message, "Column is full! Try another column.");
                continue;
            }
            int pts = calculatecurrentscore(gameState->board, row, col, piece);
            if (gameState->turn == P1)
            {
                gameState->p1.score += pts;
            }
            else
            {
                gameState->p2.score += pts;
            }
            addmove(gameState, row, col, piece, gameState->turn, pts);
            gameState->moves++;
            gameState->turn = (gameState->turn == P1) ? P2 : P1;
        }
        else if (cmd == 'U')
        {
            if (!undoMove(gameState))
            {
                strcpy(message, "Nothing to undo!");
            }
        }
        else if (cmd == 'R')
        {
            if (!redoMove(gameState))
            {
                strcpy(message, "Nothing to redo!");
            }
        }
        else if (cmd == 'N')
        {
            restartGame(gameState);
            strcpy(message, "Game restarted!");
        }
        else if (cmd == 'S')
        {
            if (gameState->moves == 0)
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
            printf(YELLOW "Quitting the game...\n" RESET);
            break;
        }
        else
        {
            strcpy(message, "Invalid input. Please try again.");
        }
    }
    if (gameState->moves >= MAX_MOVES)
    {
        clear_screen();
        HUDprint(gameState);
        printf(YELLOW "\nGame over! Maximum moves reached.\n" RESET);
        int outcome = DRAW;
        if (gameState->p1.score > gameState->p2.score)
        {
            outcome = P1_WIN;
            printf(GREEN "GAME OVER! Player 1 (%s) Wins!\n" RESET, gameState->p1.name);
        }
        else if (gameState->p2.score > gameState->p1.score)
        {
            outcome = P2_WIN;
            printf(GREEN "GAME OVER! Player 2 (%s) Wins!\n" RESET, gameState->p2.name);
        }
        else
        {
            printf(YELLOW "GAME OVER! It's a Draw!\n" RESET);
        }
        printf(BLUE "Final Scores -> %s: %d | %s: %d\n" RESET,
               gameState->p1.name, gameState->p1.score,
               gameState->p2.name, gameState->p2.score);
        if (storage_record_finished_match(gameState, outcome) != 0)
        {
            printf(RED "Warning: Could not record match statistics.\n" RESET);
        }

        pause_screen();
    }
}
