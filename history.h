
#ifndef HISTORY_H
#define HISTORY_H
#define max_history 100
#include "game.h"
#include "board.h"
typedef struct{
    char board[row][col];
    int currentPlayer;
    int player1Score;
    int player2Score;
    int moveCount;
    int gameOver;
    int winner;
} GameState;
void save_move_history(GameState *Game);
void save_mode_history(char board[row][col]);
void undo_move(GameState *Game);
void redo_move(GameState *Game);
void restart_game(GameState *Game);
void clear_redo_history(void);
int is_undo_available(void);
int is_redo_available(void);
#endif
