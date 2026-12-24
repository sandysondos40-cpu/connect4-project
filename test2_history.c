
#include <stdio.h>
#include <stdlib.h>
#include "history.h"
#include "board.h"

int check(int condition, const char *message)
{
    if (condition)
    {
        printf("[PASS] %s\n", message);
        return 1;
    }

    printf("[FAIL] %s\n", message);
    return 0;
}

int board_is_empty(char board[row][col])
{
    for (int i = 0; i < row; i++)
    {
        for (int j = 0; j < col; j++)
        {
            if (board[i][j] != ' ')
                return 0;
        }
    }

    return 1;
}

int main()
{
    int passed = 0;
    int total = 0;

    GameState Game;

    // Initialize game
    initialize_board(Game.board);

    Game.currentPlayer = 1;
    Game.player1Score = 0;
    Game.player2Score = 0;
    Game.moveCount = 0;
    Game.gameOver = 0;
    Game.winner = 0;

    printf("\n========== HISTORY TESTING ==========\n\n");

    // TEST 1: Initial state
    save_move_history(&Game);

    total++;
    passed += check(!is_undo_available(),
                    "No Undo available at initial state");

    total++;
    passed += check(!is_redo_available(),
                    "No Redo available at initial state");


    // TEST 2: Save two moves
    Game.board[5][0] = 'X';
    Game.currentPlayer = 2;
    Game.moveCount++;
    save_move_history(&Game);

    Game.board[5][1] = 'O';
    Game.currentPlayer = 1;
    Game.moveCount++;
    save_move_history(&Game);

    total++;
    passed += check(is_undo_available(),
                    "Undo available after saving moves");


    // TEST 3: First Undo
    undo_move(&Game);

    total++;
    passed += check(Game.board[5][0] == 'X' &&
                    Game.board[5][1] == ' ' &&
                    Game.moveCount == 1 &&
                    Game.currentPlayer == 2,
                    "First Undo restores previous state");

    total++;
    passed += check(is_redo_available(),
                    "Redo available after Undo");


    // TEST 4: Second Undo
    undo_move(&Game);

    total++;
    passed += check(board_is_empty(Game.board) &&
                    Game.moveCount == 0 &&
                    Game.currentPlayer == 1,
                    "Second Undo restores initial state");

    total++;
    passed += check(!is_undo_available(),
                    "Undo unavailable at oldest state");


    // TEST 5: First Redo
    redo_move(&Game);

    total++;
    passed += check(Game.board[5][0] == 'X' &&
                    Game.board[5][1] == ' ' &&
                    Game.moveCount == 1,
                    "First Redo restores first move");


    // TEST 6: Second Redo
    redo_move(&Game);

    total++;
    passed += check(Game.board[5][0] == 'X' &&
                    Game.board[5][1] == 'O' &&
                    Game.moveCount == 2,
                    "Second Redo restores second move");

    total++;
    passed += check(!is_redo_available(),
                    "Redo unavailable after restoring all moves");


    // TEST 7: Undo then make a new move
    undo_move(&Game);

    Game.board[5][2] = 'O';
    Game.currentPlayer = 1;
    Game.moveCount++;

    save_move_history(&Game);

    total++;
    passed += check(!is_redo_available(),
                    "New move clears Redo history");

    total++;
    passed += check(Game.board[5][0] == 'X' &&
                    Game.board[5][1] == ' ' &&
                    Game.board[5][2] == 'O',
                    "New move is saved correctly");


    // TEST 8: Restart
    Game.player1Score = 3;
    Game.player2Score = 1;
    Game.gameOver = 1;
    Game.winner = 1;

    restart_game(&Game);

    total++;
    passed += check(board_is_empty(Game.board),
                    "Restart clears the board");

    total++;
    passed += check(Game.currentPlayer == 1 &&
                    Game.moveCount == 0 &&
                    Game.gameOver == 0 &&
                    Game.winner == 0 &&
                    Game.player1Score == 0 &&
                    Game.player2Score == 0,
                    "Restart resets all game information");

    total++;
    passed += check(!is_undo_available() &&
                    !is_redo_available(),
                    "Restart clears Undo and Redo history");


    // TEST 9: Save a move after Restart
    Game.board[5][3] = 'X';
    Game.currentPlayer = 2;
    Game.moveCount++;

    save_move_history(&Game);

    total++;
    passed += check(is_undo_available(),
                    "Undo becomes available after a new move");

    undo_move(&Game);

    total++;
    passed += check(board_is_empty(Game.board),
                    "Undo works correctly after Restart");


    // Final result
    printf("\n========== TEST RESULTS ==========\n");
    printf("Passed: %d / %d\n", passed, total);

    if (passed == total)
        printf("ALL TESTS PASSED!\n");
    else
        printf("SOME TESTS FAILED!\n");

    return 0;
}
