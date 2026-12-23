#include <stdio.h>
#include "board.h"
#include "colors.h"
#include "game.h"
void menu(){ //this makes a menu interface with 6 options for the user
int n;
printf(bold red "\t\t\t  ==================================================\n");
printf( bold red "\t\t\t\t   CONNECT 4 - TOURNAMENT EDITION" reset "\n");
printf(bold red "\t\t\t  ==================================================\n");
printf( yellow bold "\t\t\t\t\t  ---MAIN MENU---" reset "\n\n");
printf(magenta"[1]" reset "New Game: Player 1 vs. Player 2 (PvP)\n");
printf(magenta"[2]" reset "New Game: Player 1 vs. Computer (PvC)\n");
printf(magenta"[3]" reset"Load Saved Game\n" );
printf(magenta"[4]" reset "Leaderboard & Match History Queries\n"); 
printf(magenta"[5]" reset "How to Play & Scoring Rules\n");
printf(magenta"[6]" reset "Exit Game\n");
printf(blue "please select an option [1-6]:" reset "\n");
scanf("%d",&n);
while (n>6||n<1){
printf( blue "sorry " green bold "%d" blue " is not a valid option please try again" reset "\n\n",n);
scanf("%d",&n);
}
}
int main(){
menu();




char board[row][col]; //making a board
initialize_board(board); //initializing it to space char
display_board(board); //displaying the decorated board 
return 0;
}