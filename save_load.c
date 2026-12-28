#include "save_load.h"
#include "board.h"
#include "colors.h"
#include "modes.h"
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
static void make_filename(int id, char filename[]);
static int read_line(FILE *fs, char *buffer, size_t size);
static int read_field(FILE *fs, const char *label, char *value, size_t size);
static int parse_integer(const char *text, int *value);

static int read_line(FILE *fs, char *buffer, size_t size)
{
    if (fs == NULL || buffer == NULL || size == 0)
        return 0;
    if (fgets(buffer, (int)size, fs) == NULL)
        return 0;
    buffer[strcspn(buffer, "\r\n")] = '\0';
    return 1;
}

static int read_field(FILE *fs, const char *label, char *value, size_t size)
{
    char line[256];
    size_t label_length;

    if (!read_line(fs, line, sizeof(line)))
        return 0;
    label_length = strlen(label);
    if (strncmp(line, label, label_length) != 0)
        return 0;

    const char *field_value = line + label_length;
    while (*field_value == ' ' || *field_value == '\t')
        field_value++;
    snprintf(value, size, "%s", field_value);
    return 1;
}

static int parse_integer(const char *text, int *value)
{
    char *end;
    long parsed;

    if (text == NULL || value == NULL)
        return 0;
    parsed = strtol(text, &end, 10);
    if (end == text)
        return 0;
    while (*end == ' ' || *end == '\t')
        end++;
    if (*end != '\0')
        return 0;
    *value = (int)parsed;
    return 1;
}

static int read_saved_file(int id, GameState *game)
{
    char saved_games[100];
    char value[256];
    char line[256];
    make_filename(id, saved_games);
    FILE *fs = fopen(saved_games, "r");
    if (fs == NULL)
        return 0;
    // Read Game ID
    memset(game, 0, sizeof(GameState));
    if (!read_field(fs, "GAME_ID:", value,
                    sizeof(value)) ||
        !parse_integer(value, &game->game_id))
    {
      
        fclose(fs);
        return 0;
    }
    // Read timestamp
    if (!read_field(fs, "TIMESTAMP:", game->timestamp,
                    sizeof(game->timestamp)))
    {
        fclose(fs);
        return 0;
    }
    // Read game mode
    if (!read_field(fs, "MODE:", game->mode,
                    sizeof(game->mode)))
    {
        fclose(fs);
        return 0;
    }
    // Read turn
    if (!read_field(fs, "TURN:", value, sizeof(value)) ||
        !parse_integer(value, &game->turn))
    {
        fclose(fs);
        return 0;
    }
    // Read player 1 name
    if (!read_field(fs, "PLAYER1_NAME:",
                    game->player1_name,
                    sizeof(game->player1_name)))
    {
        fclose(fs);
        return 0;
    }
    // Read player 1 score
    if (!read_field(fs, "PLAYER1_SCORE:",
                    value, sizeof(value)) ||
        !parse_integer(value, &game->scorePlayer1))
    {
        fclose(fs);
        return 0;
    }
    // Read player 2 name
    if (!read_field(fs, "PLAYER2_NAME:",
                    game->player2_name,
                    sizeof(game->player2_name)))
    {
        fclose(fs);
        return 0;
    }
    // Read player 2 score
    if (!read_field(fs, "PLAYER2_SCORE:",
                    value, sizeof(value)) ||
        !parse_integer(value, &game->scorePlayer2))
    {
        fclose(fs);
        return 0;
    }
    // Read BOARD label
    if (!read_line(fs, line, sizeof(line)) ||
        strcmp(line, "BOARD:") != 0)
    {
        fclose(fs);
        return 0;
    }
    // Read the 6 rows of the board
    for (int i = 0; i < ROWS; i++)
    {
        if (!read_line(fs, line, sizeof(line)))
        {
            fclose(fs);
            return 0;
        }
        char *token = strtok(line, " \t");
        for (int j = 0; j < COLS; j++)
        {
            if (token == NULL || strlen(token) != 1)
            {
                fclose(fs);
                return 0;
            }

            if (token[0] != '.' &&
                token[0] != 'X' &&
                token[0] != 'O')
            {
                fclose(fs);
                return 0;
            }

            game->board[i][j] =
                (token[0] == '.') ? ' ' : token[0];

            token = strtok(NULL, " \t");
        }

        if (token != NULL)
        {
            fclose(fs);
            return 0;
        }
    }

    int countX = 0;
    int countO = 0;

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (game->board[i][j] == 'X')
                countX++;
            else if (game->board[i][j] == 'O')
                countO++;
        }
    }

    game->moveCount = countX + countO;
    game->currentPlayer = game->turn;

    fclose(fs);

    return 1;
}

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
        id = 1000 + rand() % 999000;
    } while (find_saved_game(id));
    return id;
}
int save_game(const GameState *game) // Function to save the game state to a file
{
    if (game == NULL)
        return 0;
    int moves = 0;
    for (int i = 0; i < ROWS && moves == 0; i++)
        for (int j = 0; j < COLS; j++)
            if (game->board[i][j] == 'X' || game->board[i][j] == 'O')
                moves++;
    if (moves == 0) {
        printf(bright_yellow "Cannot save an empty game. Make at least one move first." COLOR_RESET "\n");
        return 0;
    }
    int saved = save_game_silently(game);
    if (saved) {
        printf(bright_green "Game saved successfully!" COLOR_RESET "\n");
        printf(cyan "Game ID: %d" COLOR_RESET "\n", game->game_id);
    }
    return saved;
}

int save_game_silently(const GameState *game)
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
            else if (cell != ' '){
                return 0; // Invalid character found on the board
                }
         }
    }
 if (moves == 0) {
    return 0;
}
char saved_games[100];
make_filename(game->game_id, saved_games);
FILE *fs = fopen(saved_games, "w");
if (fs  == NULL)
    {
        #ifdef _WIN32
        CreateDirectoryA(SAVE_FOLDER, NULL);
        fs = fopen(saved_games, "w");
        #endif
    }
if (fs == NULL)
    {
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
            fprintf(fs, "%c ", cell);
            
        }
        fprintf(fs, "\n");
    }
    fclose(fs);
    return 1;
}
int load_game(int game_id, GameState *game) // Function to load a saved game state from a file
{
    if (game == NULL) {
        return 0;
    }
    if (!find_saved_game(game_id)) {
        printf(bright_red "Error: Saved game ID %d was not found." COLOR_RESET "\n", game_id);
        return 0;
    }
    if (!validate_saved_game(game_id)) {
        printf(bright_red "Error: Saved game is corrupted." COLOR_RESET "\n");
        return 0;
    }

    GameState wanted;
    if (!read_saved_file(game_id, &wanted)) {
        printf(bright_red "Error: Could not read saved game." COLOR_RESET "\n");
        return 0;
    }
    if (wanted.game_id != game_id) {
        printf(bright_red "Error: Game ID mismatch." COLOR_RESET "\n");
        return 0;
    }
    if (is_game_finished(&wanted)) {
        printf(bright_yellow "Error: This game has already finished." COLOR_RESET "\n");
        return 0;
    }

    *game = wanted;
    printf(bright_green "Game loaded successfully!" COLOR_RESET "\n");
    printf(cyan "Game ID: %d" COLOR_RESET "\n", game->game_id);
    return 1;
}

int preview_finished_saved_game(int game_id)
{
    if (game_id < 1000 || game_id > MAX_GENERATED_IDS ||
        !find_saved_game(game_id))
        return 0;

    if (!validate_saved_game(game_id))
        return 0;

    GameState finished;
    if (!read_saved_file(game_id, &finished) ||
        finished.game_id != game_id ||
        !is_game_finished(&finished))
        return 0;

    display_finished_game_screen(finished.mode, finished.game_id,
                                 finished.player1_name,
                                 finished.player2_name,
                                 finished.scorePlayer1,
                                 finished.scorePlayer2,
                                 finished.board);
    printf(bright_yellow "\nError: This game has already finished." COLOR_RESET "\n");
    printf(bright_cyan "Press Enter to return to the main menu..." COLOR_RESET);

    for (;;) {
        int ch = getchar();
        if (ch == '\n' || ch == EOF)
            break;
    }
    return 1;
}

int list_saved_games(void)
{
int found = 0;
#ifdef _WIN32
 WIN32_FIND_DATAA explorer;
 HANDLE target =FindFirstFileA("saves\\game_*.txt", &explorer);
 if (target == INVALID_HANDLE_VALUE)
    {
        printf(bright_yellow "No saved games found!" COLOR_RESET "\n");
        return 0;
    }
do
{
    int id = 0;
    GameState listed_game;
    if (sscanf(explorer.cFileName, "game_%d.txt", &id) == 1 &&
        validate_saved_game(id) &&
        read_saved_file(id, &listed_game)) {
        if (!is_game_finished(&listed_game)) {
            printf(cyan "Saved Game ID: %d" COLOR_RESET "\n", id);
        } else {
            printf(cyan "Saved Game ID: %d" COLOR_RESET " " bright_yellow "(Finished)" COLOR_RESET "\n", id);
        }
        found++;
    }
} while (FindNextFileA(target, &explorer));
FindClose(target);
#endif
if (found == 0){
    printf(bright_yellow "No saved games found!" COLOR_RESET "\n");}
return found;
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
    return 0;
}
fclose(fs);

return 1;
}
int validate_saved_game(int game_id) // Function to validate the integrity of a saved game file
{
 if (game_id < 1000 || game_id > MAX_GENERATED_IDS)
        return 0;

GameState match ;
 if (!read_saved_file(game_id, &match))
        return 0;
if (match.game_id != game_id)
        return 0;

if (strcmp(match.mode, "PvP") != 0 &&strcmp(match.mode, "PvC") != 0)
        return 0;

if (match.turn != 1 && match.turn != 2)
        return 0;

if (match.scorePlayer1 < 0 ||match.scorePlayer2 < 0)
        return 0;

if (match.player1_name[0] == '\0' ||match.player2_name[0] == '\0')
        return 0;
if (strcmp(match.timestamp, "Unknown") == 0 || match.timestamp[0] == '\0')
        return 0;

int countX = 0;
int countO = 0;
for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            if (match.board[i][j] == 'X')
                countX++;

            else if (match.board[i][j] == 'O')
                countO++;

            else if (match.board[i][j] != ' ')
                return 0;
        }
    }

if (countX + countO == 0) // Check if the board is empty
        return 0;

if (match.turn == 1 && countX != countO) // Check turn and number of moves
        return 0;

 if (match.turn == 2 && countX != countO + 1)
        return 0;

for (int j = 0; j < COLS; j++) // Check gravity
    {
        int space = 0;

        for (int i = ROWS - 1; i >= 0; i--)
        {
            if (match.board[i][j] == ' ')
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
        printf(bright_green "Saved game deleted successfully." COLOR_RESET "\n");
        return 1;
    }
printf(bright_red "Error deleting saved game." COLOR_RESET "\n");

    return 0;
}

int is_game_finished(const GameState *game)
{
    if (game == NULL)
        return 0;
    char board[row][col];
    memcpy(board, game->board, sizeof(board));
    return is_board_full(board);
}