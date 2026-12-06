#include "file_handling.h"
#include <stdio.h>

int save_partner_cards(const Player *partner) {
    FILE *fp = fopen(PARTNER_FILE, "w");
    if (fp == NULL) {
        printf("Error: Could not open %s for writing.\n", PARTNER_FILE);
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
        printf("Error: Could not open %s for reading.\n", PARTNER_FILE);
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
        printf("Error: Could not open %s to update partner cards.\n", PARTNER_FILE);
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