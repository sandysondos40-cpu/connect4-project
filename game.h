#ifndef GAME_H
#define GAME_H
#include <stdlib.h>
#include "stats.h"
#define row 6
#define col 7
#define NAME_SIZE 80
#define TIME_SIZE 30
extern Player players[1000];
extern int player_count;
typedef struct
{
    char board[row][col];
    int currentPlayer;
    int player1Score;
    int player2Score;
    int moveCount;
    int gameOver;
    int winner;
    int game_id;
    char timestamp[TIME_SIZE];
    char mode[5];
    char player1_name[NAME_SIZE];
    char player2_name[NAME_SIZE];
    int scorePlayer1;
    int scorePlayer2;
    int turn;
} GameState;
void rules();
int main_menu();
void exit_program();
void start_new_game(int option, Player *player1, Player *player2);
void continue_saved_game(GameState *game);
MatchRecord calculate_match_result(char board[][col], int game_id,
                                   const char *mode,
                                   const Player *player1,
                                   const Player *player2);
#endif