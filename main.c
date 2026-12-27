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
        if (choice == 1) { //pvp
            start_new_game(choice, &player1, &player2);
            continue;
        }
        if (choice == 2) { //pvc
            start_new_game(choice, &player1, &computer);
            break;
        }
        if (choice == 3) {   // Load saved game
            int game_id;
            list_saved_games();
            printf("Enter saved game ID: ");
            if (scanf("%d", &game_id) != 1 || validate_saved_game(game_id)!=1) {
                clear_input_buffer();
                printf(bold red"Sorry the ID is invalid it's maybe due to the file cannot be read, or the saved game data is corrupted/inconsistent or that id doesn't even exist"COLOR_RESET"\n");
                continue;
            }
            clear_input_buffer();
            GameState saved_game;
            if (load_game(game_id, &saved_game)) {
                
                break;
            }
            continue;
        }
        if (choice == 4) {   // Leaderboard & history
            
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