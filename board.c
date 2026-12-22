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
        printf("  %d ",i+1);     //prints from 1 to 7 for the col quantity
    }
    printf("\n");
    for (int i=0;i<row;i++){     //decorations
        printf(red "+---+---+---+---+---+---+---+" reset "\n");
        for(int j=0;j<col;j++){
            
            printf("| %c ",board[i][j]);
            

        }
        printf("|");
        printf("\n");
    }
    printf(red "+---+---+---+---+---+---+---+" reset "\n");
    
}