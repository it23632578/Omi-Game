#include "computer.h"

int card_beats(Card challenger, Card current_best, Suit trump_suit) {
    if (challenger.suit == trump_suit && current_best.suit != trump_suit) {
        return 1;
    }
    if (challenger.suit != trump_suit && current_best.suit == trump_suit) {
        return 0;
    }
    if (challenger.suit == current_best.suit) {
        return challenger.rank > current_best.rank;
    }
    return 0;
}

int get_current_winning_index(const Trick *trick, Suit trump_suit) {
    if (trick->cards_played <= 0) {
        return -1;
    }
    int best_idx = 0;
    for (int i = 1; i < trick->cards_played; i++) {
        if (card_beats(trick->cards[i], trick->cards[best_idx], trump_suit)) {
            best_idx = i;
        }
    }
    return best_idx;
}

Suit computer_select_trump(const Player *player) {
    int suit_count[NUM_SUITS] = {0};
    int suit_strength[NUM_SUITS] = {0};

    for (int i = 0; i < player->card_count; i++) {
        Suit s = player->hand[i].suit;
        suit_count[s]++;
        suit_strength[s] += (int)player->hand[i].rank;
    }

    Suit best_suit = CLUBS;
    for (int s = 1; s < NUM_SUITS; s++) {
        if (suit_count[s] > suit_count[best_suit] ||
            (suit_count[s] == suit_count[best_suit] && suit_strength[s] > suit_strength[best_suit])) {
            best_suit = (Suit)s;
        }
    }
    return best_suit;
}

int get_valid_moves(const Card hand[HAND_SIZE], int hand_count, const Trick *trick, int valid_indices[HAND_SIZE]) {
    int valid_count = 0;

    // If leading the trick, every card in hand is valid
    if (trick->cards_played == 0) {
        for (int i = 0; i < hand_count; i++) {
            valid_indices[valid_count++] = i;
        }
        return valid_count;
    }

    // Must follow lead suit if at least one card of that suit is held
    for (int i = 0; i < hand_count; i++) {
        if (hand[i].suit == trick->lead_suit) {
            valid_indices[valid_count++] = i;
        }
    }

    // If void in lead suit, any card (including trump) is valid
    if (valid_count == 0) {
        for (int i = 0; i < hand_count; i++) {
            valid_indices[valid_count++] = i;
        }
    }

    return valid_count;
}