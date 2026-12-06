#include "cards.h"
#include <stdio.h>
#include <stdlib.h>

void init_deck(Card deck[DECK_SIZE]) {
    int idx = 0;
    for (int s = CLUBS; s <= SPADES; s++) {
        for (int r = SEVEN; r <= ACE; r++) {
            deck[idx].suit = (Suit)s;
            deck[idx].rank = (Rank)r;
            idx++;
        }
    }
}

void shuffle_deck(Card deck[DECK_SIZE]) {
    // Fisher-Yates shuffle for uniform randomness
    for (int i = DECK_SIZE - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void deal_cards(const Card deck[DECK_SIZE], Player players[NUM_PLAYERS], int start_idx, int count_per_player) {
    int deck_idx = start_idx;
    for (int p = 0; p < NUM_PLAYERS; p++) {
        for (int c = 0; c < count_per_player; c++) {
            if (deck_idx < DECK_SIZE && players[p].card_count < HAND_SIZE) {
                players[p].hand[players[p].card_count] = deck[deck_idx];
                players[p].card_count++;
                deck_idx++;
            }
        }
    }
}

void sort_hand(Player *player) {
    // Simple bubble sort by suit, then ascending rank
    for (int i = 0; i < player->card_count - 1; i++) {
        for (int j = 0; j < player->card_count - 1 - i; j++) {
            Card a = player->hand[j];
            Card b = player->hand[j + 1];
            if (a.suit > b.suit || (a.suit == b.suit && a.rank > b.rank)) {
                player->hand[j] = b;
                player->hand[j + 1] = a;
            }
        }
    }
}

void remove_card_from_hand(Player *player, int card_index) {
    if (card_index < 0 || card_index >= player->card_count) {
        return;
    }
    for (int i = card_index; i < player->card_count - 1; i++) {
        player->hand[i] = player->hand[i + 1];
    }
    player->card_count--;
}

const char *suit_to_string(Suit suit) {
    switch (suit) {
        case CLUBS:    return "Clubs";
        case DIAMONDS: return "Diamonds";
        case HEARTS:   return "Hearts";
        case SPADES:   return "Spades";
        default:       return "Unknown";
    }
}

const char *rank_to_string(Rank rank) {
    switch (rank) {
        case SEVEN: return "7";
        case EIGHT: return "8";
        case NINE:  return "9";
        case TEN:   return "10";
        case JACK:  return "J";
        case QUEEN: return "Q";
        case KING:  return "K";
        case ACE:   return "A";
        default:    return "?";
    }
}

void format_card(Card card, char *buffer, size_t size) {
    snprintf(buffer, size, "%s of %s", rank_to_string(card.rank), suit_to_string(card.suit));
}

void display_hand(const Player *player) {
    char card_str[32];
    printf("\n--- %s's Hand (%d cards) ---\n", player->name, player->card_count);
    for (int i = 0; i < player->card_count; i++) {
        format_card(player->hand[i], card_str, sizeof(card_str));
        printf("  [%d] %s\n", i + 1, card_str);
    }
}