#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "storage.h"
#include "definitions.h"
#include "input.h"

/* Finished match check: match_history.txt (starts with "<gameId>|") */
int storage_game_id_finished(int game_id) {
    FILE *fp = fopen(HISTORY_FILE, "r");
    char line[LINE_LEN + 1];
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

static int updateSingleProfile(Profile profiles[], int *count,
                               const Player *player, int playerResult) {
    int idx = -1;
    char targetLower[NAME_LEN + 1];
    char existingLower[NAME_LEN + 1];

    toLowerStr(player->name, targetLower);

    /* Locate existing profiles by name (case-insensitive) */
    for (int i = 0; i < *count; i++) {
        toLowerStr(profiles[i].name, existingLower);
        if (strcmp(existingLower, targetLower) == 0) {
            idx = i;
            break;
        }
    }

    /* Create profile if not yet registered */
    if (idx == -1) {
        if (*count >= MAX_PLAYERS)
            return -1;
        Profile fresh = {0};
        strcpy(fresh.name, player->name);
        fresh.age = player->age;
        idx = *count;
        profiles[(*count)++] = fresh;
    }

    /* Update player stats */
    profiles[idx].played++;
    if (player->age >= MIN_AGE && player->age <= MAX_AGE)
        profiles[idx].age = player->age;
    if (player->score > profiles[idx].highScore)
        profiles[idx].highScore = player->score;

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
    sprintf(out, "%s%d%s", SAVE_PREFIX, game_id, SAVE_EXT);
}

int storage_game_id_exists(int game_id) { //
    char filename[FILE_LEN + 1];
    FILE *fp;

    if (game_id < MIN_ID || game_id > MAX_ID)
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
    int range = MAX_ID - MIN_ID + 1;

    if (range <= 0)
        return -1;

    if (!seeded) {
        srand((unsigned int)time(NULL));
        seeded = 1;
    }

    for (int attempts = 0; attempts < range; attempts++) {
        int candidate = MIN_ID + (rand() % range);
        if (!storage_game_id_exists(candidate))
            return candidate;
    }

    return -1;
}

int storage_has_saved_games(void) { //
    char filename[FILE_LEN + 1];

    for (int id = MIN_ID; id <= MAX_ID; id++) {
        storage_build_save_filename(id, filename, sizeof(filename));
        FILE *fp = fopen(filename, "r");
        if (fp != NULL) {
            fclose(fp);
            return 1;
        }
    }

    return 0;
}

int storage_save_game(const Game *state) { //
    char filename[FILE_LEN + 1];
    char saveTime[TIME_LEN + 1];
    FILE *fp;

    if (state == NULL || state->moves <= 0)
        return -1;

    storage_build_save_filename(state->id, filename, sizeof(filename));
    fp = fopen(filename, "w");
    if (fp == NULL)
        return -1;

    get_timestamp(saveTime);

    fprintf(fp, "GAME_ID: %d\n", state->id);
    fprintf(fp, "TIMESTAMP: %s\n", saveTime);
    fprintf(fp, "MODE: %s\n", (state->mode == PVC) ? "PvC" : "PvP");
    fprintf(fp, "TURN: %d\n", state->turn);
    fprintf(fp, "PLAYER1_NAME: %s\n", state->p1.name);
    fprintf(fp, "PLAYER1_AGE: %d\n", state->p1.age);
    fprintf(fp, "PLAYER1_SCORE: %d\n", state->p1.score);
    fprintf(fp, "PLAYER2_NAME: %s\n", state->p2.name);
    fprintf(fp, "PLAYER2_AGE: %d\n", state->p2.age);
    fprintf(fp, "PLAYER2_SCORE: %d\n", state->p2.score);
    fprintf(fp, "BOARD:\n");

    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            char cell = state->board[r][c];
            if (cell == EMPTY || cell == '\0')
                cell = FILE_EMPTY;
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

int storage_load_game(int game_id, Game *out_state) { //
    char filename[FILE_LEN + 1];
    char line[LINE_LEN + 1];
    char modeStr[16];
    FILE *fp;
    int boardStarted = 0, rowsRead = 0, countedMoves = 0;
    int hasP1 = 0, hasP2 = 0, hasMode = 0, tmp;

    if (out_state == NULL || game_id < MIN_ID || game_id > MAX_ID)
        return -1;

    if (storage_game_id_finished(game_id))
        return -1;

    storage_build_save_filename(game_id, filename, sizeof(filename));
    fp = fopen(filename, "r");
    if (fp == NULL)
        return -1;

    Game empty = {0};
    *out_state = empty;
    out_state->p1.piece = P1_SYM;
    out_state->p2.piece = P2_SYM;
    out_state->undoTop = -1;
    out_state->redoTop = -1;

    while (fgets(line, sizeof(line), fp) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';

        if (!boardStarted) {
            if (strcmp(line, "BOARD:") == 0) {
                boardStarted = 1;
            } else if (sscanf(line, "GAME_ID: %d", &tmp) == 1) {
                out_state->id = tmp;
            } else if (sscanf(line, "TIMESTAMP: %31[^\r\n]", out_state->timestamp) == 1) {
                /* parsed timestamp */
            } else if (sscanf(line, "MODE: %15s", modeStr) == 1) {
                if (strcmp(modeStr, "PvC") == 0) {
                    out_state->mode = PVC;
                    hasMode = 1;
                } else if (strcmp(modeStr, "PvP") == 0) {
                    out_state->mode = PVP;
                    hasMode = 1;
                }
            } else if (sscanf(line, "TURN: %d", &tmp) == 1) {
                out_state->turn = tmp;
            } else if (sscanf(line, "PLAYER1_NAME: %99[^\r\n]", out_state->p1.name) == 1) {
                hasP1 = 1;
            } else if (sscanf(line, "PLAYER1_AGE: %d", &tmp) == 1) {
                out_state->p1.age = tmp;
            } else if (sscanf(line, "PLAYER1_SCORE: %d", &tmp) == 1) {
                out_state->p1.score = tmp;
            } else if (sscanf(line, "PLAYER2_NAME: %99[^\r\n]", out_state->p2.name) == 1) {
                hasP2 = 1;
            } else if (sscanf(line, "PLAYER2_AGE: %d", &tmp) == 1) {
                out_state->p2.age = tmp;
            } else if (sscanf(line, "PLAYER2_SCORE: %d", &tmp) == 1) {
                out_state->p2.score = tmp;
            }
        } else if (rowsRead < ROWS) {
            int c = 0;
            for (int k = 0; line[k] != '\0' && c < COLS; k++) {
                if (line[k] == ' ' || line[k] == '\t')
                    continue;

                if (line[k] == FILE_EMPTY) {
                    out_state->board[rowsRead][c] = EMPTY;
                } else if (line[k] == P1_SYM || line[k] == P2_SYM) {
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
        (out_state->turn != P1 && out_state->turn != P2) ||
        out_state->p1.score < 0 || out_state->p2.score < 0 ||
        out_state->p1.age < MIN_AGE || out_state->p1.age > MAX_AGE ||
        (out_state->mode == PVP && (out_state->p2.age < MIN_AGE || out_state->p2.age > MAX_AGE)) ||
        (out_state->mode == PVC && out_state->p2.age != 0) ||
        strchr(out_state->p1.name, '|') != NULL ||
        strchr(out_state->p2.name, '|') != NULL ||
        countedMoves <= 0 || countedMoves >= MAX_MOVES) {
        return -1;
    }

    out_state->id = game_id;
    out_state->moves = countedMoves;
    out_state->loaded = 1;
    out_state->undoTop = -1;
    out_state->redoTop = -1;

    return 0;
}

int storage_delete_save(int game_id) { //100%
    char filename[FILE_LEN + 1];

    if (game_id < MIN_ID || game_id > MAX_ID)
        return -1;

    storage_build_save_filename(game_id, filename, sizeof(filename));
    if (remove(filename) != 0)
        return -1;

    return 0;
}

void storage_load_profiles(Profile profiles[], int *out_count) { //yet
    if (profiles == NULL || out_count == NULL)
        return;

    FILE *fplayers = fopen(PLAYERS_FILE, "r");
    if (fplayers == NULL) {
        *out_count = 0;
        return; /* Missing file means 0 profiles yet, not a hard error */
    }

    char playerLine[LINE_LEN + 1];
    *out_count = 0;

    /* Expected format: name|age|played|wins|losses|draws|highScore */
    while (*out_count < MAX_PLAYERS && fgets(playerLine, sizeof(playerLine), fplayers) != NULL) {
        if (playerLine[0] == '\n' || playerLine[0] == '\r')
            continue;

        if (sscanf(playerLine, "%99[^|]|%d|%d|%d|%d|%d|%d",
                   profiles[*out_count].name, &profiles[*out_count].age,
                   &profiles[*out_count].played, &profiles[*out_count].wins,
                   &profiles[*out_count].losses, &profiles[*out_count].draws,
                   &profiles[*out_count].highScore) != 7) {
            continue;
        }
        (*out_count)++;
    }

    fclose(fplayers);
}

int storage_save_profiles(const Profile profiles[], int count) { //90%
    FILE *fp;

    if (profiles == NULL || count < 0 || count > MAX_PLAYERS)
        return -1;

    fp = fopen(PLAYERS_FILE, "w");
    if (fp == NULL)
        return -1;

    for (int i = 0; i < count; i++) {
        fprintf(fp, "%s|%d|%d|%d|%d|%d|%d\n",
                profiles[i].name, profiles[i].age, profiles[i].played,
                profiles[i].wins, profiles[i].losses, profiles[i].draws,
                profiles[i].highScore);
    }

    if (fclose(fp) != 0)
        return -1;

    return 0;
}

int storage_update_profiles_after_match(const Game *state, int outcome) { //yet
    Profile profiles[MAX_PLAYERS];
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

    if (updateSingleProfile(profiles, &count, &state->p1, p1Result) != 0)
        return -1;

    /* In PvP mode, also create/update Player 2 profile (skip computer in PvC) */
    if (state->mode == PVP) {
        if (updateSingleProfile(profiles, &count, &state->p2, p2Result) != 0)
            return -1;
    }

    return storage_save_profiles(profiles, count);
}

int storage_append_match_record(const Match *record) { //90%
    FILE *fp;

    if (record == NULL)
        return -1;
    if (record->outcome != DRAW && record->outcome != P1_WIN && record->outcome != P2_WIN)
        return -1;

    fp = fopen(HISTORY_FILE, "a");
    if (fp == NULL)
        return -1;

    fprintf(fp, "%d|%s|%s|%d|%s|%d|%s|%d|%d\n",
            record->id, record->timestamp, record->date, record->mode,
            record->p1Name, record->p1Score,
            record->p2Name, record->p2Score, record->outcome);

    if (fclose(fp) != 0)
        return -1;

    return 0;
}

void storage_load_match_records(Match records[], int *out_count) {
    if (records == NULL || out_count == NULL)
        return;

    FILE *fmatches = fopen(HISTORY_FILE, "r");
    if (fmatches == NULL) {
        *out_count = 0;
        return; /* Missing file means 0 match records yet */
    }

    char matchLine[LINE_LEN + 1];
    *out_count = 0;

    /* Expected format:
     * id|timestamp|date|mode|p1Name|p1Score|p2Name|p2Score|outcome
     */
    while (*out_count < MAX_MATCHES && fgets(matchLine, sizeof(matchLine), fmatches) != NULL) {
        if (matchLine[0] == '\n' || matchLine[0] == '\r')
            continue;

        if (sscanf(matchLine, "%d|%31[^|]|%15[^|]|%d|%99[^|]|%d|%99[^|]|%d|%d",
                   &records[*out_count].id, records[*out_count].timestamp,
                   records[*out_count].date, &records[*out_count].mode,
                   records[*out_count].p1Name, &records[*out_count].p1Score,
                   records[*out_count].p2Name, &records[*out_count].p2Score,
                   &records[*out_count].outcome) != 9) {
            continue;
        }
        (*out_count)++;
    }

    fclose(fmatches);
}

int storage_record_finished_match(const Game *state, int outcome) {
    Match record = {0};
    char filename[FILE_LEN + 1];
    FILE *fp;

    if (state == NULL)
        return -1;
    if (outcome != DRAW && outcome != P1_WIN && outcome != P2_WIN)
        return -1;

    record.id = state->id;
    get_timestamp(record.timestamp);
    get_date(record.date);
    record.mode = state->mode;
    strcpy(record.p1Name, state->p1.name);
    record.p1Score = state->p1.score;
    strcpy(record.p2Name, state->p2.name);
    record.p2Score = state->p2.score;
    record.outcome = outcome;

    if (storage_update_profiles_after_match(state, outcome) != 0)
        return -1;
    if (storage_append_match_record(&record) != 0)
        return -1;

    /* Delete the save slot if one exists; don't fail if the match was never saved */
    storage_build_save_filename(state->id, filename, sizeof(filename));
    fp = fopen(filename, "r");
    if (fp != NULL) {
        fclose(fp);
        storage_delete_save(state->id);
    }

    return 0;
}
