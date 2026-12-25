#include <stdio.h>
#include "board.h"
#include "stats.h"

int main(){
  char board[row][col];

  // Test 1: Horizontal - 4 pieces
  initialize_board(board);

  for (int j = 0; j < 4; j++){
    board[5][j] = 'X';
  }

  printf("Test 1 - Expected: 100, Actual: %d\n",
         calculate_score(board, 'X'));

  // Test 2: Vertical - 5 pieces
  initialize_board(board);

  for (int i = 1; i < 6; i++){
    board[i][0] = 'X';
  }

  printf("Test 2 - Expected: 150, Actual: %d\n",
         calculate_score(board, 'X'));

  // Test 3: Diagonal Right - 6 pieces
  initialize_board(board);

  for (int i = 0; i < 6; i++){
    board[i][i] = 'X';
  }

  printf("Test 3 - Expected: 200, Actual: %d\n",
         calculate_score(board, 'X'));

  // Test 4: Two separate sequences
  initialize_board(board);

  for (int j = 0; j < 4; j++){
    board[5][j] = 'X';
  }

  for (int i = 1; i < 5; i++){
    board[i][6] = 'X';
  }

  printf("Test 4 - Expected: 200, Actual: %d\n",
         calculate_score(board, 'X'));


           // Test 5: Diagonal Left - 4 pieces
  initialize_board(board);

  for (int i = 0; i < 4; i++){
    board[5 - i][i] = 'X';
  }

  printf("Test 5 - Expected: 100, Actual: %d\n",
         calculate_score(board, 'X'));

  // Test 6: Diagonal Right and Diagonal Left crossing
  initialize_board(board);

  for (int i = 0; i < 4; i++){
    board[i][i] = 'X';
    board[i][6 - i] = 'X';
  }

  printf("Test 6 - Expected: 200, Actual: %d\n",
         calculate_score(board, 'X'));

  // Test 7: Horizontal - 5 pieces
  initialize_board(board);

  for (int j = 0; j < 5; j++){
    board[5][j] = 'X';
  }

  printf("Test 7 - Expected: 150, Actual: %d\n",
         calculate_score(board, 'X'));


  // Test 8: Horizontal - 6 pieces
  initialize_board(board);

  for (int j = 0; j < 6; j++){
    board[5][j] = 'X';
  }

  printf("Test 8 - Expected: 200, Actual: %d\n",
         calculate_score(board, 'X'));

  return 0;
}