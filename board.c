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
    const char *space = "                   \t             ";

    for(int i=0;i<col;i++){
        if(i == 0){
            printf("%s", space);
        }
        printf( coolcyan "  %d " COLOR_RESET ,i+1);     //prints from 1 to 7 for the col quantity
    }
    printf("\n");
    for (int i=0;i<row;i++){     //decorations
        printf("%s" softorange "+---+---+---+---+---+---+---+" COLOR_RESET "\n", space);
        for(int j=0;j<col;j++){
            if(j == 0){
                printf("%s", space);
            }
            printf(softorange "| " COLOR_RESET);
            printf(mint "%c " COLOR_RESET , board[i][j]);
            

        }
        printf( softorange "|");
        printf("\n" COLOR_RESET );
    }
    printf("%s" softorange "+---+---+---+---+---+---+---+" COLOR_RESET "\n", space);
    
}

void reset_board(char board[][col]){
  for (int i = 0; i < row; i++){
    for (int j = 0; j < col; j++){
      board[i][j] = ' ';
    }
  }
}

int is_column_full(char board[][col], int column){
  if (column < 1 || column > col)
    return 1;
  column--;
  if (board[0][column] != ' ')
    return 1;

  return 0;
}

int get_available_row(char board[][col], int column){
  if (column < 1 || column > col) return -1;

  column--;

  for (int i = row - 1; i >= 0; i--) {
    if (board[i][column] == ' ')
      return i;
  }

  return -1;
}

int drop_piece(char board[][col], int column, char piece){
  if (piece != 'X' && piece != 'O') return 0;
  int available_row = get_available_row(board, column);
  if (available_row == -1) return 0;
  board[available_row][column - 1] = piece;

  return 1;
}

int is_board_full(char board[][col]){
  for (int j = 0; j < col; j++){
    if (board[0][j] == ' ') return 0;
  }

  return 1;
}

int check_horizontal(char board[][col], int target_row, char piece){
  if (target_row < 0 || target_row >= row) return 0;

  int count = 0;
  int max_count = 0;

  for (int j = 0; j < col; j++) {
    if (board[target_row][j] == piece) {
      count++;
      if (count > max_count) max_count = count;
    }
    else count = 0;
  }

  return max_count;
}

int check_vertical(char board[][col], int target_col, char piece){
  if (target_col < 0 || target_col >= col) return 0;

  int count = 0;
  int max_count = 0;

  for (int i = 0; i < row; i++) {
    if (board[i][target_col] == piece) {
      count++;
      if (count > max_count) max_count = count;
    }
    else count = 0;
  }

  return max_count;
}

int check_diagonal_right(char board[][col], char piece){
  int max_count = 0;

  for (int i = 0; i < row; i++) {
    for (int j = 0; j < col; j++){
      int count = 0;

      for (int k = 0; i + k < row && j + k < col; k++) {
        if (board[i + k][j + k] == piece) count++;
        else break;
      }
      if (count > max_count) max_count = count;
    }
  }

  return max_count;
}

int check_diagonal_left(char board[][col], char piece){
  int max_count = 0;

  for (int i = 0; i < row; i++) {
    for (int j = 0; j < col; j++){
      int count = 0;

      for (int k = 0; i - k >= 0 && j + k < col; k++) {
        if (board[i - k][j + k] == piece) count++;
        else break;
      }
      if (count > max_count) max_count = count;
    }
  }

  return max_count;
}

int calculate_score(const char board[6][7], char piece){
  int score = 0;

  // Horizontal
  for (int i = 0; i < row; i++){
    int count = 0;

    for (int j = 0; j < col; j++){
      if (board[i][j] == piece) count++;
      else {
        if (count == 4) score += 100;
        else if (count == 5) score += 150;
        else if (count == 6) score += 200;

        count = 0;
      }
    }

    if (count == 4) score += 100;
    else if (count == 5) score += 150;
    else if (count == 6) score += 200;
  }

  // Vertical
  for (int j = 0; j < col; j++){
    int count = 0;

    for (int i = 0; i < row; i++){
      if (board[i][j] == piece) count++;
      else {
        if (count == 4) score += 100;
        else if (count == 5) score += 150;
        else if (count == 6) score += 200;

        count = 0;
      }
    }

    if (count == 4) score += 100;
    else if (count == 5) score += 150;
    else if (count == 6) score += 200;
  }

  // Diagonal Right
  for (int i = 0; i < row; i++){
    for (int j = 0; j < col; j++){
      if (board[i][j] == piece &&
          (i == 0 || j == 0 || board[i - 1][j - 1] != piece)){

        int count = 0;

        for (int k = 0; i + k < row && j + k < col; k++){
          if (board[i + k][j + k] == piece) count++;
          else break;
        }

        if (count == 4) score += 100;
        else if (count == 5) score += 150;
        else if (count == 6) score += 200;
      }
    }
  }

  // Diagonal Left
  for (int i = 0; i < row; i++){
    for (int j = 0; j < col; j++){
      if (board[i][j] == piece &&
          (i == row - 1 || j == 0 || board[i + 1][j - 1] != piece)){

        int count = 0;

        for (int k = 0; i - k >= 0 && j + k < col; k++){
          if (board[i - k][j + k] == piece) count++;
          else break;
        }

        if (count == 4) score += 100;
        else if (count == 5) score += 150;
        else if (count == 6) score += 200;
      }
    }
  }

  return score;
}