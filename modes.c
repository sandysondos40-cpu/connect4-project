#include "modes.h"
#include "board.h"
#include "input.h"
#include "stats.h"
#include "save_load.h"
#include "colors.h"
#include "history.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
void display_game_controls()
{
    printf(bright_yellow "[S] Save Game" COLOR_RESET
           "  " bright_red "[Q] Quit Game" COLOR_RESET "\n");
}

static void display_move_controls(void)
{
    printf(bright_cyan "[U] Undo" COLOR_RESET
           "  " bright_cyan "[R] Redo" COLOR_RESET
           "  " bright_cyan "[N] Restart" COLOR_RESET "\n");
}

static void refresh_game_screen(const char *mode, int game_id,
                                const char *name1, const char *name2,
                                int score1, int score2,
                                char board[row][col])
{
    printf("\033[2J\033[H");
    printf(bright_blue "\n========== CONNECT 4 ==========\n" COLOR_RESET);
    printf(cyan "Game ID: %d" COLOR_RESET " | " yellow "Mode: %s" COLOR_RESET "\n",
           game_id, mode);
    printf(blue "%s" COLOR_RESET ": %d | " blue "%s" COLOR_RESET ": %d\n",
           name1, score1, name2, score2);
    display_game_controls();
    display_board(board);
    printf(bright_cyan "[1-7] Drop piece" COLOR_RESET "\n");
    display_move_controls();
}
void start_pvp(Player *player1, Player *player2)
{
    initialize_player(player1, &player_count);
    initialize_player(player2, &player_count);

    GameState game;
    memset(&game, 0, sizeof(game));
    initialize_board(game.board);
    game.turn = 1;
    game.currentPlayer = 1;
    game.game_id = generate_game_id();
    snprintf(game.mode, sizeof(game.mode), "PvP");
    snprintf(game.player1_name, sizeof(game.player1_name), "%s", player1->name);
    snprintf(game.player2_name, sizeof(game.player2_name), "%s", player2->name);
    time_t now = time(NULL);
    struct tm *local = localtime(&now);
    strftime(game.timestamp, sizeof(game.timestamp), "%Y-%m-%d %H:%M:%S", local);
    save_move_history(&game);

    printf(bright_blue "\n========== CONNECT 4 ==========\n" COLOR_RESET);
    printf(cyan "Game ID: %d" COLOR_RESET " | " yellow "Mode: PvP" COLOR_RESET "\n", game.game_id);
    printf(blue "%s" COLOR_RESET ": %d | " blue "%s" COLOR_RESET ": %d\n",
           player1->name, 0, player2->name, 0);
    display_game_controls();
    display_board(game.board);
    printf(bright_cyan "[1-7] Drop piece" COLOR_RESET "\n");
    display_move_controls();
    int turn = 1;
    for (;;) {
        char piece = (turn == 1) ? 'X' : 'O';
        printf(bright_cyan "\n%s (%c)" COLOR_RESET ", choose a column:\n",
               turn == 1 ? player1->name : player2->name, piece);
        int column = 0;
        GameCommand command = get_game_command(&column);
        switch (command) {
        case MOVE:
            if (!drop_piece(game.board, column, piece)) {
                printf(bright_yellow "That column is full. Choose another column." COLOR_RESET "\n");
                continue;
            }
            game.moveCount++;
            game.currentPlayer = turn;
            game.turn = turn;
            game.scorePlayer1 = calculate_score(game.board, 'X');
            game.scorePlayer2 = calculate_score(game.board, 'O');
            save_move_history(&game);
            break;

        case UNDO:
            undo_move(&game);
            turn = get_last_undo_player();
            game.turn = turn;
            game.currentPlayer = turn;
            refresh_game_screen("PvP", game.game_id,
                                player1->name, player2->name,
                                game.scorePlayer1, game.scorePlayer2,
                                game.board);
            continue;

        case REDO:
            redo_move(&game);
            turn = get_last_redo_player() == 1 ? 2 : 1;
            game.turn = turn;
            game.currentPlayer = turn;
            refresh_game_screen("PvP", game.game_id,
                                player1->name, player2->name,
                                game.scorePlayer1, game.scorePlayer2,
                                game.board);
            continue;

        case RESTART:
            restart_game(&game);
            turn = 1;
            refresh_game_screen("PvP", game.game_id,
                                player1->name, player2->name,
                                game.scorePlayer1, game.scorePlayer2,
                                game.board);
            continue;

        case SAVE:
            save_game(&game);
            continue;

        case QUIT:
            return;

        case INVALID:
        case NONE:
            printf("Invalid input! Try again.\n");
            continue;
        }
        refresh_game_screen("PvP", game.game_id,
                            player1->name, player2->name,
                            game.scorePlayer1, game.scorePlayer2,
                            game.board);

        if (is_board_full(game.board)) {
            MatchRecord match = calculate_match_result(game.board, game.game_id,
                                                       "PvP", player1, player2);
            update_player_stats(players, &player_count, &match);
            record_match(&match);
            save_player_profiles(players, player_count);
            int winner = (match.score1 > match.score2) ? 1 :
                         (match.score2 > match.score1) ? 2 : 0;
            display_game_over(player1->name, player2->name,
                              match.score1, match.score2, winner);
            delete_saved_game(game.game_id);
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

    GameState game;
    memset(&game, 0, sizeof(game));
    initialize_board(game.board);
    game.turn = 1;
    game.currentPlayer = 1;
    game.game_id = generate_game_id();
    snprintf(game.mode, sizeof(game.mode), "PvC");
    snprintf(game.player1_name, sizeof(game.player1_name), "%s", player1->name);
    snprintf(game.player2_name, sizeof(game.player2_name), "%s", "computer");
    time_t now = time(NULL);
    struct tm *local = localtime(&now);
    strftime(game.timestamp, sizeof(game.timestamp), "%Y-%m-%d %H:%M:%S", local);
    save_move_history(&game);

    int turn = 1;
    printf(bright_blue "\n========== CONNECT 4 ==========\n" COLOR_RESET);
    printf(cyan "Game ID: %d" COLOR_RESET " | " yellow "Mode: PvC" COLOR_RESET "\n", game.game_id);
    printf(blue "%s" COLOR_RESET ": %d | " magenta "Computer" COLOR_RESET ": %d\n",
           player1->name, 0, 0);
    display_game_controls();
    display_board(game.board);
    printf(bright_cyan "[1-7] Drop piece" COLOR_RESET "\n");
    display_move_controls();
    for (;;) {
        int column;
        int piece_dropped = 0;
        char piece = (turn == 1) ? 'X' : 'O';
        if (turn == 1) {
            printf(bright_cyan "\n%s (%c)" COLOR_RESET ", choose a column:\n", player1->name, piece);
            column = 0;
            GameCommand command = get_game_command(&column);
        switch (command) {
        case MOVE:
        if (!drop_piece(game.board, column, piece)) {
            printf(bright_yellow "That column is full. Choose another column." COLOR_RESET "\n");
            continue;
        }
        piece_dropped = 1;
        break;

        case UNDO:
            undo_move(&game);
            if (game.moveCount > 1 && is_undo_available())
                undo_move(&game);
            turn = 1;
            game.turn = 1;
            game.currentPlayer = 1;
            game.scorePlayer1 = calculate_score(game.board, 'X');
            game.scorePlayer2 = calculate_score(game.board, 'O');
            refresh_game_screen("PvC", game.game_id,
                                player1->name, "Computer",
                                game.scorePlayer1, game.scorePlayer2,
                                game.board);
            continue;

        case REDO:
            redo_move(&game);
            if (is_redo_available())
                redo_move(&game);
            turn = 1;
            game.turn = 1;
            game.currentPlayer = 1;
            game.scorePlayer1 = calculate_score(game.board, 'X');
            game.scorePlayer2 = calculate_score(game.board, 'O');
            refresh_game_screen("PvC", game.game_id,
                                player1->name, "Computer",
                                game.scorePlayer1, game.scorePlayer2,
                                game.board);
            continue;

        case RESTART:
            restart_game(&game);
            turn = 1;
            refresh_game_screen("PvC", game.game_id,
                                player1->name, "Computer",
                                game.scorePlayer1, game.scorePlayer2,
                                game.board);
            continue;

        case SAVE:
            save_game(&game);
            continue;

        case QUIT:
            return;

        case INVALID:
        case NONE:
            printf("Invalid input! Try again.\n");
            continue;
}
        } else {
            column = computer_move(game.board);
            printf(magenta "\nComputer chooses column %d." COLOR_RESET "\n", column);
        }

        if (!piece_dropped && !drop_piece(game.board, column, piece)) {
            continue;
        }
        game.moveCount++;
        game.currentPlayer = turn;
        game.turn = turn;
        game.scorePlayer1 = calculate_score(game.board, 'X');
        game.scorePlayer2 = calculate_score(game.board, 'O');
        save_move_history(&game);
        refresh_game_screen("PvC", game.game_id,
                            player1->name, "Computer",
                            game.scorePlayer1, game.scorePlayer2,
                            game.board);

        if (is_board_full(game.board)) {
            MatchRecord match = calculate_match_result(game.board, game.game_id,
                                                       "PvC", player1, player2);
            update_player_stats(players, &player_count, &match);
            record_match(&match);
            save_player_profiles(players, player_count);
            int winner = (match.score1 > match.score2) ? 1 :
                         (match.score2 > match.score1) ? 2 : 0;
            display_game_over(player1->name, player2->name,
                              match.score1, match.score2, winner);
            delete_saved_game(game.game_id);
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