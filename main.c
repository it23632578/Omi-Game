#include "game.h"
#include "file_handling.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

static void display_rules(void) {
    printf("\n========================================\n");
    printf("             HOW TO PLAY OMI\n");
    printf("========================================\n");
    printf("1. Teams: Player 1 (You) & Player 3 (Partner) = Team 1.\n");
    printf("          Player 2 & Player 4 (Opponents)     = Team 2.\n");
    printf("2. Deck:  32 cards (7, 8, 9, 10, J, Q, K, A in 4 suits).\n");
    printf("          Ranking: 7 < 8 < 9 < 10 < J < Q < K < A.\n");
    printf("3. Deal:  4 cards are dealt first; the trump selector chooses the\n");
    printf("          trump suit, then the remaining 4 cards are dealt.\n");
    printf("4. Play:  You must follow the lead suit if you hold one.\n");
    printf("          Highest trump wins the trick; otherwise highest card of\n");
    printf("          the lead suit wins. Trick winner leads the next trick.\n");
    printf("5. Score: Majority of 8 tricks wins the deal.\n");
    printf("          - Trump team wins: +1 point\n");
    printf("          - Non-trump team wins: +2 points\n");
    printf("          - 4-4 Draw: 0 points; next deal awards +2 points to winner\n");
    printf("6. Match: First team to reach 10 points wins the match.\n");
    printf("          Enter 0 during a match to abandon and return to menu.\n");
    printf("========================================\n");
}

static void display_menu(void) {
    printf("\n========================================\n");
    printf("            OMI CARD GAME\n");
    printf("========================================\n");
    printf("  [1] Start New Match\n");
    printf("  [2] How to Play (Rules)\n");
    printf("  [3] View Last Game Log\n");
    printf("  [4] Exit\n");
    printf("========================================\n");
}

int main(void) {
    srand((unsigned int)time(NULL));

    char buffer[64];
    int choice = 0;
    char extra;

    while (1) {
        display_menu();
        printf("Enter your choice (1-4): ");

        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            printf("\nExiting Omi Game.\n");
            break;
        }
        if (sscanf(buffer, "%d %c", &choice, &extra) != 1) {
            printf("Invalid input. Please enter a whole number between 1 and 4.\n");
            continue;
        }

        switch (choice) {
            case 1:
                start_match();
                break;
            case 2:
                display_rules();
                break;
            case 3:
                view_log_file();
                break;
            case 4:
                printf("\nThanks for playing Omi. Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice. Please select 1, 2, 3, or 4.\n");
                break;
        }
    }

    return 0;
}