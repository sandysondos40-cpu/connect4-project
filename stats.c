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
        printf(bold softorange "Welcome back %s - your saved stats are loaded." COLOR_RESET "\n", z->name);
        display_player_stats(z);
        return;
    }

    printf("Enter age: ");
    while (scanf("%d", &z->age) != 1 || z->age < 1 || z->age > 120) {
        printf("Invalid age. Enter an integer age [1-120]: ");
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
printf("Error opening player_profiles.txt\n");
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
printf("Error opening player_profiles.txt\n");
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
    char *start = players[count].name;
    while (*start == ' ' || *start == '\t')
        start++;
    if (start != players[count].name)
        memmove(players[count].name, start, strlen(start) + 1);
    size_t name_length = strlen(players[count].name);
    while (name_length > 0 &&
           (players[count].name[name_length - 1] == ' ' ||
            players[count].name[name_length - 1] == '\t' ||
            players[count].name[name_length - 1] == '\r' ||
            players[count].name[name_length - 1] == '\n')) {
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
    p1 = find_player(players, *count, match->player1_name);
    p2 = find_player(players, *count, match->player2_name);
    if (p1 == -1 || p2 == -1)
    {
        printf("Player profile not found!\n");
        return;
    }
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
        printf("Error opening match_history.txt\n");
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
int load_match_history(MatchRecord matches[],int max){
    FILE *fmh = fopen("match_history.txt", "r");
    if (fmh == NULL) {
        printf("Error opening match_history.txt\n");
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
        pr++;
    }
    fclose(fmh);
    return pr;
}
void save_match_history(MatchRecord matches[],int size){
    FILE *fsm = fopen("match_history.txt", "w");
    if (fsm == NULL) {
        printf("Error opening match_history.txt\n");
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
    printf("\n========== PLAYER PROFILE ==========\n");
    printf("Player Name: %s\n", p->name);
    printf("Age: %d\n", p->age);
    printf("Matches Played: %d\n", p->matches_played);
    printf("Wins: %d\n", p->wins);
    printf("Losses: %d\n", p->losses);
    printf("Draws: %d\n", p->draws);
    printf("Highest Score: %d\n", p->highest_score);
    printf("xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx\n");
}
void sort_players(Player players[], int count)  //order playes as descending order based on highest score and wins
{
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (players[j].highest_score < players[j + 1].highest_score) {
                Player temp = players[j];
                players[j] = players[j + 1];
                players[j + 1] = temp;
            }
            if(players[j].highest_score == players[j + 1].highest_score && players[j].wins < players[j + 1].wins) {
                Player temp = players[j];
                players[j] = players[j + 1];
                players[j + 1] = temp;
            }
        }
    }
}
void display_leaderboard(Player players[], int quantity){
    sort_players(players, quantity);
    printf("\n============== LEADERBOARD ==============\n");
    printf("%-6s %-20s %-14s %-10s %-8s\n",
           "Rank", "Player", "Highest Score", "W-L-D", "Matches");
    for (int i = 0; i < quantity; i++) {
        char record[20];
        snprintf(record, sizeof(record), "%d-%d-%d",
                 players[i].wins,
                 players[i].losses,
                 players[i].draws);
        printf("%-6d %-20s %-14d %-10s %-8d\n",
               i + 1,
               players[i].name,
               players[i].highest_score,
               record,
               players[i].matches_played);
    }
    printf("==========================================================\n");
}

void display_highest_score_record(Player players[], int count){
    MatchRecord matches[MAX_MATCHES];
    int match_count = load_match_history(matches, MAX_MATCHES);
    (void)players;
    (void)count;
    
    if (match_count == 0) {
        printf("\n========== HIGHEST SCORE RECORD ==========\n");
        printf("No completed matches recorded.\n");
        return;
    }

    int highest_score = -1;
    for (int i = 0; i < match_count; i++) {
        if (matches[i].score1 > highest_score)
            highest_score = matches[i].score1;
        if (matches[i].score2 > highest_score)
            highest_score = matches[i].score2;
    }

    printf("\n========== HIGHEST SCORE RECORD ==========\n");
    printf("Highest Score: %d\n\n", highest_score);
    printf("%-10s %-20s %-20s %-12s %-12s\n",
           "Game ID", "Player", "Opponent", "Date", "Result");

    for (int i = 0; i < match_count; i++) {
        if (matches[i].score1 == highest_score) {
            printf("%-10d %-20s %-20s %-12.10s %-12s\n",
                   matches[i].game_id,
                   matches[i].player1_name,
                   matches[i].player2_name,
                   matches[i].date,
                   matches[i].outcome);
        }
        if (matches[i].score2 == highest_score) {
            printf("%-10d %-20s %-20s %-12.10s %-12s\n",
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
    printf("Enter player name to search: ");
    if (fgets(wanted_player, sizeof(wanted_player), stdin) != NULL) {
        wanted_player[strcspn(wanted_player, "\n")] = '\0';
    }
    int found = 0;
    for (int i = 0; i < count; i++) {
        if (strcmp(players[i].name, wanted_player) == 0) {
            display_player_stats(&players[i]);
            found = 1;
            
            printf("\n========== MATCH HISTORY FOR %s ==========\n",
                   players[i].name);
            MatchRecord matches[MAX_MATCHES];
            int match_count = load_match_history(matches, MAX_MATCHES);
            int match_found = 0;
            printf("%-10s %-20s %-12s %-12s\n",
                   "Game ID", "Opponent", "Score", "Result");
            for (int j = 0; j < match_count; j++) {
                if (strcmp(matches[j].player1_name, wanted_player) == 0) {
                    printf("%-10d %-20s %-12d %-12s\n",
                           matches[j].game_id,
                           matches[j].player2_name,
                           matches[j].score1,
                           matches[j].outcome);
                    match_found = 1;
                } else if (strcmp(matches[j].player2_name, wanted_player) == 0) {
                    printf("%-10d %-20s %-12d %-12s\n",
                           matches[j].game_id,
                           matches[j].player1_name,
                           matches[j].score2,
                           matches[j].outcome);
                    match_found = 1;
                }
            }
            if (!match_found)
                printf("No matches found for this player.\n");
            break;
        }
    }
    if (!found) {
        printf("Player '%s' not found.\n", wanted_player);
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
        printf("\n============= RECENT MATCHES =============\n");
        printf("%-10s %-15s %-15s %-12s\n",
               "Game ID", "Player 1", "Player 2", "Result");
        int first = count - 5;
        if (first < 0)
            first = 0;
        for (int i = count - 1; i >= first; i--) {
            printf("%-10d %-15s %-15s %-12s\n",
                   matches[i].game_id,
                   matches[i].player1_name,
                   matches[i].player2_name,
                   matches[i].outcome);
        }
        if (count == 0)
            printf("No matches recorded.\n");
    } else if (option == 5) {
        char date[30];
        printf("Enter date (DD/MM/YYYY): ");
        if (fgets(date, sizeof(date), stdin) != NULL)
            date[strcspn(date, "\n")] = '\0';

        MatchRecord matches[MAX_MATCHES];
        int count = load_match_history(matches, MAX_MATCHES);
        filter_matches_by_date(matches, count, date);
    } else if (option == 6) {
        printf("Returning to main menu....\n");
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
        printf("Invalid date format. Use DD/MM/YYYY.\n");
        return;
    }

    printf("\n========== MATCHES ON %s ==========\n", date);
    int found = 0;
    for (int i = 0; i < count; i++) {
        if (strncmp(matches[i].date, file_date, 10) == 0) {
            printf("Game ID: %d\n", matches[i].game_id);
            printf("%s vs %s\n",
                   matches[i].player1_name,
                   matches[i].player2_name);
            printf("Score: %d - %d\n",
                   matches[i].score1,
                   matches[i].score2);
            printf("Result: %s\n\n",
                   matches[i].outcome);
            found = 1;
        }
    }
    if (!found)
        printf("No matches found in that date range.\n");
}

void display_match_history(MatchRecord matches[], int count)
{
    printf("\n========== MATCH HISTORY ==========\n");
    if (count == 0) {
        printf("No matches recorded.\n");
        return;
    }
    for (int i = 0; i < count; i++) {
        printf("%d | %s | %s | %s | %s | %d | %d | %s\n",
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