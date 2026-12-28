#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "storage.h"
#include "definitions.h"
#include "input.h"

/* Finished match check: match_history.txt (starts with "<gameId>|") */
int storage_game_id_finished(int game_id) {
    FILE *fp = fopen(MATCH_HISTORY_FILE, "r");
    char line[MAX_LINE_LEN + 1];
    int recorded_id;
    char sep;

    if (fp == NULL)
        return 0;

    while (fgets(line, sizeof(line), fp) != NULL) {
        if (sscanf(line, "%d%c", &recorded_id, &sep) == 2 &&
            sep == '|' && recorded_id == game_id) {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

static int updateSingleProfile(PlayerProfile profiles[], int *count,
                               const Player *player, int playerResult) {
    int idx = -1;
    char targetLower[MAX_NAME];
    char existingLower[MAX_NAME];

    toLowerStr(player->fullName, targetLower);

    /* Locate existing profiles by fullName (case-insensitive) */
    for (int i = 0; i < *count; i++) {
        toLowerStr(profiles[i].fullName, existingLower);
        if (strcmp(existingLower, targetLower) == 0) {
            idx = i;
            break;
        }
    }

    /* Create profile if not yet registered */
    if (idx == -1) {
        if (*count >= MAX_PLAYERS)
            return -1;
        PlayerProfile fresh = {0};
        strcpy(fresh.fullName, player->fullName);
        fresh.age = player->age;
        idx = *count;
        profiles[(*count)++] = fresh;
    }

    /* Update player stats */
    profiles[idx].matchesPlayed++;
    if (player->age >= MIN_AGE && player->age <= MAX_AGE)
        profiles[idx].age = player->age;
    if (player->score > profiles[idx].highestScore)
        profiles[idx].highestScore = player->score;

    if (playerResult == 1)
        profiles[idx].wins++;
    else if (playerResult == -1)
        profiles[idx].losses++;
    else
        profiles[idx].draws++;

    return 0;
}

void storage_build_save_filename(int game_id, char *out, int out_size) { //
    if (out == NULL || out_size < 16)
        return;
    sprintf(out, "%s%d%s", SAVE_FILE_PREFIX, game_id, SAVE_FILE_EXT);
}

int storage_game_id_exists(int game_id) { //
    char filename[MAX_FILENAME + 1];
    FILE *fp;

    if (game_id < MIN_GAME_ID || game_id > MAX_GAME_ID)
        return 0;

    /* 1. Active save check: game_<id>.txt */
    storage_build_save_filename(game_id, filename, sizeof(filename));
    fp = fopen(filename, "r");
    if (fp != NULL) {
        fclose(fp);
        return 1;
    }

    /* 2. Finished match check: match_history.txt (starts with "<gameId>|") */
    return storage_game_id_finished(game_id);
}

int storage_generate_unique_game_id(void) { //
    static int seeded = 0;
    int range = MAX_GAME_ID - MIN_GAME_ID + 1;

    if (range <= 0)
        return -1;

    if (!seeded) {
        srand((unsigned int)time(NULL));
        seeded = 1;
    }

    for (int attempts = 0; attempts < range; attempts++) {
        int candidate = MIN_GAME_ID + (rand() % range);
        if (!storage_game_id_exists(candidate))
            return candidate;
    }

    return -1;
}

int storage_has_saved_games(void) { //
    char filename[MAX_FILENAME + 1];

    for (int id = MIN_GAME_ID; id <= MAX_GAME_ID; id++) {
        storage_build_save_filename(id, filename, sizeof(filename));
        FILE *fp = fopen(filename, "r");
        if (fp != NULL) {
            fclose(fp);
            return 1;
        }
    }

    return 0;
}

int storage_save_game(const GameState *state) { //
    char filename[MAX_FILENAME + 1];
    char saveTime[MAX_TIMESTAMP + 1];
    FILE *fp;

    if (state == NULL || state->moveCount <= 0)
        return -1;

    storage_build_save_filename(state->gameId, filename, sizeof(filename));
    fp = fopen(filename, "w");
    if (fp == NULL)
        return -1;

    get_timestamp(saveTime);

    fprintf(fp, "GAME_ID: %d\n", state->gameId);
    fprintf(fp, "TIMESTAMP: %s\n", saveTime);
    fprintf(fp, "MODE: %s\n", (state->mode == MODE_PVC) ? "PvC" : "PvP");
    fprintf(fp, "TURN: %d\n", state->currentTurn);
    fprintf(fp, "PLAYER1_NAME: %s\n", state->player1.fullName);
    fprintf(fp, "PLAYER1_AGE: %d\n", state->player1.age);
    fprintf(fp, "PLAYER1_SCORE: %d\n", state->player1.score);
    fprintf(fp, "PLAYER2_NAME: %s\n", state->player2.fullName);
    fprintf(fp, "PLAYER2_AGE: %d\n", state->player2.age);
    fprintf(fp, "PLAYER2_SCORE: %d\n", state->player2.score);
    fprintf(fp, "BOARD:\n");

    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            char cell = state->board[r][c];
            if (cell == EMPTY_CELL || cell == '\0')
                cell = FILE_EMPTY_CELL;
            fputc(cell, fp);
            if (c < COLS - 1)
                fputc(' ', fp);
        }
        fputc('\n', fp);
    }

    if (fclose(fp) != 0)
        return -1;

    return 0;
}

int storage_load_game(int game_id, GameState *out_state) { //
    char filename[MAX_FILENAME + 1];
    char line[MAX_LINE_LEN + 1];
    char modeStr[16];
    FILE *fp;
    int boardStarted = 0, rowsRead = 0, countedMoves = 0;
    int hasP1 = 0, hasP2 = 0, hasMode = 0, tmp;

    if (out_state == NULL || game_id < MIN_GAME_ID || game_id > MAX_GAME_ID)
        return -1;

    if (storage_game_id_finished(game_id))
        return -1;

    storage_build_save_filename(game_id, filename, sizeof(filename));
    fp = fopen(filename, "r");
    if (fp == NULL)
        return -1;

    GameState empty = {0};
    *out_state = empty;
    out_state->player1.piece = P1_PIECE;
    out_state->player2.piece = P2_PIECE;
    out_state->undoTop = -1;
    out_state->redoTop = -1;

    while (fgets(line, sizeof(line), fp) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';

        if (!boardStarted) {
            if (strcmp(line, "BOARD:") == 0) {
                boardStarted = 1;
            } else if (sscanf(line, "GAME_ID: %d", &tmp) == 1) {
                out_state->gameId = tmp;
            } else if (sscanf(line, "TIMESTAMP: %31[^\r\n]", out_state->timestamp) == 1) {
                /* parsed timestamp */
            } else if (sscanf(line, "MODE: %15s", modeStr) == 1) {
                if (strcmp(modeStr, "PvC") == 0) {
                    out_state->mode = MODE_PVC;
                    hasMode = 1;
                } else if (strcmp(modeStr, "PvP") == 0) {
                    out_state->mode = MODE_PVP;
                    hasMode = 1;
                }
            } else if (sscanf(line, "TURN: %d", &tmp) == 1) {
                out_state->currentTurn = tmp;
            } else if (sscanf(line, "PLAYER1_NAME: %99[^\r\n]", out_state->player1.fullName) == 1) {
                hasP1 = 1;
            } else if (sscanf(line, "PLAYER1_AGE: %d", &tmp) == 1) {
                out_state->player1.age = tmp;
            } else if (sscanf(line, "PLAYER1_SCORE: %d", &tmp) == 1) {
                out_state->player1.score = tmp;
            } else if (sscanf(line, "PLAYER2_NAME: %99[^\r\n]", out_state->player2.fullName) == 1) {
                hasP2 = 1;
            } else if (sscanf(line, "PLAYER2_AGE: %d", &tmp) == 1) {
                out_state->player2.age = tmp;
            } else if (sscanf(line, "PLAYER2_SCORE: %d", &tmp) == 1) {
                out_state->player2.score = tmp;
            }
        } else if (rowsRead < ROWS) {
            int c = 0;
            for (int k = 0; line[k] != '\0' && c < COLS; k++) {
                if (line[k] == ' ' || line[k] == '\t')
                    continue;

                if (line[k] == FILE_EMPTY_CELL) {
                    out_state->board[rowsRead][c] = EMPTY_CELL;
                } else if (line[k] == P1_PIECE || line[k] == P2_PIECE) {
                    out_state->board[rowsRead][c] = line[k];
                    countedMoves++;
                } else {
                    fclose(fp);
                    return -1;
                }
                c++;
            }
            if (c != COLS) {
                fclose(fp);
                return -1;
            }
            rowsRead++;
        }
    }

    fclose(fp);

    if (!boardStarted || rowsRead != ROWS || !hasP1 || !hasP2 || !hasMode ||
        (out_state->currentTurn != PLAYER_1 && out_state->currentTurn != PLAYER_2) ||
        out_state->player1.score < 0 || out_state->player2.score < 0 ||
        out_state->player1.age < MIN_AGE || out_state->player1.age > MAX_AGE ||
        (out_state->mode == MODE_PVP && (out_state->player2.age < MIN_AGE || out_state->player2.age > MAX_AGE)) ||
        (out_state->mode == MODE_PVC && out_state->player2.age != 0) ||
        strchr(out_state->player1.fullName, '|') != NULL ||
        strchr(out_state->player2.fullName, '|') != NULL ||
        countedMoves <= 0 || countedMoves >= MAX_MOVES) {
        return -1;
    }

    out_state->gameId = game_id;
    out_state->moveCount = countedMoves;
    out_state->isLoadedGame = 1;
    out_state->undoTop = -1;
    out_state->redoTop = -1;

    return 0;
}

int storage_delete_save(int game_id) { //100%
    char filename[MAX_FILENAME + 1];

    if (game_id < MIN_GAME_ID || game_id > MAX_GAME_ID)
        return -1;

    storage_build_save_filename(game_id, filename, sizeof(filename));
    if (remove(filename) != 0)
        return -1;

    return 0;
}

void storage_load_profiles(PlayerProfile profiles[], int *out_count) { //yet
    if (profiles == NULL || out_count == NULL)
        return;

    FILE *fplayers = fopen(PLAYERS_FILE, "r");
    if (fplayers == NULL) {
        *out_count = 0;
        return; /* Missing file means 0 profiles yet, not a hard error */
    }

    char playerLine[MAX_LINE_LEN + 1];
    *out_count = 0;

    /* Expected format: fullName|age|matchesPlayed|wins|losses|draws|highestScore */
    while (*out_count < MAX_PLAYERS && fgets(playerLine, sizeof(playerLine), fplayers) != NULL) {
        if (playerLine[0] == '\n' || playerLine[0] == '\r')
            continue;

        if (sscanf(playerLine, "%99[^|]|%d|%d|%d|%d|%d|%d",
                   profiles[*out_count].fullName, &profiles[*out_count].age,
                   &profiles[*out_count].matchesPlayed, &profiles[*out_count].wins,
                   &profiles[*out_count].losses, &profiles[*out_count].draws,
                   &profiles[*out_count].highestScore) != 7) {
            continue;
        }
        (*out_count)++;
    }

    fclose(fplayers);
}

int storage_save_profiles(const PlayerProfile profiles[], int count) { //90%
    FILE *fp;

    if (profiles == NULL || count < 0 || count > MAX_PLAYERS)
        return -1;

    fp = fopen(PLAYERS_FILE, "w");
    if (fp == NULL)
        return -1;

    for (int i = 0; i < count; i++) {
        fprintf(fp, "%s|%d|%d|%d|%d|%d|%d\n",
                profiles[i].fullName, profiles[i].age, profiles[i].matchesPlayed,
                profiles[i].wins, profiles[i].losses, profiles[i].draws,
                profiles[i].highestScore);
    }

    if (fclose(fp) != 0)
        return -1;

    return 0;
}

int storage_update_profiles_after_match(const GameState *state, int outcome) { //yet
    PlayerProfile profiles[MAX_PLAYERS];
    int count = 0;
    int p1Result = 0, p2Result = 0;

    if (state == NULL)
        return -1;
    if (outcome != DRAW && outcome != P1_WIN && outcome != P2_WIN)
        return -1;
    storage_load_profiles(profiles, &count);

    if (outcome == P1_WIN) {
        p1Result = 1;
        p2Result = -1;
    } else if (outcome == P2_WIN) {
        p1Result = -1;
        p2Result = 1;
    }

    if (updateSingleProfile(profiles, &count, &state->player1, p1Result) != 0)
        return -1;

    /* In PvP mode, also create/update Player 2 profile (skip computer in PvC) */
    if (state->mode == MODE_PVP) {
        if (updateSingleProfile(profiles, &count, &state->player2, p2Result) != 0)
            return -1;
    }

    return storage_save_profiles(profiles, count);
}

int storage_append_match_record(const MatchRecord *record) { //90%
    FILE *fp;

    if (record == NULL)
        return -1;
    if (record->outcome != DRAW && record->outcome != P1_WIN && record->outcome != P2_WIN)
        return -1;

    fp = fopen(MATCH_HISTORY_FILE, "a");
    if (fp == NULL)
        return -1;

    fprintf(fp, "%d|%s|%s|%d|%s|%d|%s|%d|%d\n",
            record->gameId, record->timestamp, record->date, record->mode,
            record->player1Name, record->player1Score,
            record->player2Name, record->player2Score, record->outcome);

    if (fclose(fp) != 0)
        return -1;

    return 0;
}

void storage_load_match_records(MatchRecord records[], int *out_count) {
    if (records == NULL || out_count == NULL)
        return;

    FILE *fmatches = fopen(MATCH_HISTORY_FILE, "r");
    if (fmatches == NULL) {
        *out_count = 0;
        return; /* Missing file means 0 match records yet */
    }

    char matchLine[MAX_LINE_LEN + 1];
    *out_count = 0;

    /* Expected format:
     * gameId|timestamp|date|mode|player1Name|player1Score|player2Name|player2Score|outcome
     */
    while (*out_count < MAX_MATCHES && fgets(matchLine, sizeof(matchLine), fmatches) != NULL) {
        if (matchLine[0] == '\n' || matchLine[0] == '\r')
            continue;

        if (sscanf(matchLine, "%d|%31[^|]|%15[^|]|%d|%99[^|]|%d|%99[^|]|%d|%d",
                   &records[*out_count].gameId, records[*out_count].timestamp,
                   records[*out_count].date, &records[*out_count].mode,
                   records[*out_count].player1Name, &records[*out_count].player1Score,
                   records[*out_count].player2Name, &records[*out_count].player2Score,
                   &records[*out_count].outcome) != 9) {
            continue;
        }
        (*out_count)++;
    }

    fclose(fmatches);
}

int storage_record_finished_match(const GameState *state, int outcome) {
    MatchRecord record = {0};
    char filename[MAX_FILENAME + 1];
    FILE *fp;

    if (state == NULL)
        return -1;
    if (outcome != DRAW && outcome != P1_WIN && outcome != P2_WIN)
        return -1;

    record.gameId = state->gameId;
    get_timestamp(record.timestamp);
    get_date(record.date);
    record.mode = state->mode;
    strcpy(record.player1Name, state->player1.fullName);
    record.player1Score = state->player1.score;
    strcpy(record.player2Name, state->player2.fullName);
    record.player2Score = state->player2.score;
    record.outcome = outcome;

    if (storage_update_profiles_after_match(state, outcome) != 0)
        return -1;
    if (storage_append_match_record(&record) != 0)
        return -1;

    /* Delete the save slot if one exists; don't fail if the match was never saved */
    storage_build_save_filename(state->gameId, filename, sizeof(filename));
    fp = fopen(filename, "r");
    if (fp != NULL) {
        fclose(fp);
        storage_delete_save(state->gameId);
    }

    return 0;
}