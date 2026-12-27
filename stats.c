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
    printf("\n========== LEADERBOARD ==========\n");
    printf("%-20s %-5s %-15s %-10s %-10s %-10s %-15s\n", "Player Name", "Age", "Matches Played", "Wins", "Losses", "Draws", "Highest Score");
    for (int i = 0; i < quantity; i++) {
        printf("%d\t%-20s %-5d %-15d %-10d %-10d %-10d %-15d\n",
               i + 1,
               players[i].name,
               players[i].age,
               players[i].matches_played,
               players[i].wins,
               players[i].losses,
               players[i].draws,
               players[i].highest_score);
    }
    printf("xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx\n");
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
            break;
        }
    }
    if (!found) {
        printf("Player '%s' not found.\n", wanted_player);
    }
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