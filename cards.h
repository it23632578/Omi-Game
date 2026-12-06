#ifndef CARDS_H
#define CARDS_H

#include <stddef.h>

#define NUM_SUITS 4
#define NUM_RANKS 8
#define DECK_SIZE 32
#define HAND_SIZE 8
#define NUM_PLAYERS 4

typedef enum {
    CLUBS = 0,
    DIAMONDS,
    HEARTS,
    SPADES
} Suit;

typedef enum {
    SEVEN = 7,
    EIGHT,
    NINE,
    TEN,
    JACK,
    QUEEN,
    KING,
    ACE
} Rank;

typedef struct {
    Suit suit;
    Rank rank;
} Card;

typedef struct {
    char name[32];
    int id;               // 0: Human, 1: Opp1, 2: Partner, 3: Opp2
    int team;             // Team 1 (players 0, 2) or Team 2 (players 1, 3)
    Card hand[HAND_SIZE];
    int card_count;
} Player;

void init_deck(Card deck[DECK_SIZE]);
void shuffle_deck(Card deck[DECK_SIZE]);
void deal_cards(const Card deck[DECK_SIZE], Player players[NUM_PLAYERS], int start_idx, int count_per_player);
void sort_hand(Player *player);
void remove_card_from_hand(Player *player, int card_index);
const char *suit_to_string(Suit suit);
const char *rank_to_string(Rank rank);
void format_card(Card card, char *buffer, size_t size);
void display_hand(const Player *player);

#endif