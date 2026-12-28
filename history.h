
#ifndef HISTORY_H
#define HISTORY_H
#define max_history 100
#include "game.h"
#include "board.h"
void save_move_history(GameState *Game);
void undo_move(GameState *Game);
void redo_move(GameState *Game);
void restart_game(GameState *Game);
void clear_redo_history(void);
int is_undo_available(void);
int is_redo_available(void);
int is_redo_available_for_player(int player);
int get_last_undo_player(void);
int get_last_redo_player(void);
#endif
