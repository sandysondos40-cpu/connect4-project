#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "history.h"
#include "board.h"

static int undoCheck = -1;
static int redoCheck = -1;
static GameState undoStack[max_history];
static GameState redoStack[max_history];
static void push_undo(GameState *Game){
    if (undoCheck == max_history - 1){
        memmove(&undoStack[0],  &undoStack[1], sizeof(GameState) * (max_history - 1));
        undoCheck--;}
    undoCheck++;
    undoStack[undoCheck] = *Game;}

int is_undo_available(void){
    if (undoCheck > 0)
        return 1;
    else
        return 0;}

int is_redo_available(void){
     if (redoCheck >= 0)
        return 1;
    else
        return 0;}

void clear_redo_history(void){
    redoCheck = -1;}

void save_move_history(GameState *Game){
    if (Game == NULL)  return;
    push_undo(Game);
    clear_redo_history();}

void save_mode_history(char board[row][col]){
    if (undoCheck < 0)
        return;
    GameState newState = undoStack[undoCheck];
    memcpy(newState.board,
           board,
           sizeof(newState.board));
    push_undo(&newState);
    clear_redo_history();}

void undo_move(GameState *Game){
    if (Game == NULL || !is_undo_available())    return;
    if (redoCheck == max_history - 1)            return;
    redoCheck++;
    redoStack[redoCheck] = *Game;
    undoCheck--;
    *Game = undoStack[undoCheck];}

void redo_move(GameState *Game){
    if (Game == NULL || !is_redo_available())    return;
    if (undoCheck == max_history - 1)            return;
    undoCheck++;
    undoStack[undoCheck] = redoStack[redoCheck];
    *Game = redoStack[redoCheck];
    redoCheck--;}

void restart_game(GameState *Game){
    if (Game == NULL) return;
    reset_board(Game->board);
    Game->currentPlayer = 1;
    Game->player1Score = 0;
    Game->player2Score = 0;
    Game->moveCount = 0;
    Game->gameOver = 0;
    Game->winner = 0;
    undoCheck = -1;
    redoCheck = -1;
    save_move_history(Game);}
