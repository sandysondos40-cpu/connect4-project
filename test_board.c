
// This File For Hamodii To Test

#include <stdio.h>
#include "board.h"
#include "game.h"

int main()
{
    char board[row][col];

    initialize_board(board);

    printf("Before dropping:\n");
    display_board(board);

    drop_piece(board, 3, 'X');
    drop_piece(board, 3, 'O');
    drop_piece(board, 3, 'X');

    printf("\nAfter dropping:\n");
    display_board(board);

    printf("\nTesting full column:\n");

for (int i = 0; i < 4; i++)
{
    drop_piece(board, 3, 'O');
}

if (drop_piece(board, 3, 'X') == 0)
{
    printf("Column is full!\n");
}
else
{
    printf("Error: Piece was added!\n");
}


printf("\nTesting is_board_full:\n");

initialize_board(board);

if (is_board_full(board) == 0)
    printf("Board is not full.\n");

// Fill the whole board
for (int j = 1; j <= col; j++)
{
    for (int i = 0; i < row; i++)
    {
        drop_piece(board, j, 'X');
    }
}

if (is_board_full(board) == 1) printf("Board is full!\n");



reset_board(board);

printf("\nAfter reset:\n");
display_board(board);

if (is_board_full(board) == 0) printf("Board reset successful!\n");



reset_board(board);

drop_piece(board, 1, 'X');
drop_piece(board, 2, 'X');
drop_piece(board, 3, 'O');
drop_piece(board, 4, 'X');
drop_piece(board, 5, 'X');
drop_piece(board, 6, 'X');

display_board(board);

printf("Horizontal X: %d\n",check_horizontal(board, 5, 'X'));


reset_board(board);

drop_piece(board, 1, 'X');
drop_piece(board, 1, 'X');
drop_piece(board, 1, 'X');
drop_piece(board, 1, 'X');

display_board(board);

printf("Vertical X: %d\n",check_vertical(board, 0, 'X'));


reset_board(board);

drop_piece(board, 4, 'X');

drop_piece(board, 3, 'O');
drop_piece(board, 3, 'X');

drop_piece(board, 2, 'O');
drop_piece(board, 2, 'O');
drop_piece(board, 2, 'X');

drop_piece(board, 1, 'O');
drop_piece(board, 1, 'O');
drop_piece(board, 1, 'O');
drop_piece(board, 1, 'X');

display_board(board);

printf("Diagonal Right X: %d\n",check_diagonal_right(board, 'X'));


reset_board(board);

drop_piece(board, 1, 'X');

drop_piece(board, 2, 'O');
drop_piece(board, 2, 'X');

drop_piece(board, 3, 'O');
drop_piece(board, 3, 'O');
drop_piece(board, 3, 'X');

drop_piece(board, 4, 'O');
drop_piece(board, 4, 'O');
drop_piece(board, 4, 'O');
drop_piece(board, 4, 'X');

display_board(board);

printf("Diagonal Left X: %d\n",check_diagonal_left(board, 'X'));

    return 0;
}