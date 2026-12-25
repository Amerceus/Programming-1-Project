#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "storage.h"
#include "types.h"

void storage_build_save_filename(int game_id, char *out, int out_size) {
    /* TODO: format SAVE_FILE_PREFIX + game_id + SAVE_FILE_EXT into out */
    (void)game_id;
    (void)out;
    (void)out_size;
}

int storage_game_id_exists(int game_id) {
    /* TODO: check existing game_<id>.txt and match_history.txt */
    (void)game_id;
    return 0;
}

int storage_generate_unique_game_id(void) {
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

int storage_has_saved_games(void) {
    /* TODO: return 1 if at least one active save file exists, else 0 */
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