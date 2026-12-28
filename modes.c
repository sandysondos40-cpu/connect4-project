#include "modes.h"
#include "board.h"
#include "input.h"
#include "stats.h"
#include "save_load.h"
#include "colors.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
void display_game_controls()
{
    printf("\n-----------------------------------------\n");
    printf("              GAME CONTROLS              \n");
    printf("-----------------------------------------\n");

    printf("[1-7] Drop Piece\n");
    printf("[U]   Undo\n");
    printf("[R]   Redo\n");
    printf("[N]   Restart\n");
    printf("[S]   Save Game\n");
    printf("[Q]   Quit Game\n");

    printf("-----------------------------------------\n");
}
void start_pvp(Player *player1, Player *player2)
{
    initialize_player(player1, &player_count);
    initialize_player(player2, &player_count);

    char board[row][col];
    initialize_board(board);
    int turn = 1;
    int game_id = generate_game_id();
    printf(bright_blue "\n========== CONNECT 4 ==========\n" COLOR_RESET);
    printf(cyan "Game ID: %d" COLOR_RESET " | " yellow "Mode: PvP" COLOR_RESET "\n", game_id);
    printf(blue "%s" COLOR_RESET ": %d | " blue "%s" COLOR_RESET ": %d\n",
           player1->name, 0, player2->name, 0);
    display_board(board);
    display_game_controls();
    for (;;) {
        char piece = (turn == 1) ? 'X' : 'O';
        printf(bright_cyan "\n%s (%c)" COLOR_RESET ", choose a column:\n",
               turn == 1 ? player1->name : player2->name, piece);
        int column = get_column_input(col);
        GameCommand command = get_game_command(&column);
        switch (command) {
        case MOVE:
        drop_piece(board, column, piece);
        break;

        case UNDO:
         undo_move( &game_id);
        break;

    case REDO:
        redo_move( &game_id);
        break;

    case RESTART:
        restart_game( &game_id);
        break;

    case SAVE:
        save_game(&game_id);
        printf(bright_green "Game saved successfully!" COLOR_RESET "\n");
        break;

    case QUIT:
        return;

    case INVALID:
        printf("Invalid input! Try again.\n");
        break;
}
        if (!drop_piece(board, column, piece)) {
            printf(bright_yellow "That column is full. Choose another column." COLOR_RESET "\n");
            continue;
        }
        printf("\033[2J\033[H");
        display_board(board);
        fflush(stdout);

        int score1 = calculate_score(board, 'X');
        int score2 = calculate_score(board, 'O');
        printf(cyan "Game ID: %d" COLOR_RESET " | " blue "%s" COLOR_RESET ": %d | " blue "%s" COLOR_RESET ": %d\n",
               game_id, player1->name, score1, player2->name, score2);

        if (is_board_full(board)) {
            MatchRecord match = calculate_match_result(board, game_id, "PvP", player1, player2);
            update_player_stats(players, &player_count, &match);
            record_match(&match);
            save_player_profiles(players, player_count);
            int winner = (match.score1 > match.score2) ? 1 :
                         (match.score2 > match.score1) ? 2 : 0;
            display_game_over(player1->name, player2->name,
                              match.score1, match.score2, winner);
            return;
        }

        switch_player(&turn);
    }
}

void start_pvc(Player *player1, Player *player2)
{
    initialize_player(player1, &player_count);
    if (find_player(players, player_count, player2->name) == -1 &&
        player_count < 1000) {
        players[player_count] = *player2;
        player_count++;
    }

    char board[row][col];
    initialize_board(board);
    int turn = 1;
    int game_id = generate_game_id();
    printf(bright_blue "\n========== CONNECT 4 ==========\n" COLOR_RESET);
    printf(cyan "Game ID: %d" COLOR_RESET " | " yellow "Mode: PvC" COLOR_RESET "\n", game_id);
    printf(blue "%s" COLOR_RESET ": %d | " magenta "Computer" COLOR_RESET ": %d\n",
           player1->name, 0, 0);
    display_board(board);
    display_game_controls();
    for (;;) {
        int column;
        char piece = (turn == 1) ? 'X' : 'O';
        if (turn == 1) {
            printf(bright_cyan "\n%s (%c)" COLOR_RESET ", choose a column:\n", player1->name, piece);
            column = get_column_input(col);
             GameCommand command = get_game_command(&column);
        switch (command) {
        case MOVE:
        drop_piece(board, column, piece);
        break;

        case UNDO:
         undo_move( &game_id);
        break;

    case REDO:
        redo_move( &game_id);
        break;

    case RESTART:
        restart_game( &game_id);
        break;

    case SAVE:
        save_game(&game_id);
        printf(bright_green "Game saved successfully!" COLOR_RESET "\n");
        break;

    case QUIT:
        return;

    case INVALID:
        printf("Invalid input! Try again.\n");
        break;
}
        } else {
            column = computer_move(board);
            printf(magenta "\nComputer chooses column %d." COLOR_RESET "\n", column);
        }

        if (!drop_piece(board, column, piece)) {
            continue;
        }
        printf("\033[2J\033[H");
        display_board(board);
        fflush(stdout);

        int score1 = calculate_score(board, 'X');
        int score2 = calculate_score(board, 'O');
        printf(cyan "Game ID: %d" COLOR_RESET " | " blue "%s" COLOR_RESET ": %d | " magenta "Computer" COLOR_RESET ": %d\n",
               game_id, player1->name, score1, score2);

        if (is_board_full(board)) {
            MatchRecord match = calculate_match_result(board, game_id, "PvC", player1, player2);
            update_player_stats(players, &player_count, &match);
            record_match(&match);
            save_player_profiles(players, player_count);
            int winner = (match.score1 > match.score2) ? 1 :
                         (match.score2 > match.score1) ? 2 : 0;
            display_game_over(player1->name, player2->name,
                              match.score1, match.score2, winner);
            return;
        }

        switch_player(&turn);
    }
}

void switch_player(int *current_player)
{
    if (current_player == NULL)
        return;
    *current_player = (*current_player == 1) ? 2 : 1;
}

int get_current_player(const int *current_player)
{
    return current_player == NULL ? 0 : *current_player;
}

int get_random_move(char board[row][col])
{
    int available[col];
    int count = 0;

    for (int column = 1; column <= col; column++) {
        if (!is_column_full(board, column))
            available[count++] = column;
    }
    if (count == 0)
        return 0;

    static int seeded;
    if (!seeded) {
        srand((unsigned int)time(NULL));
        seeded = 1;
    }
    return available[rand() % count];
}

int computer_move(char board[row][col])
{
    static int seeded;
    if (!seeded) {
        srand((unsigned int)time(NULL));
        seeded = 1;
    }

    int chance = rand() % 100;

    for (int column = 1; column <= col; column++) {
        if (is_column_full(board, column))
            continue;
        char copy[row][col];
        memcpy(copy, board, sizeof(copy));
        drop_piece(copy, column, 'O');
        if (check_winner(copy, 'O'))
            return column;
    }

    if (chance < 55) {
        for (int column = 1; column <= col; column++) {
            if (is_column_full(board, column))
                continue;
            char copy[row][col];
            memcpy(copy, board, sizeof(copy));
            drop_piece(copy, column, 'X');
            if (check_winner(copy, 'X'))
                return column;
        }
    }

    return get_random_move(board);
}