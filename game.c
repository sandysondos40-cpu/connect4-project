#include <stdio.h>
#include "colors.h"
#include "game.h"
#include "input.h"
#include <windows.h>
#include <string.h>
#include "stats.h"
#include "board.h"
#include "save_load.h"
#include "history.h"
#include <time.h>
#include "modes.h"

Player players[1000];

MatchRecord calculate_match_result(char board[][col], int game_id,
                                   const char *mode,
                                   const Player *player1,
                                   const Player *player2)
{
    MatchRecord match;
    time_t now = time(NULL);
    struct tm *local = localtime(&now);

    match.game_id = game_id;
    strftime(match.date, sizeof(match.date), "%Y-%m-%d %H:%M:%S", local);
    snprintf(match.mode, sizeof(match.mode), "%s", mode);
    snprintf(match.player1_name, sizeof(match.player1_name), "%s", player1->name);
    snprintf(match.player2_name, sizeof(match.player2_name), "%s", player2->name);
    match.score1 = calculate_score(board, 'X');
    match.score2 = calculate_score(board, 'O');

    if (match.score1 > match.score2)
        snprintf(match.outcome, sizeof(match.outcome), "%s", "Player 1 Wins");
    else if (match.score2 > match.score1)
        snprintf(match.outcome, sizeof(match.outcome), "%s", "Player 2 Wins");
    else
        snprintf(match.outcome, sizeof(match.outcome), "%s", "Draw");

    return match;
}

int main_menu(void){ //this makes a menu interface with 6 options for the user 
printf(bold red "\t\t\t  ==================================================\n");
printf( bold red "\t\t\t\t   CONNECT 4 - TOURNAMENT EDITION" COLOR_RESET "\n");
printf(bold red "\t\t\t  ==================================================\n");
printf( yellow bold "\t\t\t\t\t  ---MAIN MENU---" COLOR_RESET "\n\n");
printf(magenta"[1]" COLOR_RESET " " cyan "New Game: Player 1 vs. Player 2 (PvP)" COLOR_RESET "\n");
printf(magenta"[2]" COLOR_RESET " " cyan "New Game: Player 1 vs. Computer (PvC)" COLOR_RESET "\n");
printf(magenta"[3]" COLOR_RESET " " cyan "Load Saved Game" COLOR_RESET "\n");
printf(magenta"[4]" COLOR_RESET " " cyan "Leaderboard & Match History Queries" COLOR_RESET "\n");
printf(magenta"[5]" COLOR_RESET " " cyan "How to Play & Scoring Rules" COLOR_RESET "\n");
printf(magenta"[6]" COLOR_RESET " " cyan "Exit Game" COLOR_RESET "\n");
int choice=get_menu_choice(1,6); 
return choice;
}
void rules() { //this prints the rules and fullfills how to play option
    printf(bold softorange "\n\t\t\t\t==========================================\n" COLOR_RESET);
    printf(bold coolcyan   "\t\t\t\t       HOW TO PLAY & SCORING RULES        \n" COLOR_RESET);
    printf(bold softorange "\t\t\t\t==========================================\n\n" COLOR_RESET);

    printf(bold yellow "HOW TO PLAY:\n" COLOR_RESET);
    printf(gray " - Players take turns dropping discs into columns 1 to 7." COLOR_RESET "\n");
    printf(gray " - Discs fall to the lowest empty slot in that column." COLOR_RESET "\n");
    printf(gray " - Player 1 plays as " COLOR_RESET bold mint "X" COLOR_RESET gray " | Player 2 (or computer) plays as " COLOR_RESET bold magenta "O" COLOR_RESET gray ".\n" COLOR_RESET);
    printf(gray " - First to connect 4 in a row (horizontal, vertical,\n");
    printf("   or diagonal) wins the match.\n");
    printf(" - The match continues until all 42 cells are filled.\n");
    printf(" - 4, 5, or 6 connected pieces add 100, 150, or 200 points.\n");
    printf(" - The player with the higher total score wins; ties are draws.\n\n" COLOR_RESET);
    printf(bold yellow "SCORING SYSTEM:\n" COLOR_RESET);
    printf(" - " bold mint "Win" COLOR_RESET "  : +3 points (added to your leaderboard stats)\n");
    printf(" - " bold yellow "Draw" COLOR_RESET " : +1 point each\n");
    printf(" - " bold red "Loss" COLOR_RESET " : +0 points\n");
    printf(" - Matches are saved to your history after each game.\n\n");
    printf(bold softorange "------------------------------------------\n" COLOR_RESET);
    printf(bright_cyan "Press Enter to return to the main menu..." COLOR_RESET);
    clear_input_buffer();    
}
void exit_program()
{
    char *dots[] = {"", ".", "..", "...","....",".....","......",".......","........","........."};
    printf(bright_cyan "Thank you for playing our game :)" COLOR_RESET "\n");
    for (int i = 0; i < 10; i++)
    {
        printf( red bold "\rClosing%s" COLOR_RESET , dots[i]);
        Sleep(500);
    }
    printf("\n");
    exit(0);
}

static Player find_or_create_player(const char *name)
{
    Player player;
    memset(&player, 0, sizeof(player));

    if (name != NULL)
        snprintf(player.name, sizeof(player.name), "%s", name);

    int index = find_player(players, player_count, player.name);
    if (index != -1)
        return players[index];

    if (player_count < 1000) {
        players[player_count] = player;
        player_count++;
    }
    return player;
}

void continue_saved_game(GameState *game)
{
    if (game == NULL)
        return;

    Player player1 = find_or_create_player(game->player1_name);
    Player player2;

    if (strcmp(game->mode, "PvC") == 0)
        player2 = find_or_create_player("computer");
    else
        player2 = find_or_create_player(game->player2_name);

    int turn = game->turn;
    if (turn != 1 && turn != 2)
        turn = 1;
    int live_score1 = calculate_score(game->board, 'X');
    int live_score2 = calculate_score(game->board, 'O');
    game->scorePlayer1 = live_score1;
    game->scorePlayer2 = live_score2;

    save_move_history(game);

    display_game_screen(game->mode, game->game_id,
                        player1.name, player2.name,
                        live_score1, live_score2,
                        turn, game->board);

    for (;;) {
        int column;
        char piece = (turn == 1) ? 'X' : 'O';

        if (strcmp(game->mode, "PvC") == 0 && turn == 2) {
            column = computer_move(game->board);
            printf("                         " magenta "Computer chooses column %d." COLOR_RESET "\n", column);
        } else {
            printf("                         " bright_cyan "%s (%c)" COLOR_RESET ", choose a column:\n",
                   turn == 1 ? player1.name : player2.name, piece);
            column = 0;
            GameCommand command = get_game_command(&column);
            switch (command) {
            case UNDO:
                undo_move(game);
                turn = get_last_undo_player();
                if (turn != 1 && turn != 2)
                    turn = game->turn;
                game->turn = turn;
                game->currentPlayer = turn;
                live_score1 = calculate_score(game->board, 'X');
                live_score2 = calculate_score(game->board, 'O');
                game->scorePlayer1 = live_score1;
                game->scorePlayer2 = live_score2;
                display_game_screen(game->mode, game->game_id,
                                    player1.name, player2.name,
                                    live_score1, live_score2,
                                    turn, game->board);
                continue;

            case REDO:
                redo_move(game);
                turn = get_last_redo_player() == 1 ? 2 : 1;
                if (turn != 1 && turn != 2)
                    turn = game->turn;
                game->turn = turn;
                game->currentPlayer = turn;
                live_score1 = calculate_score(game->board, 'X');
                live_score2 = calculate_score(game->board, 'O');
                game->scorePlayer1 = live_score1;
                game->scorePlayer2 = live_score2;
                display_game_screen(game->mode, game->game_id,
                                    player1.name, player2.name,
                                    live_score1, live_score2,
                                    turn, game->board);
                continue;

            case RESTART:
                restart_game(game);
                turn = 1;
                game->turn = 1;
                game->currentPlayer = 1;
                save_move_history(game);
                live_score1 = 0;
                live_score2 = 0;
                display_game_screen(game->mode, game->game_id,
                                    player1.name, player2.name,
                                    live_score1, live_score2,
                                    turn, game->board);
                continue;

            case SAVE:
                save_game(game);
                continue;

            case QUIT:
                return;

            case MOVE:
                break;

            case INVALID:
            case NONE:
                printf(bright_red "Invalid command." COLOR_RESET "\n");
                continue;
            }
        }

        if (!drop_piece(game->board, column, piece)) {
            if (strcmp(game->mode, "PvC") != 0 || turn == 1)
                printf(bright_yellow "That column is full. Choose another column." COLOR_RESET "\n");
            continue;
        }
        game->moveCount++;
        game->currentPlayer = turn;
        live_score1 = calculate_score(game->board, 'X');
        live_score2 = calculate_score(game->board, 'O');
        game->scorePlayer1 = live_score1;
        game->scorePlayer2 = live_score2;
        switch_player(&turn);
        game->turn = turn;
        game->currentPlayer = turn;
        save_move_history(game);
        if (!is_board_full(game->board))
            save_game_silently(game);
        display_game_screen(game->mode, game->game_id,
                            player1.name, player2.name,
                            live_score1, live_score2,
                            turn, game->board);

        if (is_board_full(game->board)) {
            game->gameOver = 1;

            MatchRecord match = calculate_match_result(game->board, game->game_id,
                                                       game->mode,
                                                       &player1, &player2);
            game->scorePlayer1 = match.score1;
            game->scorePlayer2 = match.score2;
            int winner = (match.score1 > match.score2) ? 1 :
                         (match.score2 > match.score1) ? 2 : 0;
            game->winner = winner;
            update_player_stats(players, &player_count, &match);
            record_match(&match);
            save_player_profiles(players, player_count);
            display_game_over(player1.name, player2.name,
                              match.score1, match.score2, winner);
            return;
        }
    }
}

void start_new_game(int option, Player *player1, Player *player2)
{
    if (player1 == NULL || (option == 1 && player2 == NULL))
    {
        printf(bold red "Something went wrong! please try to rerun the game later" COLOR_RESET "\n");
        exit_program();
        return;
    }

    if (option == 1)
    {
        start_pvp(player1, player2);
    }
    else if (option == 2)
    {   
        start_pvc(player1, player2);
    }
    else
    {
        return;
    }
}