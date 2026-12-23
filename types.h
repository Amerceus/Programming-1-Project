#ifndef TYPES_H
#define TYPES_H

#define BOARD_ROWS       6
#define BOARD_COLS       7
#define MAX_MOVES        (BOARD_ROWS * BOARD_COLS) /* 42 playable cells */

#define EMPTY_CELL       ' '
#define FILE_EMPTY_CELL  '.'
#define P1_PIECE         'X'
#define P2_PIECE         'O'

#define SCORE_CHAIN_4    100
#define SCORE_CHAIN_5    150
#define SCORE_CHAIN_6    200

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

/* 
  Color Codes
    BLUE  : Player names, ages, and player headers
    RED   : Board grid lines, borders, and dividers
    WHITE : Game pieces ('X' and 'O') inside the board cells */
#define COLOR_RESET      "\x1b[0m"
#define COLOR_BLUE       "\x1b[1;34m"
#define COLOR_RED        "\x1b[1;31m"
#define COLOR_WHITE      "\x1b[1;37m"
#define COLOR_YELLOW     "\x1b[1;33m"
#define COLOR_GREEN      "\x1b[1;32m"

/* Active player inside a match (PvP or PvC) */
typedef struct {
    char firstName[MAX_NAME_PART + 1];
    char middleName[MAX_NAME_PART + 1];
    char lastName[MAX_NAME_PART + 1];
    char fullName[MAX_FULL_NAME + 1];
    int  age;
    int  score;
    char piece;
} Player;

/* Single placed move recorded for Undo/Redo history */
typedef struct {
    int  row;
    int  col;
    int  player; /* PLAYER_1 or PLAYER_2 */
    char piece;  /* P1_PIECE or P2_PIECE */
} Move;

/*Stacks for Undo and Redo (We initialize UndoTop and RedoTop == -1 which means empty) */
typedef struct {
    Move undoStack[MAX_MOVES];
    int  undoTop;
    Move redoStack[MAX_MOVES];
    int  redoTop;
} MoveHistory;

/*State of a match */
typedef struct {
    int         gameId;
    int         mode;                         /* MODE_PVP or MODE_PVC */
    int         currentTurn;                  /* PLAYER_1 or PLAYER_2 */
    int         moveCount;                    /* 0..42 */
    int         isLoadedGame;                 /* 1 if resumed from file, 0 if new */
    char        timestamp[MAX_TIMESTAMP + 1]; /* Start or latest save time */
    char        board[BOARD_ROWS][BOARD_COLS];
    Player      player1;
    Player      player2;
    MoveHistory history;
} GameState;

/*Player statistics stored in players.txt */
typedef struct {
    char fullName[MAX_FULL_NAME + 1];
    int  age;
    int  matchesPlayed;
    int  wins;
    int  losses;
    int  draws;
    int  highestScore;
} PlayerProfile;

/*Completed match record stored in match_history.txt */
typedef struct {
    int  gameId;
    char timestamp[MAX_TIMESTAMP + 1]; /* "YYYY-MM-DD HH:MM:SS" */
    char date[MAX_DATE + 1];           /* "DD/MM/YYYY" for date filtering */
    int  mode;                         /* MODE_PVP or MODE_PVC */
    char player1Name[MAX_FULL_NAME + 1];
    int  player1Score;
    char player2Name[MAX_FULL_NAME + 1];
    int  player2Score;
    int  outcome;                      /* OUTCOME_DRAW, OUTCOME_P1_WIN, OUTCOME_P2_WIN */
} MatchRecord;

#endif /* TYPES_H */
