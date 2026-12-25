#ifndef STORAGE_H
#define STORAGE_H

#include "types.h"

/* Game ID & save-file helpers */
void storage_build_save_filename(int game_id, char *out, int out_size);
int  storage_game_id_exists(int game_id);
int  storage_generate_unique_game_id(void);
int  storage_has_saved_games(void);

/* Save / Load / Overwrite / Cleanup */
int  storage_save_game(const GameState *state);
int  storage_load_game(int game_id, GameState *out_state);
int  storage_delete_save(int game_id);

/* Profiles & match history persistence */
int  storage_load_profiles(PlayerProfile profiles[], int max_count, int *out_count);
int  storage_save_profiles(const PlayerProfile profiles[], int count);
int  storage_update_profiles_after_match(const GameState *state, int outcome);

int  storage_append_match_record(const MatchRecord *record);
int  storage_load_match_records(MatchRecord records[], int max_count, int *out_count);
int  storage_record_finished_match(const GameState *state, int outcome);

#endif /* STORAGE_H */