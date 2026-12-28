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
#ifdef _WIN32
#include <windows.h>
#endif

static void print_control_line(void)
{
    const char *line =
        "[1-7] Drop | [U] Undo | [R] Redo | [N] Restart | [S] Save | [Q] Quit";
    int width = 80;
#ifdef _WIN32
    CONSOLE_SCREEN_BUFFER_INFO info;
    if (GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info))
        width = info.srWindow.Right - info.srWindow.Left + 1;
#endif
    int indent = (width - (int)strlen(line)) / 2;
    if (indent < 0)
        indent = 0;

    for (int i = 0; i < indent; i++)
        putchar(' ');
    printf(bright_green "[1-7] Drop" COLOR_RESET
           " | " bright_cyan "[U] Undo" COLOR_RESET
           " | " bright_cyan "[R] Redo" COLOR_RESET
           " | " bright_cyan "[N] Restart" COLOR_RESET
           " | " bright_green "[S] Save" COLOR_RESET
           " | " bright_red "[Q] Quit" COLOR_RESET "\n");
}

static void clear_game_screen(void)
{
    printf("\033[3J\033[H\033[2J");
    fflush(stdout);
}

void display_game_screen(const char *mode, int game_id,
                         const char *name1, const char *name2,
                         int score1, int score2, int turn,
                         char board[row][col])
{
    clear_game_screen();
    printf(bold_white "CONNECT 4  |  Game ID: #%d  |  Mode: %s\n" COLOR_RESET,
           game_id, mode);
    printf(bright_blue "-------------------------------------------------------------\n" COLOR_RESET);
    printf(blue "Player 1 (X): %-28s" COLOR_RESET " Score: %d\n", name1, score1);
    printf(blue "Player 2 (O): %-28s" COLOR_RESET " Score: %d\n", name2, score2);
    printf(bright_blue "-------------------------------------------------------------\n" COLOR_RESET);
    printf("                         " yellow "Current Turn: %s [%c]\n" COLOR_RESET,
           turn == 1 ? name1 : name2, turn == 1 ? 'X' : 'O');
    display_board(board);
    print_control_line();
}

void display_finished_game_screen(const char *mode, int game_id,
                                   const char *name1, const char *name2,
                                   int score1, int score2,
                                   char board[row][col])
{
    clear_game_screen();
    printf(bold_white "CONNECT 4  |  Game ID: #%d  |  Mode: %s\n" COLOR_RESET,
           game_id, mode);
    printf(bright_blue "-------------------------------------------------------------\n" COLOR_RESET);
    printf(blue "Player 1 (X): %-28s" COLOR_RESET " Score: %d\n", name1, score1);
    printf(blue "Player 2 (O): %-28s" COLOR_RESET " Score: %d\n", name2, score2);
    display_board(board);

    if (score1 > score2)
        printf(bright_green "\nGAME OVER! %s Wins!\n" COLOR_RESET, name1);
    else if (score2 > score1)
        printf(bright_green "\nGAME OVER! %s Wins!\n" COLOR_RESET, name2);
    else
        printf(bright_yellow "\nGAME OVER! It's a Draw!\n" COLOR_RESET);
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

    display_game_screen("PvP", game.game_id,
                        player1->name, player2->name,
                        0, 0, 1, game.board);
    int turn = 1;
    int live_score1 = 0;
    int live_score2 = 0;
    for (;;) {
        char piece = (turn == 1) ? 'X' : 'O';
        printf("                         " bright_cyan "%s (%c)" COLOR_RESET ", choose a column:\n",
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
            live_score1 = calculate_score(game.board, 'X');
            live_score2 = calculate_score(game.board, 'O');
            game.scorePlayer1 = live_score1;
            game.scorePlayer2 = live_score2;
            switch_player(&turn);
            game.turn = turn;
            game.currentPlayer = turn;
            save_move_history(&game);
            if (!is_board_full(game.board))
                save_game_silently(&game);
            break;

            case UNDO:
                undo_move(&game);

                turn = game.turn;
                game.currentPlayer = turn;
                live_score1 = calculate_score(game.board, 'X');
                live_score2 = calculate_score(game.board, 'O');
                game.scorePlayer1 = live_score1;
                game.scorePlayer2 = live_score2;

                display_game_screen("PvP", game.game_id,
                                    player1->name, player2->name,
                                    live_score1, live_score2,
                                    turn, game.board);
                continue;

            case REDO:
                redo_move(&game);

                turn = game.turn;
                game.currentPlayer = turn;
                live_score1 = calculate_score(game.board, 'X');
                live_score2 = calculate_score(game.board, 'O');
                game.scorePlayer1 = live_score1;
                game.scorePlayer2 = live_score2;

                display_game_screen("PvP", game.game_id,
                                    player1->name, player2->name,
                                    live_score1, live_score2,
                                    turn, game.board);
                continue;

        case RESTART:
            restart_game(&game);
            turn = 1;
            live_score1 = 0;
            live_score2 = 0;
            display_game_screen("PvP", game.game_id,
                                player1->name, player2->name,
                                live_score1, live_score2, turn,
                                game.board);
            continue;

        case SAVE:
            save_game(&game);
            continue;

        case QUIT:
            return;

        case INVALID:
        case NONE:
            printf(bright_red "Invalid input! Try again." COLOR_RESET "\n");
            continue;
        }
        display_game_screen("PvP", game.game_id,
                            player1->name, player2->name,
                            live_score1, live_score2, turn,
                            game.board);

        if (is_board_full(game.board)) {
            MatchRecord match = calculate_match_result(game.board, game.game_id,
                                                       "PvP", player1, player2);
            game.scorePlayer1 = match.score1;
            game.scorePlayer2 = match.score2;
            update_player_stats(players, &player_count, &match);
            record_match(&match);
            save_player_profiles(players, player_count);
            int winner = (match.score1 > match.score2) ? 1 :
                         (match.score2 > match.score1) ? 2 : 0;
            display_game_over(player1->name, player2->name,
                              match.score1, match.score2, winner);
            return;
        }

    }
}

void start_pvc(Player *player1, Player *player2)
{
    initialize_player(player1, &player_count);
    if (find_player(players, player_count, "computer") == -1 &&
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
    int live_score1 = 0;
    int live_score2 = 0;
    display_game_screen("PvC", game.game_id,
                        player1->name, "Computer",
                        0, 0, 1, game.board);
    for (;;) {
        int column;
        int piece_dropped = 0;
        char piece = (turn == 1) ? 'X' : 'O';
        if (turn == 1) {
            printf("                         " bright_cyan "%s (%c)" COLOR_RESET ", choose a column:\n", player1->name, piece);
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
            if (is_undo_available()) {
                undo_move(&game);
                if (game.turn == 2 && is_undo_available()) {
                    undo_move(&game);
                }
            }

            turn = game.turn;
            game.currentPlayer = turn;
            live_score1 = calculate_score(game.board, 'X');
            live_score2 = calculate_score(game.board, 'O');
            game.scorePlayer1 = live_score1;
            game.scorePlayer2 = live_score2;

            display_game_screen("PvC", game.game_id,
                                player1->name, "Computer",
                                live_score1, live_score2,
                                turn, game.board);
            continue;

        case REDO:
            if (is_redo_available()) {
                redo_move(&game);
                if (game.turn == 2 && is_redo_available()) {
                    redo_move(&game);
                }
            }

            turn = game.turn;
            game.currentPlayer = turn;
            live_score1 = calculate_score(game.board, 'X');
            live_score2 = calculate_score(game.board, 'O');
            game.scorePlayer1 = live_score1;
            game.scorePlayer2 = live_score2;

            display_game_screen("PvC", game.game_id,
                                player1->name, "Computer",
                                live_score1, live_score2,
                                turn, game.board);
            continue;

        case RESTART:
            restart_game(&game);
            turn = 1;
            live_score1 = 0;
            live_score2 = 0;
            display_game_screen("PvC", game.game_id,
                                player1->name, "Computer",
                                live_score1, live_score2, turn,
                                game.board);
            continue;

        case SAVE:
            save_game(&game);
            continue;

        case QUIT:
            return;

        case INVALID:
        case NONE:
            printf(bright_red "Invalid input! Try again." COLOR_RESET "\n");
            continue;
}
        } else {
            column = computer_move(game.board);
            printf("                         " magenta "Computer chooses column %d." COLOR_RESET "\n", column);
        }

        if (!piece_dropped && !drop_piece(game.board, column, piece)) {
            continue;
        }
        game.moveCount++;
        game.currentPlayer = turn;
        live_score1 = calculate_score(game.board, 'X');
        live_score2 = calculate_score(game.board, 'O');
        game.scorePlayer1 = live_score1;
        game.scorePlayer2 = live_score2;
        switch_player(&turn);
        game.turn = turn;
        game.currentPlayer = turn;
        save_move_history(&game);
        if (!is_board_full(game.board))
            save_game_silently(&game);
        display_game_screen("PvC", game.game_id,
                            player1->name, "Computer",
                            live_score1, live_score2, turn,
                            game.board);

        if (is_board_full(game.board)) {
            MatchRecord match = calculate_match_result(game.board, game.game_id,
                                                       "PvC", player1, player2);
            game.scorePlayer1 = match.score1;
            game.scorePlayer2 = match.score2;
            update_player_stats(players, &player_count, &match);
            record_match(&match);
            save_player_profiles(players, player_count);
            int winner = (match.score1 > match.score2) ? 1 :
                         (match.score2 > match.score1) ? 2 : 0;
            display_game_over(player1->name, player2->name,
                              match.score1, match.score2, winner);
            return;
        }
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