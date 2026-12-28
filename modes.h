#ifndef MODES_H
#define MODES_H

#include "game.h"
void start_pvp(Player *player1, Player *player2);
void start_pvc(Player *player1, Player *player2);
void switch_player(int *current_player);
int get_current_player(const int *current_player);
int computer_move(char board[row][col]);
int get_random_move(char board[row][col]);
void display_game_screen(const char *mode, int game_id,
                         const char *name1, const char *name2,
                         int score1, int score2, int turn,
                         char board[row][col]);
void display_finished_game_screen(const char *mode, int game_id,
                                   const char *name1, const char *name2,
                                   int score1, int score2,
                                   char board[row][col]);

#endif