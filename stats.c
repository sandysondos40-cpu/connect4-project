#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "stats.h"
#include "game.h"
#include "colors.h"
#include "input.h"
Player computer = {"computer", 0, 0, 0, 0, 0, 0};
void initialize_player(Player *z, int *count){
if (z == NULL) {
    return;
}

if (count == NULL) {
    return;
}
if (strcmp(z->name, "computer") != 0) {
    get_player_name(z->name, sizeof(z->name));
    int index = find_player(players, *count, z->name);
    if (index != -1) {
        *z = players[index];
        printf(bright_green "Welcome back %s - your saved stats are loaded." COLOR_RESET "\n", z->name);
        display_player_stats(z);
        return;
    }

    printf(bright_cyan "Enter age:" COLOR_RESET " ");
    while (scanf("%d", &z->age) != 1 || z->age < 1 || z->age > 120) {
        printf(bright_red "Invalid age." COLOR_RESET " Enter an integer age [1-120]: ");
        clear_input_buffer();
    }
    clear_input_buffer();
    z->matches_played = 0;
    z->wins = 0;
    z->losses = 0;
    z->draws = 0;
    z->highest_score = 0;

    if (*count < 1000) {
        players[*count] = *z;
        (*count)++;
    }
}
}
void save_player_profiles(Player players[], int n){
FILE *fws = fopen("player_profiles.txt", "w");
if (fws == NULL) {
printf(bright_red "Error opening player_profiles.txt" COLOR_RESET "\n");
    return;
    }
for (int i = 0; i < n; i++) {
    fprintf(fws, "%s | %d | %d | %d | %d | %d | %d\n",
            players[i].name,
            players[i].age,
            players[i].matches_played,
            players[i].wins,
            players[i].losses,
            players[i].draws,
            players[i].highest_score);
    }
    fclose(fws);
}
int load_player_profiles(Player players[], int max){
FILE *frs = fopen("player_profiles.txt", "r");
if (frs == NULL) {
printf(bright_red "Error opening player_profiles.txt" COLOR_RESET "\n");
    return 0;
    }
int count = 0;
while (count < max && fscanf(frs, "%79[^|] | %d | %d | %d | %d | %d | %d",
        players[count].name,
        &players[count].age,
        &players[count].matches_played,
        &players[count].wins,
        &players[count].losses,
        &players[count].draws,
        &players[count].highest_score) == 7) {
        for (size_t i = 0; players[count].name[i] != '\0'; i++) {
            unsigned char ch = (unsigned char)players[count].name[i];
            if (ch < 32 || ch == 127)
                players[count].name[i] = ' ';
        }
        char *start = players[count].name;
        while (*start == ' ' || *start == '\t')
            start++;
        if (start != players[count].name)
            memmove(players[count].name, start, strlen(start) + 1);
        size_t name_length = strlen(players[count].name);
        while (name_length > 0 &&
               (players[count].name[name_length - 1] == ' ' ||
                players[count].name[name_length - 1] == '\t')) {
            players[count].name[--name_length] = '\0';
        }
        count++;
    }
    fclose(frs);
    return count;
}
int find_player(Player players[], int n, const char name[]) {
for (int i = 0; i < n; i++) {
    if (strcmp(players[i].name, name) == 0) {
         return i;
        }
    }
    return -1;
}
void update_player_stats(Player players[],int *count,const MatchRecord *match){
    int p1, p2;
    if (match == NULL)
        return;
    p1 = find_player(players, *count, match->player1_name);
    p2 = find_player(players, *count, match->player2_name);
    if (p1 == -1 || p2 == -1)
        return;

    players[p1].matches_played++;
    players[p2].matches_played++;
    if (match->score1 > players[p1].highest_score)
        players[p1].highest_score = match->score1;
    if (match->score2 > players[p2].highest_score)
        players[p2].highest_score = match->score2;
    if (match->score1 > match->score2)
    {
        players[p1].wins++;
        players[p2].losses++;
    }
    else if (match->score2 > match->score1)
    {
        players[p2].wins++;
        players[p1].losses++;
    }
    else
    {
        players[p1].draws++;
        players[p2].draws++;
    }
}
void record_match(const MatchRecord *match){
    FILE *frm = fopen("match_history.txt", "a");
    if (frm == NULL) {
        printf(bright_red "Error opening match_history.txt" COLOR_RESET "\n");
        return;
    }
    fprintf(frm, "%d | %s | %s | %s | %s | %d | %d | %s\n",
            match->game_id,
            match->date,
            match->mode,
            match->player1_name,
            match->player2_name,
            match->score1,
            match->score2,
            match->outcome);
    fclose(frm);
}
static void trim_match_field(char *field)
{
    if (field == NULL)
        return;

    char *start = field;
    while (*start == ' ' || *start == '\t')
        start++;
    if (start != field)
        memmove(field, start, strlen(start) + 1);

    size_t length = strlen(field);
    while (length > 0 &&
           (field[length - 1] == ' ' ||
            field[length - 1] == '\t' ||
            field[length - 1] == '\r' ||
            field[length - 1] == '\n')) {
        field[--length] = '\0';
    }
}

int load_match_history(MatchRecord matches[],int max){
    FILE *fmh = fopen("match_history.txt", "r");
    if (fmh == NULL) {
        printf(bright_red "Error opening match_history.txt" COLOR_RESET "\n");
        return 0;
    }
    int pr = 0;
    while (pr < max && fscanf(fmh, "%d | %29[^|] | %4[^|] | %79[^|] | %79[^|] | %d | %d | %19[^\n]",
            &matches[pr].game_id,
            matches[pr].date,
            matches[pr].mode,
            matches[pr].player1_name,
            matches[pr].player2_name,
            &matches[pr].score1,
            &matches[pr].score2,
            matches[pr].outcome) == 8) {
        trim_match_field(matches[pr].date);
        trim_match_field(matches[pr].mode);
        trim_match_field(matches[pr].player1_name);
        trim_match_field(matches[pr].player2_name);
        trim_match_field(matches[pr].outcome);
        pr++;
    }
    fclose(fmh);
    return pr;
}
void save_match_history(MatchRecord matches[],int size){
    FILE *fsm = fopen("match_history.txt", "w");
    if (fsm == NULL) {
        printf(bright_red "Error opening match_history.txt" COLOR_RESET "\n");
        return;
    }
    for (int i = 0; i < size; i++) {
        fprintf(fsm, "%d | %s | %s | %s | %s | %d | %d | %s\n",
                matches[i].game_id,
                matches[i].date,
                matches[i].mode,
                matches[i].player1_name,
                matches[i].player2_name,
                matches[i].score1,
                matches[i].score2,
                matches[i].outcome);
    }
    fclose(fsm);
}
void display_player_stats(const Player *p){
    printf(bright_blue "\n========== PLAYER PROFILE ==========\n" COLOR_RESET);
    printf(blue "Player Name:" COLOR_RESET " %s\n", p->name);
    printf(cyan "Age:" COLOR_RESET " %d\n", p->age);
    printf(yellow "Matches Played:" COLOR_RESET " %d\n", p->matches_played);
    printf(bright_green "Wins:" COLOR_RESET " %d\n", p->wins);
    printf(bright_red "Losses:" COLOR_RESET " %d\n", p->losses);
    printf(bright_yellow "Draws:" COLOR_RESET " %d\n", p->draws);
    printf(mint "Highest Score:" COLOR_RESET " %d\n", p->highest_score);
    printf(gray "=======================================" COLOR_RESET "\n");
}
void sort_players(Player players[], int count)  //order playes as descending order based on highest score and wins
{
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            int left_lower_score =
                players[j].highest_score < players[j + 1].highest_score;
            int same_score_lower_wins =
                players[j].highest_score == players[j + 1].highest_score &&
                players[j].wins < players[j + 1].wins;

            if (left_lower_score || same_score_lower_wins) {
                Player temp = players[j];
                players[j] = players[j + 1];
                players[j + 1] = temp;
            }
        }
    }
}
void display_leaderboard(Player players[], int quantity){
    sort_players(players, quantity);
    printf("\033[3J\033[H\033[2J");
    printf(bright_blue "\n============== LEADERBOARD ==============\n" COLOR_RESET);
    printf("%-4s %-16.16s %-14s %-8s %-7s\n",
           "Rank", "Player", "Highest Score", "W-L-D", "Matches");
    int rank = 1;
    for (int i = 0; i < quantity; i++) {
        int duplicate = 0;
        for (int j = 0; j < i; j++) {
            if (strcmp(players[j].name, players[i].name) == 0) {
                duplicate = 1;
                break;
            }
        }
        if (duplicate)
            continue;
        char record[20];
        snprintf(record, sizeof(record), "%d-%d-%d",
                 players[i].wins,
                 players[i].losses,
                 players[i].draws);
        char display_name[MAX_NAME];
        snprintf(display_name, sizeof(display_name), "%-16.16s", players[i].name);
        for (size_t j = 0; display_name[j] != '\0'; j++) {
            unsigned char ch = (unsigned char)display_name[j];
            if (ch < 32 || ch == 127)
                display_name[j] = ' ';
        }
        printf("%-4d %-16.16s %-14d %-8s %-7d\n",
               rank++,
               display_name,
               players[i].highest_score,
               record,
               players[i].matches_played);
    }
    printf(gray "=====================================================\n" COLOR_RESET);
}

void display_highest_score_record(Player players[], int count){
    MatchRecord matches[MAX_MATCHES];
    int match_count = load_match_history(matches, MAX_MATCHES);
    (void)players;
    (void)count;
    
    if (match_count == 0) {
        printf(bright_yellow "\n========== HIGHEST SCORE RECORD ==========\n" COLOR_RESET);
        printf(gray "No completed matches recorded." COLOR_RESET "\n");
        return;
    }

    int highest_score = -1;
    for (int i = 0; i < match_count; i++) {
        if (matches[i].score1 > highest_score)
            highest_score = matches[i].score1;
        if (matches[i].score2 > highest_score)
            highest_score = matches[i].score2;
    }

    printf(bright_blue "\n========== HIGHEST SCORE RECORD ==========\n" COLOR_RESET);
    printf(bright_yellow "Highest Score: %d" COLOR_RESET "\n\n", highest_score);
    printf(bold_white "%-10s %-20s %-20s %-12s %-12s" COLOR_RESET "\n",
           "Game ID", "Player", "Opponent", "Date", "Result");

    for (int i = 0; i < match_count; i++) {
        if (matches[i].score1 == highest_score) {
            printf(cyan "%-10d" COLOR_RESET " %-20s " blue "%-20s" COLOR_RESET " " gray "%-12.10s" COLOR_RESET " " bright_green "%-12s" COLOR_RESET "\n",
                   matches[i].game_id,
                   matches[i].player1_name,
                   matches[i].player2_name,
                   matches[i].date,
                   matches[i].outcome);
        }
        if (matches[i].score2 == highest_score) {
            printf(cyan "%-10d" COLOR_RESET " %-20s " blue "%-20s" COLOR_RESET " " gray "%-12.10s" COLOR_RESET " " bright_green "%-12s" COLOR_RESET "\n",
                   matches[i].game_id,
                   matches[i].player2_name,
                   matches[i].player1_name,
                   matches[i].date,
                   matches[i].outcome);
        }
    }
}

void search_players(Player players[], int count){
    char wanted_player[60];
    printf(bright_cyan "Enter player name to search:" COLOR_RESET " ");
    if (fgets(wanted_player, sizeof(wanted_player), stdin) != NULL) {
        wanted_player[strcspn(wanted_player, "\n")] = '\0';
    }
    int found = 0;
    for (int i = 0; i < count; i++) {
        if (strcmp(players[i].name, wanted_player) == 0) {
            display_player_stats(&players[i]);
            found = 1;
            
            printf(bright_blue "\n========== MATCH HISTORY FOR %s ==========\n" COLOR_RESET,
                   players[i].name);
            MatchRecord matches[MAX_MATCHES];
            int match_count = load_match_history(matches, MAX_MATCHES);
            int match_found = 0;
            printf(bold_white "%-10s %-20s %-12s %-12s" COLOR_RESET "\n",
                   "Game ID", "Opponent", "Score", "Result");
            for (int j = 0; j < match_count; j++) {
                if (strcmp(matches[j].player1_name, wanted_player) == 0) {
                    printf(cyan "%-10d" COLOR_RESET " %-20s %-12d %-12s\n",
                           matches[j].game_id,
                           matches[j].player2_name,
                           matches[j].score1,
                           matches[j].outcome);
                    match_found = 1;
                } else if (strcmp(matches[j].player2_name, wanted_player) == 0) {
                    printf(cyan "%-10d" COLOR_RESET " %-20s %-12d %-12s\n",
                           matches[j].game_id,
                           matches[j].player1_name,
                           matches[j].score2,
                           matches[j].outcome);
                    match_found = 1;
                }
            }
            if (!match_found)
                printf(gray "No matches found for this player." COLOR_RESET "\n");
            break;
        }
    }
    if (!found) {
        printf(bright_red "Player '%s' not found." COLOR_RESET "\n", wanted_player);
    }
}

int calculate_score(char board[6][7], char piece){
  int score = 0;

  // Horizontal
  for (int i = 0; i < row; i++){
    int count = 0;

    for (int j = 0; j < col; j++){
      if (board[i][j] == piece) count++;
      else {
        if (count == 4) score += 100;
        else if (count == 5) score += 150;
        else if (count >= 6) score += 200;

        count = 0;
      }
    }

    if (count == 4) score += 100;
    else if (count == 5) score += 150;
    else if (count >= 6) score += 200;
  }

  // Vertical
  for (int j = 0; j < col; j++){
    int count = 0;

    for (int i = 0; i < row; i++){
      if (board[i][j] == piece) count++;
      else {
        if (count == 4) score += 100;
        else if (count == 5) score += 150;
        else if (count >= 6) score += 200;

        count = 0;
      }
    }

    if (count == 4) score += 100;
    else if (count == 5) score += 150;
    else if (count >= 6) score += 200;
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
        else if (count >= 6) score += 200;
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
        else if (count >= 6) score += 200;
      }
    }
  }

  return score;
}
void leader_board_options(int option){
    if (option == 1) {
        display_leaderboard(players, player_count);
    } else if (option == 2) {
        search_players(players, player_count);
    } else if (option == 3) {
        display_highest_score_record(players, player_count);
    } else if (option == 4) {
        MatchRecord matches[MAX_MATCHES];
        int count = load_match_history(matches, MAX_MATCHES);
        printf(bright_blue "\n============= RECENT MATCHES =============\n" COLOR_RESET);
        printf(bold_white "%-10s %-15s %-15s %-12s" COLOR_RESET "\n",
               "Game ID", "Player 1", "Player 2", "Result");
        int first = count - 5;
        if (first < 0)
            first = 0;
        for (int i = count - 1; i >= first; i--) {
            printf(cyan "%-10d" COLOR_RESET " %-15s %-15s %-12s\n",
                   matches[i].game_id,
                   matches[i].player1_name,
                   matches[i].player2_name,
                   matches[i].outcome);
        }
        if (count == 0)
            printf(gray "No matches recorded." COLOR_RESET "\n");
    } else if (option == 5) {
        char date[30];
        printf(bright_cyan "Enter date (DD/MM/YYYY):" COLOR_RESET " ");
        if (fgets(date, sizeof(date), stdin) != NULL)
            date[strcspn(date, "\n")] = '\0';

        MatchRecord matches[MAX_MATCHES];
        int count = load_match_history(matches, MAX_MATCHES);
        filter_matches_by_date(matches, count, date);
    } else if (option == 6) {
        printf(bright_yellow "Returning to main menu." COLOR_RESET "\n");
    }
}

void filter_matches_by_date(MatchRecord matches[], int count,
                            const char date[])
{
    char file_date[11];
    memset(file_date, 0, sizeof(file_date));

    if (strlen(date) == 10 && date[2] == '/' && date[5] == '/') {
        snprintf(file_date, sizeof(file_date), "%.4s-%.2s-%.2s",
                 date + 6, date + 3, date);
    } else if (strlen(date) >= 10) {
        strncpy(file_date, date, 10);
        file_date[10] = '\0';
    } else {
        printf(bright_red "Invalid date format. Use DD/MM/YYYY." COLOR_RESET "\n");
        return;
    }

    printf(bright_blue "\n========== MATCHES ON %s ==========\n" COLOR_RESET, date);
    int found = 0;
    for (int i = 0; i < count; i++) {
        if (strncmp(matches[i].date, file_date, 10) == 0) {
            printf(cyan "Game ID: %d" COLOR_RESET "\n", matches[i].game_id);
            printf(blue "%s" COLOR_RESET " vs " blue "%s" COLOR_RESET "\n",
                   matches[i].player1_name,
                   matches[i].player2_name);
            printf(yellow "Score:" COLOR_RESET " %d - %d\n",
                   matches[i].score1,
                   matches[i].score2);
            printf(bright_green "Result:" COLOR_RESET " %s\n\n",
                   matches[i].outcome);
            found = 1;
        }
    }
    if (!found)
        printf(gray "No matches found in that date range." COLOR_RESET "\n");
}

void display_match_history(MatchRecord matches[], int count)
{
    printf(bright_blue "\n========== MATCH HISTORY ==========\n" COLOR_RESET);
    if (count == 0) {
        printf(gray "No matches recorded." COLOR_RESET "\n");
        return;
    }
    for (int i = 0; i < count; i++) {
        printf(cyan "%d" COLOR_RESET " | %s | %s | %s | %s | %d | %d | %s\n",
               matches[i].game_id,
               matches[i].date,
               matches[i].mode,
               matches[i].player1_name,
               matches[i].player2_name,
               matches[i].score1,
               matches[i].score2,
               matches[i].outcome);
    }
}