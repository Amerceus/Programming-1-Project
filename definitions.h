#ifndef DEFINITIONS_H
#define DEFINITIONS_H

#define ROWS       6
#define COLS       7
#define MAX_MOVES  (ROWS * COLS) /* 42 playable cells */
#define MAX_NAME   100

#define EMPTY_CELL       ' '
#define FILE_EMPTY_CELL  '.'
#define P1_PIECE         'X'
#define P2_PIECE         'O'

#define SCORE_CHAIN_4    100
#define SCORE_CHAIN_5    150
#define SCORE_CHAIN_6    200
#define SCORE_CHAIN_7    250

#define MODE_PVP         1
#define MODE_PVC         2

#define PLAYER_1         1
#define PLAYER_2         2

#define DRAW     0
#define P1_WIN   1
#define P2_WIN   2

#define PLAYERS_FILE       "players.txt"
#define MATCH_HISTORY_FILE "match_history.txt"
#define SAVE_FILE_PREFIX   "game_"
#define SAVE_FILE_EXT      ".txt"

#define MAX_NAME_PART    31
#define MAX_FULL_NAME    99
#define MAX_COL_NAME     30
#define MAX_TIMESTAMP    31  /* "YYYY-MM-DD HH:MM:SS" */
#define MAX_DATE         15  /* "DD/MM/YYYY" */
#define MAX_FILENAME     63  /* "game_1001.txt" */
#define MAX_LINE_LEN     255

#define MAX_PLAYERS      200
#define MAX_MATCHES      500

#define MIN_GAME_ID      1000
#define MAX_GAME_ID      9999

#define MIN_AGE          5
#define MAX_AGE          120

#define COLOR_RESET      "\x1b[0m"
#define COLOR_BLUE       "\x1b[1;34m"
#define COLOR_RED        "\x1b[1;31m"
#define COLOR_WHITE      "\x1b[1;37m"
#define COLOR_YELLOW     "\x1b[1;33m"
#define COLOR_GREEN      "\x1b[1;32m"
#define COLOR_CYAN       "\x1b[1;36m"

typedef struct {
    char fullName[MAX_NAME];
    int age;
    int score;
    char piece;           // 'X' or 'O'
} Player;

typedef struct {
    int row;
    int col;
    char piece;           // 'X' or 'O'
    int player;           // 1 or 2
    int pointsEarned;     // points scored by this move
} Move;

typedef struct {
    int gameId;
    int mode;             // 1 = PvP, 2 = PvC
    int currentTurn;      // 1 or 2
    int moveCount;        // 0 to 42
    int isLoadedGame;     // 0 = new, 1 = loaded
    char timestamp[32];   // "YYYY-MM-DD HH:MM:SS"
    char board[ROWS][COLS];
    Player player1;
    Player player2;

    Move undoStack[MAX_MOVES];
    int undoTop;          // -1 when empty
    Move redoStack[MAX_MOVES];
    int redoTop;          // -1 when empty
} GameState;

typedef struct {
    char fullName[MAX_NAME];
    int age;
    int matchesPlayed;
    int wins;
    int losses;
    int draws;
    int highestScore;
} PlayerProfile;

typedef struct {
    int gameId;
    char timestamp[32];   // "YYYY-MM-DD HH:MM:SS"
    char date[16];        // "DD/MM/YYYY"
    int mode;             // 1 = PvP, 2 = PvC
    char player1Name[MAX_NAME];
    int player1Score;
    char player2Name[MAX_NAME];
    int player2Score;
    int outcome;          // 0 = Draw, 1 = P1 Win, 2 = P2 Win
} MatchRecord;

#endif