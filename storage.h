#ifndef STORAGE_H
#define STORAGE_H

#include "types.h"

// Game ID & save-file helpers 
void storage_build_save_filename(int game_id, char *out, int out_size);
int  storage_game_id_exists(int game_id);           // 1 if exists, 0 otherwise 
int  storage_generate_unique_game_id(void);         // unique ID, or -1 on error 
int  storage_has_saved_games(void);                 // 1 if >=1 save exists, 0 otherwise 

// Save, Load, Overwrite, Cleanup (0 = ok, non-zero = error) 
int  storage_save_game(const GameState *state);
int  storage_load_game(int game_id, GameState *out_state);
int  storage_delete_save(int game_id);

// Profiles & match history persistence (0 = ok, non-zero = error) 
int  storage_load_profiles(PlayerProfile profiles[], int max_count, int *out_count);
int  storage_save_profiles(const PlayerProfile profiles[], int count);
int  storage_update_profiles_after_match(const GameState *state, int outcome);

int  storage_append_match_record(const MatchRecord *record);
int  storage_load_match_records(MatchRecord records[], int max_count, int *out_count);
int  storage_record_finished_match(const GameState *state, int outcome);

#endif // STORAGE_H 