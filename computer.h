#ifndef COMPUTER_H
#define COMPUTER_H

#include "cards.h"

typedef struct {
    Card cards[NUM_PLAYERS];
    int player_ids[NUM_PLAYERS];
    int cards_played;
    Suit lead_suit;
} Trick;

int card_beats(Card challenger, Card current_best, Suit trump_suit);
int get_current_winning_index(const Trick *trick, Suit trump_suit);
Suit computer_select_trump(const Player *player);
int get_valid_moves(const Card hand[HAND_SIZE], int hand_count, const Trick *trick, int valid_indices[HAND_SIZE]);

// Computer player strategies
Card choose_partner_card(Player *partner, const Trick *trick, Suit trump_suit);
Card choose_opponent_card(Player *opponent, const Trick *trick, Suit trump_suit);

#endif