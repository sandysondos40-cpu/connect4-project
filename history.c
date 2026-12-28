#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "history.h"
#include "board.h"

static int undoCheck = -1;
static int redoCheck = -1;
static GameState undoStack[max_history];
static GameState redoStack[max_history];
static int redoOwner[max_history];
static int lastUndoPlayer;
static int lastRedoPlayer;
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

int get_last_undo_player(void){
    return lastUndoPlayer;
}

int get_last_redo_player(void){
    return lastRedoPlayer;
}

int is_redo_available_for_player(int player){
    if (player != 1 && player != 2)
        return 0;
    return redoCheck >= 0 &&
           redoOwner[redoCheck] == player;
}

void clear_redo_history(void){
    redoCheck = -1;}

void save_move_history(GameState *Game){
    if (Game == NULL)  return;
    push_undo(Game);
    clear_redo_history();}

void undo_move(GameState *Game){
    if (Game == NULL || !is_undo_available())    return;
    if (redoCheck == max_history - 1)            return;
    int undone_player = undoStack[undoCheck].currentPlayer;
    if (undone_player != 1 && undone_player != 2)
        undone_player = Game->turn;
    lastUndoPlayer = undone_player;
    redoCheck++;
    redoStack[redoCheck] = *Game;
    redoOwner[redoCheck] = undone_player;
    undoCheck--;
    *Game = undoStack[undoCheck];}

void redo_move(GameState *Game){
    if (Game == NULL || !is_redo_available())    return;
    if (undoCheck == max_history - 1)            return;
    lastRedoPlayer = redoOwner[redoCheck];
    undoCheck++;
    undoStack[undoCheck] = redoStack[redoCheck];
    *Game = redoStack[redoCheck];
    Game->turn = lastRedoPlayer == 1 ? 2 : 1;
    Game->currentPlayer = Game->turn;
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
