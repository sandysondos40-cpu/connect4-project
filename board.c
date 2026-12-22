#include "board.h"
#include "colors.h"
#include <stdio.h>
void initialize_board(char board[][col]){
    for (int i=0;i<row;i++){     //this intializes a 42 char array for our game
        for(int j=0;j<col;j++){
            board[i][j]=' ';

        }

    }
}
void display_board(const char board[][col]){
    for(int i=0;i<col;i++){
        printf( coolcyan "  %d " reset ,i+1);     //prints from 1 to 7 for the col quantity
    }
    printf("\n");
    for (int i=0;i<row;i++){     //decorations
        printf(softorange "+---+---+---+---+---+---+---+" reset "\n");
        for(int j=0;j<col;j++){
            
            printf(softorange "| " reset);
            printf(mint "%c " reset , board[i][j]);
            

        }
        printf( softorange "|");
        printf("\n" reset );
    }
    printf(softorange "+---+---+---+---+---+---+---+" reset "\n");
    
}