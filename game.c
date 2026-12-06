#include "game.h"
#include "file_handling.h"
#include <stdio.h>
#include <string.h>

static int read_int_in_range(const char *prompt, int min, int max, int *out_value) {
    char buffer[64];
    int value;
    char extra;

    while (1) {
        printf("%s", prompt);
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            return 0;
        }
        if (sscanf(buffer, "%d %c", &value, &extra) == 1 && value >= min && value <= max) {
            *out_value = value;
            return 1;
        }
        printf("Invalid input. Please enter a whole number between %d and %d.\n", min, max);
    }
}

void init_game(GameState *game) {
    const char *names[NUM_PLAYERS] = {
        "Player 1 (You)",
        "Player 2 (Opponent 1)",
        "Player 3 (Partner)",
        "Player 4 (Opponent 2)"
    };
    const int teams[NUM_PLAYERS] = {1, 2, 1, 2};

    for (int i = 0; i < NUM_PLAYERS; i++) {
        snprintf(game->players[i].name, sizeof(game->players[i].name), "%s", names[i]);
        game->players[i].id = i;
        game->players[i].team = teams[i];
        game->players[i].card_count = 0;
    }

    game->team1_score = 0;
    game->team2_score = 0;
    game->deal_number = 1;
    game->trump_selector_id = 0;
    game->is_special_deal = 0;
}

int select_trump(GameState *game, Suit *out_trump) {
    int selector_id = game->trump_selector_id;
    Player *selector = &game->players[selector_id];

    if (selector_id == 0) {
        printf("\nYou are selecting the Trump Suit for Deal %d.\n", game->deal_number);
        display_hand(selector);
        printf("\nChoose Trump Suit (or 0 to quit match):\n");
        printf("  [1] Clubs\n");
        printf("  [2] Diamonds\n");
        printf("  [3] Hearts\n");
        printf("  [4] Spades\n");

        int choice = 0;
        if (!read_int_in_range("Enter suit number (1-4, or 0 to quit): ", 0, 4, &choice) || choice == 0) {
            return 0;
        }
        *out_trump = (Suit)(choice - 1);
        return 1;
    } else {
        *out_trump = computer_select_trump(selector);
        printf("\n%s selected %s as the Trump Suit for Deal %d.\n",
               selector->name, suit_to_string(*out_trump), game->deal_number);
        return 1;
    }
}

int get_human_card_choice(const Player *human, const Trick *trick, Suit trump_suit) {
    int valid_indices[HAND_SIZE];
    int valid_count = get_valid_moves(human->hand, human->card_count, trick, valid_indices);

    printf("\n[Trump Suit: %s]", suit_to_string(trump_suit));
    if (trick->cards_played > 0) {
        printf(" | [Lead Suit: %s]", suit_to_string(trick->lead_suit));
    } else {
        printf(" | [You lead this trick]");
    }
    printf("\n");

    display_hand(human);

    while (1) {
        int choice = 0;
        if (!read_int_in_range("Select a card number to play (or 0 to quit match): ",
                               0, human->card_count, &choice) || choice == 0) {
            return -1;
        }

        int idx = choice - 1;
        for (int i = 0; i < valid_count; i++) {
            if (valid_indices[i] == idx) {
                return idx;
            }
        }

        printf("Invalid move! You must follow the lead suit (%s) because you have one in your hand.\n",
               suit_to_string(trick->lead_suit));
    }
}

int determine_trick_winner(const Trick *trick, Suit trump_suit) {
    int win_idx = get_current_winning_index(trick, trump_suit);
    if (win_idx < 0) {
        return -1;
    }
    return trick->player_ids[win_idx];
}

void update_scores(GameState *game, int t1_tricks, int t2_tricks, int trump_team) {
    printf("\n========================================\n");
    printf("Deal %d Complete! Tricks -> Team 1: %d | Team 2: %d\n",
           game->deal_number, t1_tricks, t2_tricks);

    if (t1_tricks == 4 && t2_tricks == 4) {
        printf("Result: DRAW! No points awarded. Next deal is a SPECIAL 2-point deal!\n");
        game->is_special_deal = 1;
        log_deal_result(game->deal_number, t1_tricks, t2_tricks, 0, 0,
                        game->team1_score, game->team2_score);
    } else {
        int winning_team = (t1_tricks > t2_tricks) ? 1 : 2;
        int points;

        if (game->is_special_deal) {
            points = 2;
            game->is_special_deal = 0;
        } else if (winning_team == trump_team) {
            points = 1;
        } else {
            points = 2;
        }

        if (winning_team == 1) {
            game->team1_score += points;
        } else {
            game->team2_score += points;
        }

        printf("Result: Team %d wins Deal %d and earns %d point(s)!\n",
               winning_team, game->deal_number, points);
        log_deal_result(game->deal_number, t1_tricks, t2_tricks, points, winning_team,
                        game->team1_score, game->team2_score);
    }

    printf("Match Score -> Team 1: %d | Team 2: %d (First to %d wins)\n",
           game->team1_score, game->team2_score, TARGET_SCORE);
    printf("========================================\n");
}

int play_deal(GameState *game) {
    Card deck[DECK_SIZE];
    char card_str[32];

    printf("\n========================================\n");
    printf("             DEAL %d", game->deal_number);
    if (game->is_special_deal) {
        printf(" (SPECIAL 2-POINT DEAL)");
    }
    printf("\n========================================\n");

    for (int i = 0; i < NUM_PLAYERS; i++) {
        game->players[i].card_count = 0;
    }

    init_deck(deck);
    shuffle_deck(deck);

    deal_cards(deck, game->players, 0, 4);
    sort_hand(&game->players[0]);

    Suit trump_suit = CLUBS;
    if (!select_trump(game, &trump_suit)) {
        return 0;
    }
    int trump_team = game->players[game->trump_selector_id].team;

    deal_cards(deck, game->players, 16, 4);
    sort_hand(&game->players[0]);

    if (!save_partner_cards(&game->players[2])) {
        fprintf(stderr, "Warning: Could not save partner cards to %s.\n", PARTNER_FILE);
    }
    log_deal_start(game->deal_number, game->players[game->trump_selector_id].name,
                   trump_suit, game->is_special_deal);

    int t1_tricks = 0;
    int t2_tricks = 0;
    int leader = game->trump_selector_id;

    for (int trick_num = 1; trick_num <= HAND_SIZE; trick_num++) {
        Trick trick = { .cards_played = 0, .lead_suit = CLUBS };

        printf("\n--- Trick %d of %d (Trump: %s) ---\n",
               trick_num, HAND_SIZE, suit_to_string(trump_suit));

        for (int turn = 0; turn < NUM_PLAYERS; turn++) {
            int p_id = (leader + turn) % NUM_PLAYERS;
            Player *current = &game->players[p_id];
            Card played;

            if (p_id == 0) {
                int idx = get_human_card_choice(current, &trick, trump_suit);
                if (idx == -1) {
                    return 0;
                }
                played = current->hand[idx];
                remove_card_from_hand(current, idx);
            } else if (p_id == 2) {
                played = choose_partner_card(current, &trick, trump_suit);
            } else {
                played = choose_opponent_card(current, &trick, trump_suit);
            }

            if (turn == 0) {
                trick.lead_suit = played.suit;
            }
            trick.cards[trick.cards_played] = played;
            trick.player_ids[trick.cards_played] = p_id;
            trick.cards_played++;

            format_card(played, card_str, sizeof(card_str));
            printf("  %s played: %s\n", current->name, card_str);
            log_card_play(trick_num, current->name, played);
        }

        int winner_id = determine_trick_winner(&trick, trump_suit);
        Player *winner = &game->players[winner_id];

        if (winner->team == 1) {
            t1_tricks++;
        } else {
            t2_tricks++;
        }

        printf("  >> Trick %d Winner: %s (Team %d)\n", trick_num, winner->name, winner->team);
        log_trick_winner(trick_num, winner->name, winner->team);

        leader = winner_id;
    }

    update_scores(game, t1_tricks, t2_tricks, trump_team);

    game->deal_number++;
    game->trump_selector_id = (game->trump_selector_id + 1) % NUM_PLAYERS;
    return 1;
}

void start_match(void) {
    GameState game;
    init_game(&game);
    init_log_file();

    printf("\nStarting a new Omi match! Team 1 (You & Partner) vs Team 2 (Opponents)\n");

    while (game.team1_score < TARGET_SCORE && game.team2_score < TARGET_SCORE) {
        if (!play_deal(&game)) {
            printf("\nMatch abandoned. Returning to main menu.\n");
            log_match_abandoned(game.deal_number, game.team1_score, game.team2_score);
            return;
        }
    }

    int winning_team = (game.team1_score >= TARGET_SCORE) ? 1 : 2;
    printf("\n****************************************\n");
    printf("  MATCH OVER! TEAM %d WINS THE MATCH!\n", winning_team);
    printf("  Final Score -> Team 1: %d | Team 2: %d\n", game.team1_score, game.team2_score);
    printf("****************************************\n");

    log_match_result(winning_team, game.team1_score, game.team2_score);
}