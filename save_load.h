#ifndef SAVE_LOAD_H
#define SAVE_LOAD_H
#include "game.h"
#define ROWS 6
#define COLS 7

int generate_game_id();
int save_game(const GameState *game);
int save_game_silently(const GameState *game);
int load_game(int game_id, GameState *game);
int list_saved_games(void);
int find_saved_game(int game_id);
int validate_saved_game(int game_id);
int delete_saved_game(int game_id);
int is_game_finished(const GameState *game);
int preview_finished_saved_game(int game_id);
#endif