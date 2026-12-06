# Omi Card Game (SE1012 - Programming Methodology)

A command-line implementation of the traditional Sri Lankan 4-player Omi card game written in C for Linux.

## Project Structure
- `main.c` – Entry point and interactive CLI menu
- `cards.h` / `cards.c` – Card/player structs, 32-card deck initialization, shuffling, and dealing
- `file_handling.h` / `file_handling.c` – File-based partner hand management (`partner_cards.txt`) and game logging (`game_log.txt`)
- `computer.h` / `computer.c` – Valid move generation, trump selection, and partner/opponent strategies
- `game.h` / `game.c` – Trick management, follow-suit validation, Omi scoring rules, and match flow
- `Makefile` – Build configuration for Linux (`gcc`)

## Build & Run (Linux)
```bash
make
./omi_game