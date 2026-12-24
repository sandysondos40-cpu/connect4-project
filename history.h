#ifndef HISTORY.H
#define HISTORY.H
#define max_history 100
#include <game.h>
#include <board.h>
typedef struct {
    char board[row][col];
    int currentPlayer;
    int player1Score;
    int player2Score;
} GameState;
void save_move_history(GameState *game);
void undo_move(GameState *game);
void redo_move(GameState *game);
void restart_game(GameState *game);
void clear_redo_history(void);
int is_undo_available(void);
int is_redo_available(void);

#endif

