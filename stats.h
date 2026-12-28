#ifndef STATS_H
#define STATS_H

#define MAX_PLAYERS 100
#define MAX_NAME 80
#define MAX_MATCHES 1000

typedef struct
{
    char name[MAX_NAME];
    int age;
    int matches_played;
    int wins;
    int losses;
    int draws;
    int highest_score;
} Player;
extern Player computer;
typedef struct
{
    int game_id;
    char date[30];
    char mode[5];
    char player1_name[MAX_NAME];
    char player2_name[MAX_NAME];
    int score1;
    int score2;
    char outcome[20];
} MatchRecord;
void initialize_player(Player *z, int *count);
int load_player_profiles(Player players[], int max);
void save_player_profiles(Player players[], int n);
int find_player(Player players[], int n, const char name[]);
void update_player_stats(Player players[],int *count,const MatchRecord *match);
int calculate_score(char board[6][7], char piece);
void record_match(const MatchRecord *match);
int load_match_history(MatchRecord matches[],int max);
void save_match_history(MatchRecord matches[],int size);
void display_player_stats(const Player *p);
void display_leaderboard(Player players[], int quantity);
void sort_players(Player players[], int count);
void search_players(Player players[], int count);
void filter_matches_by_date(MatchRecord matches[], int count,
                            const char date[]);
void display_match_history( MatchRecord matches[],int count);
void display_highest_score_record(Player players[], int count);
void leader_board_options(int option);
#endif
