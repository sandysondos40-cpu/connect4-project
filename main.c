#include <stdio.h>
#include "board.h"
#include "colors.h"
#include "game.h"
#include "input.h"
#include <string.h>
#include "stats.h"
#include "save_load.h"

int player_count;

int main() {
    int choice;
    Player player1;
    Player player2;
    MatchRecord matches[MAX_MATCHES];
    player_count = load_player_profiles(players, 1000);
    load_match_history(matches, MAX_MATCHES);

    while (1) {
        choice = main_menu();
        if (choice == 1) {       //pvp
            start_new_game(choice, &player1, &player2);
            continue;
        }
        if (choice == 2) {       //pvc
            start_new_game(choice, &player1, &computer);
            continue;
        }
        if (choice == 3) {   // Load saved game
            int game_id;
            list_saved_games();
            printf("Enter saved game ID: ");
            if (scanf("%d", &game_id) != 1) {
                clear_input_buffer();
                printf(bold red "Invalid game ID." COLOR_RESET "\n");
                continue;
            }
            clear_input_buffer();
            GameState saved_game;
            if (load_game(game_id, &saved_game)) {
                continue_saved_game(&saved_game);
            }
            continue;
        }
        if (choice == 4) {   // Leaderboard & history
            while (1) {
                printf(blue "\n========================================\n"
                        red "       LEADERBOARD & MATCH HISTORY\n" blue
                       "========================================\n\n"
                       yellow "1. Top Players Leaderboard\n"
                       "2. Search Player\n"
                       "3. Highest Score Record\n"
                       "4. Recent Matches\n"
                       "5. Filter Matches by Date\n"
                       "6. Return to Main Menu\n\n" red
                       "========================================\n" blue
                       "Choose an option:" COLOR_RESET "\n");

                int leaderboard_choice = get_menu_choice(1, 6);
                if (leaderboard_choice == 6) {
                    printf("Returning to main menu.\n");
                    break;
                }
                leader_board_options(leaderboard_choice);
                printf("\nPress Enter to return to the leaderboard options...");
                clear_input_buffer();
            }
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
    return 0;
}