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

void reset_board(char board[][col]){
    initialize_board(board);
}

void display_board(char board[][col]){
    const char *space = "                         ";

    printf("\n");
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
    printf("\n");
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

int check_diagonal(char board[][col], char piece){
  return check_diagonal_right(board, piece) >= 4 ||
         check_diagonal_left(board, piece) >= 4;
}

int check_winner(char board[][col], char piece){
  for (int r = 0; r < row; r++){
    if (check_horizontal(board, r, piece) >= 4)
      return 1;
  }
  for (int c = 0; c < col; c++){
    if (check_vertical(board, c, piece) >= 4)
      return 1;
  }
  return check_diagonal(board, piece);
}

int check_draw(char board[][col]){
  if (!is_board_full(board))
    return 0;
  return !check_winner(board, 'X') && !check_winner(board, 'O');
}

void display_game_over(const char *player1_name, const char *player2_name,
                       int score1, int score2, int winner){
  printf(bright_blue "\n========== MATCH RESULT ==========\n" COLOR_RESET);
  printf(blue "%s" COLOR_RESET ": %d | " blue "%s" COLOR_RESET ": %d\n",
         player1_name, score1, player2_name, score2);
  if (winner == 1)
    printf(bright_green "Winner: %s" COLOR_RESET "\n", player1_name);
  else if (winner == 2)
    printf(bright_green "Winner: %s" COLOR_RESET "\n", player2_name);
  else
    printf(bright_yellow "Outcome: Draw" COLOR_RESET "\n");
}
