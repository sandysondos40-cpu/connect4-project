#include "save_load.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#ifdef _WIN32
#include <windows.h>    // For Windows-specific functions 
#endif
#define SAVE_FOLDER "saves"
#define MAX_GENERATED_IDS 999999
static void make_filename(int id, char filename[])  // Function to create a filename for a saved game
{
    sprintf(filename, SAVE_FOLDER "/game_%d.txt", id);
}
static void get_timestamp(char timestamp[])  // Function to get the current timestamp
{
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    strftime(timestamp, TIME_SIZE,"%Y-%m-%d %H:%M:%S", t);
}
int generate_game_id(void) // Function to generate a unique game ID randomly
{
 static int initialized;
    if (!initialized)
    {
        srand((unsigned int)time(NULL)); // Initialize the random number generator with the current time
        initialized = 1;
    }
int id;
    do
    {
        id = 1000 + rand() % MAX_GENERATED_IDS;
    } while (find_saved_game(id));
    return id;
}
int save_game(const GameState *game) // Function to save the game state to a file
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
char saved_games[100];
make_filename(game->game_id, saved_games);
FILE *fs = fopen(saved_games, "w");
if (fs  == NULL)
    {
       error("saved_games");
        return 0;
    }
char timestamp[TIME_SIZE];
get_timestamp(timestamp);
fprintf(fs, "GAME_ID: %d\n", game->game_id);
fprintf(fs, "TIMESTAMP: %s\n", timestamp);
fprintf(fs, "MODE: %s\n", game->mode);
fprintf(fs, "TURN: %d\n", game->turn);
fprintf(fs, "PLAYER1_NAME: %s\n",game->player1_name);
fprintf(fs, "PLAYER1_SCORE: %d\n",game->scorePlayer1);
fprintf(fs, "PLAYER2_NAME: %s\n",game->player2_name);
fprintf(fs, "PLAYER2_SCORE: %d\n",game->scorePlayer2);
fprintf(fs, "BOARD:\n");
for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            char cell = game->board[i][j];
            if (cell == ' '){
                cell = '.'; }
            else
            {
                fprintf(fs, "%c ", cell);
            }
        }
        fprintf(fs, "\n");
    }
    printf("Game saved successfully!\n");
    printf("Game ID: %d\n", game->game_id);
    return 1;
}
int load_game(int game_id, GameState *game) // Function to load a saved game state from a file
{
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
void list_saved_games(void)
{
int found = 0;
#ifdef _WIN32
 WIN32_FIND_DATAA explorer;
 HANDLE target =FindFirstFileA("saves\\game_*.txt", &explorer);
 if (target == INVALID_HANDLE_VALUE)
    {
        printf("No saved games found!\n");
        return;
    }
do
{
    printf("%s\n", explorer.cFileName);
    found = 1;        
} while (FindNextFileA(target, &explorer));
FindClose(target);
#endif
if (!found){
    printf("No saved games found!\n");}
}
int find_saved_game(int game_id) // Function to check if a saved game exists
{
    if (game_id < 1000 || game_id > MAX_GENERATED_IDS){
        return 0;
    }
char saved_games[100];
make_filename(game_id, saved_games);
FILE *fs = fopen(saved_games, "r");
if (fs == NULL)
{
    error("saved_games");       
    return 0;
}
fclose(fs);

return 1;
}
int validate_saved_game(int game_id) // Function to validate the integrity of a saved game file
{
 if (game_id < 1000 || game_id > MAX_GENERATED_IDS)
        return 0;

GameState game;
if (game.game_id != game_id)
        return 0;

if (strcmp(game.mode, "PvP") != 0 &&strcmp(game.mode, "PvC") != 0)
        return 0;

if (game.turn != 1 && game.turn != 2)
        return 0;

if (game.scorePlayer1 < 0 ||game.scorePlayer2 < 0)
        return 0;

if (game.player1_name[0] == '\0' ||game.player2_name[0] == '\0')
        return 0;
if (strcmp(game.timestamp, "Unknown") == 0 || game.timestamp[0] == '\0')
        return 0;

int countX = 0;
int countO = 0;
for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            if (game.board[i][j] == 'X')
                countX++;

            else if (game.board[i][j] == 'O')
                countO++;

            else if (game.board[i][j] != ' ')
                return 0;
        }
    }

if (countX + countO == 0) // Check if the board is empty
        return 0;

if (game.turn == 1 && countX != countO) // Check turn and number of moves
        return 0;

 if (game.turn == 2 && countX != countO + 1)
        return 0;

for (int j = 0; j < COLS; j++) // Check gravity
    {
        int space = 0;

        for (int i = ROWS - 1; i >= 0; i--)
        {
            if (game.board[i][j] == ' ')
                space  = 1;

            else if (space)
                return 0;
        }
    }

    return 1;
}
int delete_saved_game(int game_id)
{
if (!validate_saved_game(game_id))
        {return 0;}

char saved_games[100];
make_filename(game_id, saved_games);
if (remove(saved_games) == 0)
    {
        printf("Saved game deleted successfully.\n");
        return 1;
    }
printf("Error deleting saved game.\n");

    return 0;
}

int is_game_finished(const GameState *game)
{int count= 0;
if (game == NULL)
    {
        return 0;
    }
for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            if (game->board[i][j] == 'X' || game->board[i][j] == 'O')
                count++;
        }
    }
if(count == ROWS * COLS)
    {
        return 1; // Game is finished (board is full)
    }
return 0;
}

    

