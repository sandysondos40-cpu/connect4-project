#ifndef INPUT_H
#define INPUT_H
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
    NONE = 0,
    MOVE,
    UNDO,
    REDO,
    RESTART,
    SAVE,
    QUIT,
    INVALID
} GameCommand;
// 1. Receives input from the keyboard 
int read_input(char *buffer, int size);
// 2. Checks whether input is valid 
int validate_input(const char *input, int min_val, int max_val, int *out_value);
// 3. Receives the player's selected column 
int get_column_input(int cols);
// 4. Receives a menu selection 
int get_menu_choice(int min_choice, int max_choice);
// 5. Receives a player's name 
void get_player_name(char *buffer, int size, int player_num);
// 6. Identifies commands such as Undo, Redo, and Restart 
GameCommand get_game_command(int *out_column);
// 7. Handles leftover input when necessary 
void clear_input_buffer(void);
#endif