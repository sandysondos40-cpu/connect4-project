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
#endif