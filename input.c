#include "input.h"
#include "colors.h"
// 1. Receives input from the keyboard */
int read_input(char *buffer, int size) {
    if (!buffer || size <= 0) return 0;
    if (!fgets(buffer, size, stdin)) {
        return 0;
    }
    int len = (int)strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
    } else {
        clear_input_buffer();
    }
    return 1;
}
// 2. Checks whether input is valid 
int validate_input(const char *input, int min_val, int max_val, int *out_value) {
    if (!input || *input == '\0') return 0;
    char *end = NULL;
    long val = strtol(input, &end, 10);
    if (end == input || *end != '\0') return 0;
    if (val < min_val || val > max_val) return 0;
    if (out_value) {
        *out_value = (int)val;
    }
    return 1;
}
// 3. Receives the player's selected column 
int get_column_input(int cols) {
    char buf[32];
    int selected_col = 0;
    while (1) {
        printf("                         " bright_cyan "Enter column (1-%d):" COLOR_RESET " ", cols);
        if (!read_input(buf, (int)sizeof(buf))) {
            continue;
        }
        if (validate_input(buf, 1, cols, &selected_col)) {
            return selected_col;
        }
        printf(bright_red "Invalid column!" COLOR_RESET " Enter a number between 1 and %d.\n", cols);
    }
}
// 4. Receives a menu selection 
int get_menu_choice(int min_choice, int max_choice) {
    char buf[32];
    int choice = 0;
    while (1) {
        printf(blue "select an option [%d-%d]:" COLOR_RESET "\n",min_choice,max_choice);
        if (!read_input(buf, (int)sizeof(buf))) {
            continue;
        }
        if (validate_input(buf, min_choice, max_choice, &choice)) {
            return choice;
        }
        printf(blue "sorry " green bold "[%d]" blue " is not a valid option please try again" COLOR_RESET "\n",choice);
    }
}
// 5. Receives a player's name 
void get_player_name(char *buffer, int size) {
    if (!buffer || size <= 0) return;
    while (1) {
        printf(bright_cyan "Enter Player's name:" COLOR_RESET " ");
        if (!read_input(buffer, size)) {
            continue;
        }
        if (buffer[0] == '\0') {
            printf(bright_red "Name cannot be empty!" COLOR_RESET "\n");
            continue;
        }
        if (strchr(buffer, '-') != NULL) {
            printf(bright_red "Name cannot contain '-' character!" COLOR_RESET "\n");
            continue;
        }

        int has_letter = 0;
        int valid_characters = 1;
        for (int i = 0; buffer[i] != '\0'; i++) {
            unsigned char ch = (unsigned char)buffer[i];
            if (isalpha(ch)) {
                has_letter = 1;
            } else if (!isspace(ch)) {
                valid_characters = 0;
                break;
            }
        }

        if (!has_letter) {
            printf(bright_red "Name must contain letters. Numbers only are not allowed!" COLOR_RESET "\n");
            continue;
        }
        if (!valid_characters) {
            printf(bright_red "Name can contain letters and spaces only!" COLOR_RESET "\n");
            continue;
        }
        break;
    }
}
// 6. Identifies commands such as Undo, Redo, and Restart 
GameCommand get_game_command(int *out_column) {
    char buf[32];
    if (!read_input(buf, (int)sizeof(buf))) {
        return INVALID;
    }
    for (int i = 0; buf[i] != '\0'; i++) {
        buf[i] = (char)tolower((unsigned char)buf[i]);
    }
    if (strcmp(buf, "u") == 0 || strcmp(buf, "undo") == 0)    return UNDO;
    if (strcmp(buf, "r") == 0 || strcmp(buf, "redo") == 0)    return REDO;
    if (strcmp(buf, "n") == 0 || strcmp(buf, "restart") == 0) return RESTART;
    if (strcmp(buf, "s") == 0 || strcmp(buf, "save") == 0)    return SAVE;
    if (strcmp(buf, "q") == 0 || strcmp(buf, "quit") == 0)    return QUIT;
    int selected_col = 0;
    if (validate_input(buf, 1, BOARD_COLS, &selected_col)) {
        if (out_column) {
            *out_column = selected_col;
        }
        return MOVE;
    }
    return INVALID;
}
//7. Handles leftover input when necessary 
void clear_input_buffer(void){
    int space;
    while ((space = getchar()) != '\n' && space != EOF) {
    }
}