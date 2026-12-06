#ifndef GAME_H
#define GAME_H

#include "cards.h"
#include "computer.h"

#define TARGET_SCORE 10

typedef struct {
    Player players[NUM_PLAYERS];
    int team1_score;
    int team2_score;
    int deal_number;
    int trump_selector_id; // Starts at 0 (Player 1), rotates each deal
    int is_special_deal;   // 1 if previous deal ended in a 4-4 draw
} GameState;

void init_game(GameState *game);
Suit select_trump(GameState *game);
int get_human_card_choice(const Player *human, const Trick *trick, Suit trump_suit);
int determine_trick_winner(const Trick *trick, Suit trump_suit);
void update_scores(GameState *game, int t1_tricks, int t2_tricks, int trump_team);
void play_deal(GameState *game);
void start_match(void);

#endif