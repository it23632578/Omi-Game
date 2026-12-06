#include "computer.h"
#include "file_handling.h"
#include <stdio.h>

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

    if (trick->cards_played == 0) {
        for (int i = 0; i < hand_count; i++) {
            valid_indices[valid_count++] = i;
        }
        return valid_count;
    }

    for (int i = 0; i < hand_count; i++) {
        if (hand[i].suit == trick->lead_suit) {
            valid_indices[valid_count++] = i;
        }
    }

    if (valid_count == 0) {
        for (int i = 0; i < hand_count; i++) {
            valid_indices[valid_count++] = i;
        }
    }

    return valid_count;
}

static int pick_lowest_valid(const Card hand[HAND_SIZE], const int valid[HAND_SIZE],
                             int valid_count, Suit trump_suit) {
    int chosen = valid[0];
    for (int i = 1; i < valid_count; i++) {
        Card cand = hand[valid[i]];
        Card curr = hand[chosen];
        int cand_trump = (cand.suit == trump_suit);
        int curr_trump = (curr.suit == trump_suit);

        if (!cand_trump && curr_trump) {
            chosen = valid[i];
        } else if (cand_trump == curr_trump && cand.rank < curr.rank) {
            chosen = valid[i];
        }
    }
    return chosen;
}

static int pick_lead_card(const Card hand[HAND_SIZE], const int valid[HAND_SIZE],
                          int valid_count, Suit trump_suit) {
    int chosen = valid[0];
    for (int i = 1; i < valid_count; i++) {
        Card cand = hand[valid[i]];
        Card curr = hand[chosen];
        int cand_trump = (cand.suit == trump_suit);
        int curr_trump = (curr.suit == trump_suit);

        if (!cand_trump && curr_trump) {
            chosen = valid[i];
        } else if (cand_trump == curr_trump && cand.rank > curr.rank) {
            chosen = valid[i];
        }
    }
    return chosen;
}

static int pick_lowest_winning_card(const Card hand[HAND_SIZE], const int valid[HAND_SIZE],
                                    int valid_count, Card current_best, Suit trump_suit) {
    int chosen = -1;
    for (int i = 0; i < valid_count; i++) {
        Card cand = hand[valid[i]];
        if (!card_beats(cand, current_best, trump_suit)) {
            continue;
        }
        if (chosen == -1) {
            chosen = valid[i];
        } else {
            Card curr = hand[chosen];
            int cand_trump = (cand.suit == trump_suit);
            int curr_trump = (curr.suit == trump_suit);

            if (!cand_trump && curr_trump) {
                chosen = valid[i];
            } else if (cand_trump == curr_trump && cand.rank < curr.rank) {
                chosen = valid[i];
            }
        }
    }
    return chosen;
}

static int is_teammate_card_safe(const Trick *trick, Card winning_card, Suit trump_suit) {
    return (trick->cards_played == NUM_PLAYERS - 1) ||
           (winning_card.suit == trump_suit && winning_card.rank == ACE);
}

Card choose_partner_card(Player *partner, const Trick *trick, Suit trump_suit) {
    Card file_hand[HAND_SIZE];
    int file_count = 0;
    int valid_indices[HAND_SIZE];

    if (!load_partner_cards(file_hand, &file_count) || file_count == 0) {
        file_count = partner->card_count;
        for (int i = 0; i < file_count; i++) {
            file_hand[i] = partner->hand[i];
        }
    }

    int valid_count = get_valid_moves(file_hand, file_count, trick, valid_indices);
    int chosen_idx;

    if (trick->cards_played == 0) {
        chosen_idx = pick_lead_card(file_hand, valid_indices, valid_count, trump_suit);
    } else {
        int win_idx = get_current_winning_index(trick, trump_suit);
        int current_winner_id = trick->player_ids[win_idx];
        Card winning_card = trick->cards[win_idx];

        if (current_winner_id == 0) {
            if (is_teammate_card_safe(trick, winning_card, trump_suit) || winning_card.rank >= KING) {
                chosen_idx = pick_lowest_valid(file_hand, valid_indices, valid_count, trump_suit);
            } else {
                int win_choice = pick_lowest_winning_card(file_hand, valid_indices, valid_count, winning_card, trump_suit);
                chosen_idx = (win_choice != -1) ? win_choice : pick_lowest_valid(file_hand, valid_indices, valid_count, trump_suit);
            }
        } else {
            int win_choice = pick_lowest_winning_card(file_hand, valid_indices, valid_count, winning_card, trump_suit);
            chosen_idx = (win_choice != -1) ? win_choice : pick_lowest_valid(file_hand, valid_indices, valid_count, trump_suit);
        }
    }

    Card chosen_card = file_hand[chosen_idx];

    if (!remove_partner_card_from_file(chosen_card)) {
        fprintf(stderr, "Warning: Failed to update %s after partner's move.\n", PARTNER_FILE);
    }

    for (int i = 0; i < partner->card_count; i++) {
        if (partner->hand[i].suit == chosen_card.suit && partner->hand[i].rank == chosen_card.rank) {
            remove_card_from_hand(partner, i);
            break;
        }
    }

    return chosen_card;
}

Card choose_opponent_card(Player *opponent, const Trick *trick, Suit trump_suit) {
    int valid_indices[HAND_SIZE];
    int valid_count = get_valid_moves(opponent->hand, opponent->card_count, trick, valid_indices);
    int chosen_idx;

    if (trick->cards_played == 0) {
        chosen_idx = pick_lead_card(opponent->hand, valid_indices, valid_count, trump_suit);
    } else {
        int win_idx = get_current_winning_index(trick, trump_suit);
        int current_winner_id = trick->player_ids[win_idx];
        Card winning_card = trick->cards[win_idx];
        int teammate_id = (opponent->id == 1) ? 3 : 1;

        if (current_winner_id == teammate_id) {
            if (is_teammate_card_safe(trick, winning_card, trump_suit) || winning_card.rank >= KING) {
                chosen_idx = pick_lowest_valid(opponent->hand, valid_indices, valid_count, trump_suit);
            } else {
                int win_choice = pick_lowest_winning_card(opponent->hand, valid_indices, valid_count, winning_card, trump_suit);
                chosen_idx = (win_choice != -1) ? win_choice : pick_lowest_valid(opponent->hand, valid_indices, valid_count, trump_suit);
            }
        } else {
            int win_choice = pick_lowest_winning_card(opponent->hand, valid_indices, valid_count, winning_card, trump_suit);
            chosen_idx = (win_choice != -1) ? win_choice : pick_lowest_valid(opponent->hand, valid_indices, valid_count, trump_suit);
        }
    }

    Card chosen_card = opponent->hand[chosen_idx];
    remove_card_from_hand(opponent, chosen_idx);
    return chosen_card;
}