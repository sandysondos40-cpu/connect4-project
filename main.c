#include <stdio.h>
#include "board.h"
#include "colors.h"
int main(){
char name[30];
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
printf(magenta"[6]" reset "Exit Game\n");                       //the main menu interface
printf(blue "please select an option [1-6]:" reset "\n");
scanf("%d",&n);
while (n>6||n<1){
printf("%d is not a valid option please try again\n",n);
scanf("%d",&n);
}




char board[row][col]; //making a board
initialize_board(board); //initializing it to space char
display_board(board); //displaying the decorated board 
return 0;
}