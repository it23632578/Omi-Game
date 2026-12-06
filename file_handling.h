#ifndef FILE_HANDLING_H
#define FILE_HANDLING_H

#include "cards.h"

#define PARTNER_FILE "partner_cards.txt"
#define LOG_FILE "game_log.txt"

// Partner card file operations
int save_partner_cards(const Player *partner);
int load_partner_cards(Card cards[HAND_SIZE], int *count);
int remove_partner_card_from_file(Card played_card);

// Game activity logging operations
void init_log_file(void);
void log_deal_start(int deal_num, const char *trump_selector, Suit trump_suit, int is_special_deal);
void log_card_play(int trick_num, const char *player_name, Card card);
void log_trick_winner(int trick_num, const char *winner_name, int team);
void log_deal_result(int deal_num, int t1_tricks, int t2_tricks, int points_awarded,
                     int winning_team, int t1_score, int t2_score);
void log_match_result(int winning_team, int t1_score, int t2_score);
void view_log_file(void);

#endif