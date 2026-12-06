#include "file_handling.h"
#include <stdio.h>

static FILE *open_log_append(void) {
    FILE *fp = fopen(LOG_FILE, "a");
    if (fp == NULL) {
        fprintf(stderr, "Warning: Could not open %s for appending.\n", LOG_FILE);
    }
    return fp;
}

int save_partner_cards(const Player *partner) {
    FILE *fp = fopen(PARTNER_FILE, "w");
    if (fp == NULL) {
        fprintf(stderr, "Error: Could not open %s for writing.\n", PARTNER_FILE);
        return 0;
    }

    for (int i = 0; i < partner->card_count; i++) {
        fprintf(fp, "%d %d\n", (int)partner->hand[i].suit, (int)partner->hand[i].rank);
    }

    fclose(fp);
    return 1;
}

int load_partner_cards(Card cards[HAND_SIZE], int *count) {
    FILE *fp = fopen(PARTNER_FILE, "r");
    if (fp == NULL) {
        fprintf(stderr, "Error: Could not open %s for reading.\n", PARTNER_FILE);
        *count = 0;
        return 0;
    }

    int idx = 0;
    int s, r;
    while (idx < HAND_SIZE && fscanf(fp, "%d %d", &s, &r) == 2) {
        cards[idx].suit = (Suit)s;
        cards[idx].rank = (Rank)r;
        idx++;
    }

    fclose(fp);
    *count = idx;
    return 1;
}

int remove_partner_card_from_file(Card played_card) {
    Card cards[HAND_SIZE];
    int count = 0;

    if (!load_partner_cards(cards, &count)) {
        return 0;
    }

    FILE *fp = fopen(PARTNER_FILE, "w");
    if (fp == NULL) {
        fprintf(stderr, "Error: Could not open %s to update partner cards.\n", PARTNER_FILE);
        return 0;
    }

    int removed = 0;
    for (int i = 0; i < count; i++) {
        if (!removed && cards[i].suit == played_card.suit && cards[i].rank == played_card.rank) {
            removed = 1;
            continue;
        }
        fprintf(fp, "%d %d\n", (int)cards[i].suit, (int)cards[i].rank);
    }

    fclose(fp);
    return removed;
}

void init_log_file(void) {
    FILE *fp = fopen(LOG_FILE, "w");
    if (fp == NULL) {
        fprintf(stderr, "Error: Could not initialize %s.\n", LOG_FILE);
        return;
    }
    fprintf(fp, "========================================\n");
    fprintf(fp, "          OMI GAME MATCH LOG\n");
    fprintf(fp, "========================================\n");
    fclose(fp);
}

void log_deal_start(int deal_num, const char *trump_selector, Suit trump_suit, int is_special_deal) {
    FILE *fp = open_log_append();
    if (fp == NULL) {
        return;
    }
    fprintf(fp, "\n--- Deal %d%s ---\n", deal_num, is_special_deal ? " (SPECIAL 2-POINT DEAL)" : "");
    fprintf(fp, "Trump Selector: %s | Trump Suit: %s\n", trump_selector, suit_to_string(trump_suit));
    fclose(fp);
}

void log_card_play(int trick_num, const char *player_name, Card card) {
    FILE *fp = open_log_append();
    if (fp == NULL) {
        return;
    }
    char card_str[32];
    format_card(card, card_str, sizeof(card_str));
    fprintf(fp, "  Trick %d: %s played %s\n", trick_num, player_name, card_str);
    fclose(fp);
}

void log_trick_winner(int trick_num, const char *winner_name, int team) {
    FILE *fp = open_log_append();
    if (fp == NULL) {
        return;
    }
    fprintf(fp, "  -> Trick %d Winner: %s (Team %d)\n", trick_num, winner_name, team);
    fclose(fp);
}

void log_deal_result(int deal_num, int t1_tricks, int t2_tricks, int points_awarded,
                     int winning_team, int t1_score, int t2_score) {
    FILE *fp = open_log_append();
    if (fp == NULL) {
        return;
    }
    if (winning_team == 0) {
        fprintf(fp, "Deal %d Outcome: DRAW (%d-%d tricks). Next deal is a 2-point special deal.\n",
                deal_num, t1_tricks, t2_tricks);
    } else {
        fprintf(fp, "Deal %d Outcome: Team %d won (%d-%d tricks) and earned %d point(s).\n",
                deal_num, winning_team, t1_tricks, t2_tricks, points_awarded);
    }
    fprintf(fp, "Updated Match Score -> Team 1: %d | Team 2: %d\n", t1_score, t2_score);
    fclose(fp);
}

void log_match_result(int winning_team, int t1_score, int t2_score) {
    FILE *fp = open_log_append();
    if (fp == NULL) {
        return;
    }
    fprintf(fp, "\n========================================\n");
    fprintf(fp, "MATCH WINNER: Team %d (Final Score: Team 1 = %d, Team 2 = %d)\n",
            winning_team, t1_score, t2_score);
    fprintf(fp, "========================================\n");
    fclose(fp);
}

void log_match_abandoned(int deal_num, int t1_score, int t2_score) {
    FILE *fp = open_log_append();
    if (fp == NULL) {
        return;
    }
    fprintf(fp, "\n========================================\n");
    fprintf(fp, "MATCH ABANDONED during Deal %d (Score: Team 1 = %d, Team 2 = %d)\n",
            deal_num, t1_score, t2_score);
    fprintf(fp, "========================================\n");
    fclose(fp);
}

void view_log_file(void) {
    FILE *fp = fopen(LOG_FILE, "r");
    if (fp == NULL) {
        printf("\nNo game log found yet. Play a match first!\n");
        return;
    }

    char line[256];
    printf("\n");
    while (fgets(line, sizeof(line), fp) != NULL) {
        printf("%s", line);
    }
    fclose(fp);
}