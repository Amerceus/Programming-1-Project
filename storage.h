#ifndef STORAGE_H
#define STORAGE_H

#include "definitions.h"

void storage_build_save_filename(int game_id, char *out, int out_size);
int  storage_game_id_finished(int game_id);         // 1 if finished, 0 otherwise
int  storage_game_id_exists(int game_id);           // 1 if exists, 0 otherwise
int  storage_generate_unique_game_id(void);         // unique ID, or -1 on error
int  storage_has_saved_games(void);                 // 1 if >=1 save exists, 0 otherwise
int  storage_save_game(const GameState *state);
int  storage_load_game(int game_id, GameState *out_state);
int  storage_delete_save(int game_id);
void storage_load_profiles(PlayerProfile profiles[], int *out_count);
int  storage_save_profiles(const PlayerProfile profiles[], int count);
int  storage_update_profiles_after_match(const GameState *state, int outcome);
int  storage_append_match_record(const MatchRecord *record);
void storage_load_match_records(MatchRecord records[], int *out_count);
int  storage_record_finished_match(const GameState *state, int outcome);

#endif
