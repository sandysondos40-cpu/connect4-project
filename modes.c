#include "modes.h"
#include "board.h"
#include "input.h"
#include "stats.h"
#include "save_load.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

void start_pvp(Player *player1, Player *player2)
{
    initialize_player(player1, &player_count);
    initialize_player(player2, &player_count);

    char board[row][col];
    initialize_board(board);
    int turn = 1;
    int game_id = generate_game_id();
    printf("\n========== CONNECT 4 ==========\n");
    printf("Game ID: %d | Mode: PvP\n", game_id);
    printf("%s: 0 | %s: 0\n", player1->name, player2->name);
    display_board(board);

    for (;;) {
        char piece = (turn == 1) ? 'X' : 'O';
        printf("\n%s (%c), choose a column:\n",
               turn == 1 ? player1->name : player2->name, piece);

        int column = get_column_input(col);
        if (!drop_piece(board, column, piece)) {
            printf("That column is full. Choose another column.\n");
            continue;
        }
        printf("\033[2J\033[H");
        display_board(board);
        fflush(stdout);

        int score1 = calculate_score(board, 'X');
        int score2 = calculate_score(board, 'O');
        printf("Game ID: %d | %s: %d | %s: %d\n",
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
    printf("\n========== CONNECT 4 ==========\n");
    printf("Game ID: %d | Mode: PvC\n", game_id);
    printf("%s: 0 | Computer: 0\n", player1->name);
    display_board(board);

    for (;;) {
        int column;
        char piece = (turn == 1) ? 'X' : 'O';
        if (turn == 1) {
            printf("\n%s (%c), choose a column:\n", player1->name, piece);
            column = get_column_input(col);
        } else {
            column = computer_move(board);
            printf("\nComputer chooses column %d.\n", column);
        }

        if (!drop_piece(board, column, piece)) {
            continue;
        }
        printf("\033[2J\033[H");
        display_board(board);
        fflush(stdout);

        int score1 = calculate_score(board, 'X');
        int score2 = calculate_score(board, 'O');
        printf("Game ID: %d | %s: %d | Computer: %d\n",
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