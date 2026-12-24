#include <stdio.h>
#include "board.h"
#include "colors.h"
#include "game.h"
#include "input.h"
#include <string.h>


int main() {
    int choice;

    while (1) {
        choice = main_menu();
        if (choice == 1) {
            char p1_name[50];
            char p2_name[50];
           get_player_name(p1_name, sizeof(p1_name), 1);
           get_player_name(p2_name, sizeof(p2_name), 2);
            break;
        }
        if (choice == 2) {
           char p1_name[50];
           get_player_name(p1_name, sizeof(p1_name), 1);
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