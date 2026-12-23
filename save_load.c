#include "save_load.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#ifdef _WIN32
#include <windows.h>
#endif
#define SAVE_FOLDER "saves"
#define MAX_GENERATED_IDS 100000
void make_filename(int id, char filename[])
{
    sprintf(filename, SAVE_FOLDER "/game_%d.txt", id);
}
void get_timestamp(char timestamp[])
{
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    strftime(timestamp, TIME_SIZE,"%Y-%m-%d %H:%M:%S", t);
}
int generate_game_id(void)
{
 int initialized=0;
    if (!initialized)
    {
        srand((unsigned int)time(NULL));
        initialized = 1;
    }
int id;
    do
    {
        id = 1000 + rand() % MAX_GENERATED_IDS;
    } while (find_saved_game(id));
    return id;
}
int save_game(const GameState *game)
{
int moves = 0;
int countX = 0;
int countO = 0;
for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++){
            char cell = game->board[i][j];
            if (cell == 'X')
            {
                moves++;
                countX++;
            }
            else if (cell == 'O')
            {
                moves++;
                countO++;
            }
            else{
                return 0;
                }
         }
    }
 if (moves == 0) {
    printf("Cannot save an empty game. Make at least one move first.\n");
    return 0;
}
if (is_game_finished(game))
         {return 0;
        }
char filename[100];
make_filename(game->game_id, filename);
FILE *file = fopen(filename, "w");
char timestamp[TIME_SIZE];
get_timestamp(timestamp);
fprintf(file, "GAME_ID: %d\n", game->game_id);
fprintf(file, "TIMESTAMP: %s\n", timestamp);
fprintf(file, "MODE: %s\n", game->mode);
fprintf(file, "TURN: %d\n", game->turn);
fprintf(file, "PLAYER1_NAME: %s\n",game->player1_name);
fprintf(file, "PLAYER1_SCORE: %d\n",game->scorePlayer1);
fprintf(file, "PLAYER2_NAME: %s\n",game->player2_name);
fprintf(file, "PLAYER2_SCORE: %d\n",game->scorePlayer2);
fprintf(file, "BOARD:\n");
for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            char cell = game->board[i][j];
            if (cell == ' '){
                cell = '.'; }
            else
            {
                fprintf(file, "%c ", cell);
            }
        }
        fprintf(file, "\n");
    }
    printf("Game saved successfully!\n");
    printf("Game ID: %d\n", game->game_id);
    return 1;
}
int load_game(int game_id, GameState *game){
if (game == NULL){
        return 0;}
GameState wanted;
if (wanted.game_id != game_id)
    {
        printf("Error: Game ID mismatch.\n");
        return 0;
    }
    if (!validate_saved_game(game_id))
    {
        printf("Error: Saved game is corrupted.\n");
        return 0;
    }
    if (is_game_finished(&wanted))
    {
        printf("Error: This game has already finished.\n");
        return 0;
    }
    *game = wanted;
    printf("Game loaded successfully!\n");
    printf("Game ID: %d\n", game->game_id);
    return 1;
}
void list_saved_games(void){
    

