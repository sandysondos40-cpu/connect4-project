#ifndef Board
#define Board
#include "game.h"
void initialize_board(char board[][col]);
void display_board(const char board[][col]);
void reset_board(char board[][col]);
int is_column_full(char board[][col], int column);
int get_available_row(char board[][col], int column);
int drop_piece(char board[][col], int column, char piece);
int is_board_full(char board[][col]);
int check_horizontal(char board[][col], int target_row, char piece);
int check_vertical(char board[][col], int target_col, char piece);
int check_diagonal_right(char board[][col], char piece);
int check_diagonal_left(char board[][col], char piece);
int check_diagonal(char board[][col], char piece);
int check_winner(char board[][col], char piece);
int check_draw(char board[][col]);
void display_game_over(const char *player1_name, const char *player2_name,
                       int score1, int score2, int winner);
#endif