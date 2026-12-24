#ifndef input_h
#define input_h
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#define BOARD_ROWS 6
#define BOARD_COLS 7
//(enum) is keyword in c that defines a data type whose valid values are named constants
//we define it as typedef so we can call it in the main fuction easly : )
//why we don't initialize in enum?Bec. enum define valid value(integer)& we don't use';'
typedef enum {
    MODE_PVP = 1,
    MODE_PVC = 2
} GameMode;
//in enum if i put (NONE)=0 then(MOVE) will be 1 and (UNDO) will be 2 and so on...
//so we can use it in switch case :)
typedef enum {
    NONE = 0,
    MOVE,
    UNDO,
    REDO,
    RESTART,
    SAVE,
    QUIT,
    INVALID
} GameCommand;
typedef struct {
    int board[BOARD_ROWS][BOARD_COLS]; 
    int current_player;      
    GameMode mode;
    char player1_name[50];
    char player2_name[50];
} GameState;
void clear_input_buffer();
int read_input(char *buffer, int size);
int validate_input(const char *input, int min_val, int max_val, int *out_value);
int get_column_input(int cols);
int get_menu_choice(int min_choice, int max_choice);//The user selection will be accepted in the menus 
void get_player_name(char *buffer, int size, int player_num);
GameCommand get_game_command(int *out_column);//if he write number1-7 or write U R S Q .
#endif