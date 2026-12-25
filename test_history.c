//Omar is testing history.c 


#include <stdio.h>
#include "history.h"
#include "board.h"

int main()
{
    GameState Game;

    // Initialize the first state
    initialize_board(Game.board);

    Game.currentPlayer = 1;
    Game.player1Score = 0;
    Game.player2Score = 0;
    Game.moveCount = 0;
    Game.gameOver = 0;
    Game.winner = 0;

    save_move_history(&Game);

    // Simulate first move
    Game.board[5][0] = 'X';
    Game.currentPlayer = 2;
    Game.moveCount++;

    save_move_history(&Game);

    // Simulate second move
    Game.board[5][1] = 'O';
    Game.currentPlayer = 1;
    Game.moveCount++;

    save_move_history(&Game);

    printf("Before Undo:\n");
    display_board(Game.board);

    // Test Undo
    undo_move(&Game);

    printf("\nAfter Undo:\n");
    display_board(Game.board);

    // Test Redo
    redo_move(&Game);

    printf("\nAfter Redo:\n");
    display_board(Game.board);

    // Test Restart
    restart_game(&Game);

    printf("\nAfter Restart:\n");
    display_board(Game.board);

    return 0;
}
