#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "storage.h"
#include "types.h"

void storage_build_save_filename(int game_id, char *out, int out_size) { //done 80%
    int written;

    /* 1. Guard against invalid output buffer */
    if (out == NULL || out_size <= 0) {
        return;
    }

    /* 2. Format "game_<id>.txt" safely into out */
    written = snprintf(out, (size_t)out_size, "%s%d%s",
                       SAVE_FILE_PREFIX, game_id, SAVE_FILE_EXT);

    /* 3. Guarantee NUL-termination if formatting failed or truncated */
    if (written < 0 || written >= out_size) {
        out[out_size - 1] = '\0';
    }
}

int storage_game_id_exists(int game_id) { // done 70%
    char filename[MAX_FILENAME + 1];
    FILE *fp;

    if (game_id < MIN_GAME_ID || game_id > MAX_GAME_ID) return 0;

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

            /* Drain leftover characters if a line is longer than the buffer */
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

int storage_generate_unique_game_id(void) { //done 90% 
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

        if (storage_game_id_exists(candidate)==0) 
            return candidate;
        
    }

    return -1;
}

int storage_has_saved_games(void) { //done 50%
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

int storage_save_game(const GameState *state) {
    /* TODO: write/overwrite game_<id>.txt (metadata, mode, turn, players,
     * scores, 6x7 board with FILE_EMPTY_CELL; exclude Undo/Redo) */
    (void)state;
    return 0;
}

int storage_load_game(int game_id, GameState *out_state) {
    /* TODO: validate save exists & isn't finished, restore GameState,
     * reset undoTop = -1 and redoTop = -1 */
    (void)game_id;
    (void)out_state;
    return 0;
}

int storage_delete_save(int game_id) {
    /* TODO: remove("game_<id>.txt") safely */
    (void)game_id;
    return 0;
}

int storage_load_profiles(PlayerProfile profiles[], int max_count, int *out_count) {
    /* TODO: parse PLAYERS_FILE defensively */
    (void)profiles;
    (void)max_count;
    if (out_count) {
        *out_count = 0;
    }
    return 0;
}

int storage_save_profiles(const PlayerProfile profiles[], int count) {
    /* TODO: write PLAYERS_FILE */
    (void)profiles;
    (void)count;
    return 0;
}

int storage_update_profiles_after_match(const GameState *state, int outcome) {
    /* TODO: update matchesPlayed, W/L/D, and highestScore in PLAYERS_FILE */
    (void)state;
    (void)outcome;
    return 0;
}

int storage_append_match_record(const MatchRecord *record) {
    /* TODO: append completed match to MATCH_HISTORY_FILE */
    (void)record;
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