#ifndef FILE_HANDLING_H
#define FILE_HANDLING_H

#include "cards.h"

#define PARTNER_FILE "partner_cards.txt"
#define LOG_FILE "game_log.txt"

// Partner card file operations
int save_partner_cards(const Player *partner);
int load_partner_cards(Card cards[HAND_SIZE], int *count);
int remove_partner_card_from_file(Card played_card);

#endif