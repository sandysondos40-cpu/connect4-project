#include "board.h"
void intialize_board(char board[row][col]){
    for (int i=0;i<row;i++){
        for(int j=0;j<col;j++){
            board[i][j]=' ';

        }

    }
}
#include <stdio.h>

void display_board(char board[6][7])
{
    printf("  1   2   3   4   5   6   7\n");

    for (int i = 0; i < 6; i++)
    {
        printf("|");

        for (int j = 0; j < 7; j++)
        {
            printf(" %c |", board[i][j]);
        }

        printf("\n");
    }
}