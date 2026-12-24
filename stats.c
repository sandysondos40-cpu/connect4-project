#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "stats.h"
#include "board.h"
#include "input.h"
void initialize_player(Player *p)
{
    if (p == NULL) return;

    get_player_name(p->name, MAX_NAME);

    char age_input[32];
    int age = 0;
    while (1) {
        printf("Enter player age: ");
        if (!read_input(age_input, sizeof(age_input))) {
            continue;
        }
        if (!validate_input(age_input, 1, 120, &age)) {
            printf("Age must be a number from 1 to 120.\n");
            continue;
        }
        break;
    }

    p->age = age;
    p->matches_played = 0;
    p->wins = 0;
    p->losses = 0;
    p->draws = 0;
    p->highest_score = 0;
}