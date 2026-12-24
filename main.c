#include <stdio.h>
#include "board.h"
#include "colors.h"
#include "game.h"
#include "input.h"
#include <string.h>
int menu(){ //this makes a menu interface with 6 options for the user and returns user's option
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
int choice;
scanf("%d",&choice);
while (choice>6||choice<1){   //takes a selection from the user
printf( blue "sorry " green bold "%d" blue " is not a valid option please try again" reset "\n\n",choice);
scanf("%d",&choice);
}
clear_input_buffer(); 
return choice;
}
void rules() { //this prints the rules and fullfills how to play option
    int enter;
    printf(bold softorange "\n\t\t\t\t==========================================\n" reset);
    printf(bold coolcyan   "\t\t\t\t       HOW TO PLAY & SCORING RULES        \n" reset);
    printf(bold softorange "\t\t\t\t==========================================\n\n" reset);

    printf(bold yellow "HOW TO PLAY:\n" reset);
    printf(" - Players take turns dropping discs into columns 1 to 7.\n");
    printf(" - Discs fall to the lowest empty slot in that column.\n");
    printf(" - Player 1 plays as " bold mint "X" reset " | Player 2 (or computer) plays as " bold magenta "O" reset ".\n");
    printf(" - First to connect 4 in a row (horizontal, vertical,\n");
    printf("   or diagonal) wins the match.\n");
    printf(" - If the board fills up with no winner, it's a draw.\n\n");
    printf(bold yellow "SCORING SYSTEM:\n" reset);
    printf(" - " bold mint "Win" reset "  : +3 points (added to your leaderboard stats)\n");
    printf(" - " bold yellow "Draw" reset " : +1 point each\n");
    printf(" - " bold red "Loss" reset " : +0 points\n");
    printf(" - Matches are saved to your history after each game.\n\n");
    printf(bold softorange "------------------------------------------\n" reset);
    printf("Press Enter to return to the main menu...");
    getchar();
    while ((enter=getchar()) != '\n' && enter != EOF) {
            //this keeps running until user hits enter (\n)
}    
}
int main() {
    int choice;

    while (1) {
        choice = menu();
        if (choice == 1) {
            char p1_name[50];
            char p2_name[50];
           get_player_name(p1_name, sizeof(p1_name), 1);
           get_player_name(p2_name, sizeof(p2_name), 2);
            break;
        }
        if (choice == 2) {
           char p1_name[50];
           get_player_name(p1_name, sizeof(p1_name), 1);
            break;
        }
        if (choice == 3) {
            // Load saved game
            break;
        }
        if (choice == 4) {
            // Leaderboard & history
            continue;
        }
        if (choice == 5) {
            rules();
            continue;
        }
        if (choice == 6) {
            return 0;
        }
    }
    char board[row][col];
    initialize_board(board);
    display_board(board);
    return 0;
}