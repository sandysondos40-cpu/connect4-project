#ifndef game
#define game
#include <stdlib.h>
#include "stats.h"
#define row 6
#define col 7
void rules();
int main_menu();
void exit_program(void);
void initialize_game(int option, Player *player1, Player *player2);
#endif