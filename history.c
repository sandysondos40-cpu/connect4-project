#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "history.h"

static int undoCheck = -1;
static int redoCheck = -1;

static GameState undoStack(max_history);
static GameState redoStack(max_history);


int is_undo_available(){
if(undoCheck >= 0) return 1;
else               return 0;}

int is_redo_available(){
if(redoCheck >= 0) return 1;
else               return 0;}

void clear_redo_history(){
    int redoCheck = -1;
}

void save_mode_history(){
if(undoCheck < max_history - 1) undoCheck++;
memcpy(undoStack[undoCheck].board,board,sizeof(undoStack[undoCheck].board));

}
