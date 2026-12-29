#ifndef DEFINITIONS_H
#define DEFINITIONS_H

#define ROWS 6
#define COLS 7
#define MAX_MOVES (ROWS * COLS)

#define EMPTY ' '
#define FILE_EMPTY '.'
#define P1_SYM 'X'
#define P2_SYM 'O'

#define PTS_4 100
#define PTS_5 150
#define PTS_6 200
#define PTS_7 250

#define PVP 1
#define PVC 2

#define P1 1
#define P2 2

#define DRAW 0
#define P1_WIN 1
#define P2_WIN 2

#define PLAYERS_FILE "players.txt"
#define HISTORY_FILE "match_history.txt"
#define SAVE_PREFIX "game_"
#define SAVE_EXT ".txt"

#define PART_LEN 31
#define NAME_LEN 99
#define COL_WIDTH 30
#define TIME_LEN 31
#define DATE_LEN 15
#define FILE_LEN 63
#define LINE_LEN 255

#define MAX_PLAYERS 200
#define MAX_MATCHES 500

#define MIN_ID 1000
#define MAX_ID 9999

#define MIN_AGE 5
#define MAX_AGE 120

#define RESET "\x1b[0m"
#define BLUE "\x1b[1;34m"
#define RED "\x1b[1;31m"
#define WHITE "\x1b[1;37m"
#define YELLOW "\x1b[1;33m"
#define GREEN "\x1b[1;32m"
#define CYAN "\x1b[1;36m"

typedef struct {
    char name[NAME_LEN + 1];
    int age;
    int score;
    char piece;
} Player;

typedef struct {
    int row;
    int col;
    char piece;
    int player;
    int points;
} Move;

typedef struct {
    int id;
    int mode;
    int turn;
    int moves;
    int loaded;
    char timestamp[TIME_LEN + 1];
    char board[ROWS][COLS];
    Player p1;
    Player p2;
    Move undoStack[MAX_MOVES];
    int undoTop;
    Move redoStack[MAX_MOVES];
    int redoTop;
} Game;

typedef struct {
    char name[NAME_LEN + 1];
    int age;
    int played;
    int wins;
    int losses;
    int draws;
    int highScore;
} Profile;

typedef struct {
    int id;
    char timestamp[TIME_LEN + 1];
    char date[DATE_LEN + 1];
    int mode;
    char p1Name[NAME_LEN + 1];
    int p1Score;
    char p2Name[NAME_LEN + 1];
    int p2Score;
    int outcome;
} Match;

#endif
