#include "board.h"
#include "colors.h"
#include "game.h"
#include <stdio.h>
void initialize_board(char board[][col]){
    for (int i=0;i<row;i++){     //this intializes a 42 char array for our game
        for(int j=0;j<col;j++){
            board[i][j]=' ';

        }

    }
}
void display_board(const char board[][col]){
    const char *indent = "                   \t             ";

    for(int i=0;i<col;i++){
        if(i == 0){
            printf("%s", indent);
        }
        printf( coolcyan "  %d " reset ,i+1);     //prints from 1 to 7 for the col quantity
    }
    printf("\n");
    for (int i=0;i<row;i++){     //decorations
        printf("%s" softorange "+---+---+---+---+---+---+---+" reset "\n", indent);
        for(int j=0;j<col;j++){
            if(j == 0){
                printf("%s", indent);
            }
            printf(softorange "| " reset);
            printf(mint "%c " reset , board[i][j]);
            

        }
        printf( softorange "|");
        printf("\n" reset );
    }
    printf("%s" softorange "+---+---+---+---+---+---+---+" reset "\n", indent);
    
}