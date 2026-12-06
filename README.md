<img width="3168" height="1344" alt="Untitled Design (12)" src="https://github.com/user-attachments/assets/b1061e71-5745-413d-b206-e6898eae863c" />

# Omi Card Game in C

A command-line implementation of the traditional 4-player Omi card game written in C for Linux, developed for **SE1012: Programming Methodology** at SLIIT.

You play as **Player 1** teamed up with a computer-controlled partner (**Player 3**) against two computer opponents (**Players 2 and 4**).

## Features
- Standard 32-card Omi deck (`7` through `A` across Clubs, Diamonds, Hearts, and Spades) with Fisher-Yates shuffling
- Two-stage dealing (4 cards dealt first, trump suit selected, then the remaining 4 cards dealt)
- Rotating trump selection across deals (Player 1 starts on Deal 1, then rotates in turn order)
- Follow-suit validation and strict menu/card input checks (with `0` to quit a match cleanly)
- File-based partner hand management (`partner_cards.txt` is written each deal, read on Player 3's turn, and updated after each play)
- Full match logging to `game_log.txt` (trump selection, card plays, trick winners, deal outcomes, scores, and final result) with an in-game log viewer
- Official Omi scoring rules, including the 4–4 draw carry-over (next deal awards 2 points to the winner)

## Project Structure
```text
Omi-Game/
├── main.c            # Entry point, main menu, rules screen, and log viewer
├── cards.h / cards.c # Card and player structs, deck setup, shuffling, dealing, sorting, display
├── file_handling.h / file_handling.c # partner_cards.txt management and game_log.txt logging
├── computer.h / computer.c # Valid move generation, AI trump selection, partner & opponent strategies
├── game.h / game.c   # Deal loop, trick winner logic, human input validation, and Omi scoring
├── Makefile          # Linux build configuration (gcc -Wall -Wextra -std=c11)
└── .gitignore
How to Build and Run (Linux)
Make sure gcc and make are installed, then run:

Bash
make
./omi_game
To compile manually without make:

Bash
gcc -Wall -Wextra -std=c11 main.c cards.c file_handling.c computer.c game.c -o omi_game
./omi_game
To remove compiled build files:

Bash
make clean
Game Rules Summary
Teams: Team 1 = Player 1 (Human) & Player 3 (Computer Partner); Team 2 = Players 2 & 4 (Computer Opponents).

Card Ranking: 7 < 8 < 9 < 10 < J < Q < K < A.

Tricks: Each deal has 8 tricks. Players must follow the lead suit if they hold at least one card of that suit. The highest trump card wins the trick; if no trump is played, the highest card of the lead suit wins. The trick winner leads the next trick.

Scoring:

Winning team picked trump: +1 point

Winning team did not pick trump: +2 points

4–4 draw: 0 points, and the next deal becomes a special deal worth +2 points to whoever wins it

Match Win: First team to reach 10 points wins the match.

Runtime Files
partner_cards.txt — Created during each deal to store and update Player 3's remaining hand.

game_log.txt — Records all match activity and can be viewed from option [3] in the main menu.
