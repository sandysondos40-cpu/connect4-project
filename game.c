#include <stdio.h>
#include "colors.h"
#include "game.h"
#include "input.h"
#include <windows.h>
#include <string.h>
#include "stats.h"
int main_menu(void){ //this makes a menu interface with 6 options for the user 
printf(bold red "\t\t\t  ==================================================\n");
printf( bold red "\t\t\t\t   CONNECT 4 - TOURNAMENT EDITION" COLOR_RESET "\n");
printf(bold red "\t\t\t  ==================================================\n");
printf( yellow bold "\t\t\t\t\t  ---MAIN MENU---" COLOR_RESET "\n\n");
printf(magenta"[1]" COLOR_RESET "New Game: Player 1 vs. Player 2 (PvP)\n");
printf(magenta"[2]" COLOR_RESET "New Game: Player 1 vs. Computer (PvC)\n");
printf(magenta"[3]" COLOR_RESET "Load Saved Game\n" );
printf(magenta"[4]" COLOR_RESET "Leaderboard & Match History Queries\n"); 
printf(magenta"[5]" COLOR_RESET "How to Play & Scoring Rules\n");
printf(magenta"[6]" COLOR_RESET "Exit Game\n");
int choice=get_menu_choice(1,6); 
return choice;
}
void rules() { //this prints the rules and fullfills how to play option
    printf(bold softorange "\n\t\t\t\t==========================================\n" COLOR_RESET);
    printf(bold coolcyan   "\t\t\t\t       HOW TO PLAY & SCORING RULES        \n" COLOR_RESET);
    printf(bold softorange "\t\t\t\t==========================================\n\n" COLOR_RESET);

    printf(bold yellow "HOW TO PLAY:\n" COLOR_RESET);
    printf(" - Players take turns dropping discs into columns 1 to 7.\n");
    printf(" - Discs fall to the lowest empty slot in that column.\n");
    printf(" - Player 1 plays as " bold mint "X" COLOR_RESET " | Player 2 (or computer) plays as " bold magenta "O" COLOR_RESET ".\n");
    printf(" - First to connect 4 in a row (horizontal, vertical,\n");
    printf("   or diagonal) wins the match.\n");
    printf(" - If the board fills up with no winner, it's a draw.\n\n");
    printf(bold yellow "SCORING SYSTEM:\n" COLOR_RESET);
    printf(" - " bold mint "Win" COLOR_RESET "  : +3 points (added to your leaderboard stats)\n");
    printf(" - " bold yellow "Draw" COLOR_RESET " : +1 point each\n");
    printf(" - " bold red "Loss" COLOR_RESET " : +0 points\n");
    printf(" - Matches are saved to your history after each game.\n\n");
    printf(bold softorange "------------------------------------------\n" COLOR_RESET);
    printf("Press Enter to return to the main menu...");
    clear_input_buffer();    
}
void exit_program()
{
    char *dots[] = {"", ".", "..", "...","....",".....","......",".......","........","........."};
    printf(yellow"thank you for playing our game :)"COLOR_RESET"\n");
    for (int i = 0; i < 10; i++)
    {
        printf( red bold "\rClosing%s" COLOR_RESET , dots[i]);
        Sleep(500);
    }
    printf("\n");
    exit(0);
}
void initialize_game(int option, Player *player1, Player *player2){
    if (player1 == NULL || (option == 1 && player2 == NULL)) {
        return;
    }

    if (option == 1) {
        initialize_player(player1);
        initialize_player(player2);
    } else if (option == 2) {
        initialize_player(player1);
        memset(player2, 0, sizeof(*player2));
        snprintf(player2->name, sizeof(player2->name), "Computer");
    }
}