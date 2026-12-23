#ifndef SAVE_LOAD_H
#define SAVE_LOAD_H
#define ROWS 6
#define COLS 7
#define NAME_SIZE 80
#define TIME_SIZE 30

typedef struct
{
    int game_id;
    char timestamp[TIME_SIZE];
    char mode[5]; 
    char player1_name[NAME_SIZE];
    char player2_name[NAME_SIZE];
    int scorePlayer1;
    int scorePlayer2;
    int turn;     
    char board[ROWS][COLS];

} GameState;

int generate_game_id(void);
int save_game(const GameState *game);
int load_game(int game_id, GameState *game);
void list_saved_games(void);
int find_saved_game(int game_id);
int validate_saved_game(int game_id);
int delete_saved_game(int game_id);
int is_game_finished(const GameState *game);
#endif