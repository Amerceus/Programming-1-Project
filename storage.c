#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "storage.h"
#include "types.h"

void storage_build_save_filename(int game_id, char *out, int out_size) { //
    int written;

    if (out == NULL || out_size <= 0) return;

    written = snprintf(out, (size_t)out_size, "%s%d%s",
                       SAVE_FILE_PREFIX, game_id, SAVE_FILE_EXT);

    if (written < 0 || written >= out_size) {
        out[out_size - 1] = '\0';
    }
}

int storage_game_id_exists(int game_id) { //
    char filename[MAX_FILENAME + 1];
    FILE *fp;

    if (game_id < MIN_GAME_ID || game_id > MAX_GAME_ID) {
        return 0;
    }

    /* 1. Active save check: game_<id>.txt */
    storage_build_save_filename(game_id, filename, (int)sizeof(filename));
    fp = fopen(filename, "r");
    if (fp != NULL) {
        fclose(fp);
        return 1;
    }

    /* 2. Finished match check: match_history.txt (starts with "<gameId>|") */
    fp = fopen(MATCH_HISTORY_FILE, "r");
    if (fp != NULL) {
        char line[MAX_LINE_LEN + 2];

        while (fgets(line, (int)sizeof(line), fp) != NULL) {
            int recorded_id = 0;
            char sep = '\0';

            if (strchr(line, '\n') == NULL && !feof(fp)) {
                int ch;
                while ((ch = fgetc(fp)) != EOF && ch != '\n') {
                }
            }

            if (sscanf(line, "%d%c", &recorded_id, &sep) == 2 &&
                sep == '|' &&
                recorded_id == game_id) {
                fclose(fp);
                return 1;
            }
        }

        fclose(fp);
    }

    return 0;
}

int storage_generate_unique_game_id(void) { //
    static int seeded = 0;
    const int range = MAX_GAME_ID - MIN_GAME_ID + 1;
    int attempts;

    if (range <= 0) return -1;
    
    if (!seeded) {
        srand((unsigned int)time(NULL));
        seeded = 1;
    }

    for (attempts = 0; attempts < range; attempts++) {
        int candidate = MIN_GAME_ID + (rand() % range);

        if (storage_game_id_exists(candidate) == 0) return candidate;
        
    }

    return -1;
}

int storage_has_saved_games(void) { //
    int game_id;
    char filename[MAX_FILENAME + 1];

    for (game_id = MIN_GAME_ID; game_id <= MAX_GAME_ID; game_id++) {
        FILE *fp;

        storage_build_save_filename(game_id, filename, (int)sizeof(filename));
        fp = fopen(filename, "r");
        if (fp != NULL) {
            fclose(fp);
            return 1;
        }
    }

    return 0;
}

int storage_save_game(const GameState *state) { //
    char filename[MAX_FILENAME + 1];
    FILE *fp;
    int r, c;

    if (state == NULL || state->moveCount <= 0) {
        return -1;
    }

    storage_build_save_filename(state->gameId, filename, (int)sizeof(filename));

    fp = fopen(filename, "w");
    if (fp == NULL) {
        return -1;
    }

    fprintf(fp, "game_id=%d\n", state->gameId);
    fprintf(fp, "mode=%d\n", state->mode);
    fprintf(fp, "turn=%d\n", state->currentTurn);
    fprintf(fp, "moves=%d\n", state->moveCount);
    fprintf(fp, "loaded=%d\n", state->isLoadedGame);
    fprintf(fp, "timestamp=%s\n", state->timestamp);

    fprintf(fp, "p1=%s|%d|%d|%c\n",
            state->player1.fullName,
            state->player1.age,
            state->player1.score,
            state->player1.piece);
    fprintf(fp, "p2=%s|%d|%d|%c\n",
            state->player2.fullName,
            state->player2.age,
            state->player2.score,
            state->player2.piece);

    fputs("board\n", fp);
    for (r = 0; r < ROWS; r++) {
        for (c = 0; c < COLS; c++) {
            char cell = state->board[r][c];
            if (cell == EMPTY_CELL || cell == '\0') {
                cell = FILE_EMPTY_CELL;
            }
            fputc(cell, fp);
        }
        fputc('\n', fp);
    }

    if (fclose(fp) != 0) {
        return -1;
    }

    return 0;
}

int storage_load_game(int game_id, GameState *out_state) { //
    char filename[MAX_FILENAME + 1];
    char line[MAX_LINE_LEN + 2];
    FILE *fp;
    int r = 0;
    int board_started = 0;
    int rows_read = 0;
    int parsed_players = 0;

    if (out_state == NULL || game_id < MIN_GAME_ID || game_id > MAX_GAME_ID) {
        return -1;
    }

    storage_build_save_filename(game_id, filename, (int)sizeof(filename));
    fp = fopen(filename, "r");
    if (fp == NULL) {
        return -1;
    }

    memset(out_state, 0, sizeof(*out_state));
    out_state->undoTop = -1;
    out_state->redoTop = -1;

    while (fgets(line, (int)sizeof(line), fp) != NULL) {
        if (strchr(line, '\n') == NULL && !feof(fp)) {
            int ch;
            while ((ch = fgetc(fp)) != EOF && ch != '\n') {
            }
        }
        line[strcspn(line, "\r\n")] = '\0';

        if (!board_started) {
            int tmp;
            if (strcmp(line, "board") == 0) {
                board_started = 1;
            } else if (sscanf(line, "game_id=%d", &tmp) == 1) {
                out_state->gameId = tmp;
            } else if (sscanf(line, "mode=%d", &tmp) == 1) {
                out_state->mode = tmp;
            } else if (sscanf(line, "turn=%d", &tmp) == 1) {
                out_state->currentTurn = tmp;
            } else if (sscanf(line, "moves=%d", &tmp) == 1) {
                out_state->moveCount = tmp;
            } else if (sscanf(line, "loaded=%d", &tmp) == 1) {
                out_state->isLoadedGame = tmp;
            } else if (strncmp(line, "timestamp=", 10) == 0) {
                snprintf(out_state->timestamp, sizeof(out_state->timestamp), "%s", line + 10);
            } else if (strncmp(line, "p1=", 3) == 0) {
                if (sscanf(line + 3, "%99[^|]|%d|%d|%c",
                           out_state->player1.fullName,
                           &out_state->player1.age,
                           &out_state->player1.score,
                           &out_state->player1.piece) == 4) {
                    parsed_players |= 1;
                }
            } else if (strncmp(line, "p2=", 3) == 0) {
                if (sscanf(line + 3, "%99[^|]|%d|%d|%c",
                           out_state->player2.fullName,
                           &out_state->player2.age,
                           &out_state->player2.score,
                           &out_state->player2.piece) == 4) {
                    parsed_players |= 2;
                }
            }
        } else if (rows_read < ROWS) {
            int c;
            if ((int)strlen(line) < COLS) {
                fclose(fp);
                return -1;
            }
            for (c = 0; c < COLS; c++) {
                char ch = line[c];
                out_state->board[r][c] = (ch == FILE_EMPTY_CELL) ? EMPTY_CELL : ch;
            }
            r++;
            rows_read++;
        }
    }

    fclose(fp);

    if (!board_started || rows_read != ROWS || parsed_players != 3 ||
        out_state->moveCount <= 0 || out_state->moveCount >= MAX_MOVES) {
        return -1;
    }

    out_state->gameId = game_id;
    out_state->isLoadedGame = 1;
    out_state->undoTop = -1;
    out_state->redoTop = -1;

    return 0;
}

int storage_delete_save(int game_id) { //100%
    char filename[MAX_FILENAME + 1];

    if (game_id < MIN_GAME_ID || game_id > MAX_GAME_ID) return -1;

    storage_build_save_filename(game_id, filename, (int)sizeof(filename));

    if (remove(filename) != 0) return -1;

    return 0;
}

int storage_load_profiles(PlayerProfile profiles[], int max_count, int *out_count) { //yet
    FILE *fp;
    char line[MAX_LINE_LEN + 2];
    int count = 0;

    if (out_count != NULL) {
        *out_count = 0;
    }

    if (profiles == NULL || max_count <= 0) {
        return -1;
    }

    fp = fopen(PLAYERS_FILE, "r");
    if (fp == NULL) {
        return 0; /* Missing file means 0 profiles yet, not a hard error */
    }

    while (count < max_count && fgets(line, (int)sizeof(line), fp) != NULL) {
        PlayerProfile temp;
        char *p1, *p2, *p3, *p4, *p5, *p6, *endptr;

        /* Drain leftover characters if a line exceeded the buffer */
        if (strchr(line, '\n') == NULL && !feof(fp)) {
            int ch;
            while ((ch = fgetc(fp)) != EOF && ch != '\n') {
            }
        }

        line[strcspn(line, "\r\n")] = '\0';
        if (line[0] == '\0') {
            continue;
        }

        /* Expected format: fullName|age|matchesPlayed|wins|losses|draws|highestScore */
        p1 = strchr(line, '|');
        if (p1 == NULL) continue;
        *p1++ = '\0';

        p2 = strchr(p1, '|');
        if (p2 == NULL) continue;
        *p2++ = '\0';

        p3 = strchr(p2, '|');
        if (p3 == NULL) continue;
        *p3++ = '\0';

        p4 = strchr(p3, '|');
        if (p4 == NULL) continue;
        *p4++ = '\0';

        p5 = strchr(p4, '|');
        if (p5 == NULL) continue;
        *p5++ = '\0';

        p6 = strchr(p5, '|');
        if (p6 == NULL) continue;
        *p6++ = '\0';

        memset(&temp, 0, sizeof(temp));
        snprintf(temp.fullName, sizeof(temp.fullName), "%s", line);

        temp.age = (int)strtol(p1, &endptr, 10);
        if (*p1 == '\0' || *endptr != '\0') continue;

        temp.matchesPlayed = (int)strtol(p2, &endptr, 10);
        if (*p2 == '\0' || *endptr != '\0') continue;

        temp.wins = (int)strtol(p3, &endptr, 10);
        if (*p3 == '\0' || *endptr != '\0') continue;

        temp.losses = (int)strtol(p4, &endptr, 10);
        if (*p4 == '\0' || *endptr != '\0') continue;

        temp.draws = (int)strtol(p5, &endptr, 10);
        if (*p5 == '\0' || *endptr != '\0') continue;

        temp.highestScore = (int)strtol(p6, &endptr, 10);
        if (*p6 == '\0' || *endptr != '\0') continue;

        if (temp.fullName[0] == '\0' ||
            temp.age < MIN_AGE || temp.age > MAX_AGE ||
            temp.matchesPlayed < 0 || temp.wins < 0 ||
            temp.losses < 0 || temp.draws < 0 ||
            temp.highestScore < 0) {
            continue;
        }

        profiles[count++] = temp;
    }

    fclose(fp);

    if (out_count != NULL) {
        *out_count = count;
    }

    return 0;
}

int storage_save_profiles(const PlayerProfile profiles[], int count) {//90%
    FILE *fp;
    int i;

    if (profiles == NULL || count < 0 || count > MAX_PLAYERS) {
        return -1;
    }

    fp = fopen(PLAYERS_FILE, "w");
    if (fp == NULL) {
        return -1;
    }

    for (i = 0; i < count; i++) {
        fprintf(fp, "%s|%d|%d|%d|%d|%d|%d\n",
                profiles[i].fullName,
                profiles[i].age,
                profiles[i].matchesPlayed,
                profiles[i].wins,
                profiles[i].losses,
                profiles[i].draws,
                profiles[i].highestScore);
    }

    if (fclose(fp) != 0) {
        return -1;
    }

    return 0;
}

int storage_update_profiles_after_match(const GameState *state, int outcome) {//yet
    PlayerProfile profiles[MAX_PLAYERS];
    int count = 0;
    int i;
    int p1_idx = -1;
    int p2_idx = -1;

    if (state == NULL) {
        return -1;
    }

    if (outcome != DRAW && outcome != P1_WIN && outcome != P2_WIN) {
        return -1;
    }

    if (storage_load_profiles(profiles, MAX_PLAYERS, &count) != 0) {
        return -1;
    }

    /* Locate existing profiles by fullName */
    for (i = 0; i < count; i++) {
        if (strcmp(profiles[i].fullName, state->player1.fullName) == 0) {
            p1_idx = i;
        }
        if (strcmp(profiles[i].fullName, state->player2.fullName) == 0) {
            p2_idx = i;
        }
    }

    /* Create Player 1 profile if not yet registered */
    if (p1_idx == -1) {
        if (count >= MAX_PLAYERS) {
            return -1;
        }
        memset(&profiles[count], 0, sizeof(profiles[count]));
        snprintf(profiles[count].fullName, sizeof(profiles[count].fullName),
                 "%s", state->player1.fullName);
        profiles[count].age = state->player1.age;
        p1_idx = count++;
    }

    /* Update Player 1 stats */
    profiles[p1_idx].matchesPlayed++;
    if (state->player1.age >= MIN_AGE && state->player1.age <= MAX_AGE) {
        profiles[p1_idx].age = state->player1.age;
    }
    if (state->player1.score > profiles[p1_idx].highestScore) {
        profiles[p1_idx].highestScore = state->player1.score;
    }
    if (outcome == P1_WIN) {
        profiles[p1_idx].wins++;
    } else if (outcome == P2_WIN) {
        profiles[p1_idx].losses++;
    } else {
        profiles[p1_idx].draws++;
    }

    /* In PvP mode, also create/update Player 2 profile (skip computer in PvC) */
    if (state->mode == MODE_PVP) {
        if (p2_idx == -1) {
            if (count >= MAX_PLAYERS) {
                return -1;
            }
            memset(&profiles[count], 0, sizeof(profiles[count]));
            snprintf(profiles[count].fullName, sizeof(profiles[count].fullName),
                     "%s", state->player2.fullName);
            profiles[count].age = state->player2.age;
            p2_idx = count++;
        }

        profiles[p2_idx].matchesPlayed++;
        if (state->player2.age >= MIN_AGE && state->player2.age <= MAX_AGE) {
            profiles[p2_idx].age = state->player2.age;
        }
        if (state->player2.score > profiles[p2_idx].highestScore) {
            profiles[p2_idx].highestScore = state->player2.score;
        }
        if (outcome == P2_WIN) {
            profiles[p2_idx].wins++;
        } else if (outcome == P1_WIN) {
            profiles[p2_idx].losses++;
        } else {
            profiles[p2_idx].draws++;
        }
    }

    return storage_save_profiles(profiles, count);
}

int storage_append_match_record(const MatchRecord *record) {//90%
    FILE *fp;

    if (record == NULL) {
        return -1;
    }

    if (record->outcome != DRAW &&
        record->outcome != P1_WIN &&
        record->outcome != P2_WIN) {
        return -1;
    }

    fp = fopen(MATCH_HISTORY_FILE, "a");
    if (fp == NULL) {
        return -1;
    }

    fprintf(fp, "%d|%s|%s|%d|%s|%d|%s|%d|%d\n",
            record->gameId,
            record->timestamp,
            record->date,
            record->mode,
            record->player1Name,
            record->player1Score,
            record->player2Name,
            record->player2Score,
            record->outcome);

    if (fclose(fp) != 0) {
        return -1;
    }

    return 0;
}

int storage_load_match_records(MatchRecord records[], int max_count, int *out_count) {
    /* TODO: parse MATCH_HISTORY_FILE defensively */
    (void)records;
    (void)max_count;
    if (out_count) {
        *out_count = 0;
    }
    return 0;
}

int storage_record_finished_match(const GameState *state, int outcome) {
    /* TODO: build MatchRecord, update profiles & history, delete save slot */
    (void)state;
    (void)outcome;
    return 0;
}