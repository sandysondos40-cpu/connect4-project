#include <stdio.h>
#include "board.h"
#include "colors.h"
#include "game.h"
#include "input.h"
#include <string.h>
#include "stats.h"


int main() {
    int choice;
    Player player1;
    Player player2;

    while (1) {
        choice = main_menu();
        if (choice == 1) {
            initialize_game(choice, &player1, &player2);
            break;
        }
        if (choice == 2) {
            initialize_game(choice, &player1, &player2);
            break;
        }
        if (choice == 3) {
            // Load saved game
            break;
        }
        if (choice == 4) {
            // Leaderboard & history
            continue;
        }
        if (choice == 5) {
            rules();
            continue;
        }
        if (choice == 6) {
            exit_program();
        }
    }
    char board[row][col];
    initialize_board(board);
    display_board(board);
    return 0;
}