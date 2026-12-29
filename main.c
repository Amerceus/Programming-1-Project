#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "input.h"
#include "game.h"
#include "storage.h"
#include "queries.h"
#include "definitions.h" 

void print_banner(void) {
    printf(COLOR_YELLOW);
    printf("==================================================\n");
    printf("          CONNECT 4 - TOURNAMENT EDITION\n");
    printf("==================================================\n");
    printf(COLOR_RESET);}

void print_main_menu(void) {
    printf("\n                " COLOR_CYAN "--- MAIN MENU ---" COLOR_RESET "\n\n");
    printf(COLOR_BLUE " [1] " COLOR_RESET "New Game: Player 1 vs. Player 2 (PvP)\n");
    printf(COLOR_BLUE " [2] " COLOR_RESET "New Game: Player 1 vs. Computer (PvC)\n");
    printf(COLOR_BLUE " [3] " COLOR_RESET "Load Saved Game (Enter Game ID)\n");
    printf(COLOR_BLUE " [4] " COLOR_RESET "Leaderboard & Match History Queries\n");
    printf(COLOR_BLUE " [5] " COLOR_RESET "How to Play & Scoring Rules\n");
    printf(COLOR_BLUE " [6] " COLOR_RESET "Exit Game\n\n");}

void print_how_to_play(void) {
    clear_screen();
    printf(COLOR_YELLOW "--- HOW TO PLAY ---" COLOR_RESET "\n\n");
    printf("- Player 1 is X. Player 2 (or the Computer) is O.\n");
    printf("- On your turn, choose a column from 1 to 7.\n");
    printf("- Your piece falls to the lowest empty cell.\n");
    printf("- The game ends when all 42 cells are full.\n");
    printf("- The player with the highest score wins.\n\n");
    printf(COLOR_YELLOW "--- SCORING (row, column or diagonal) ---" COLOR_RESET "\n\n");
    printf("  4 in a row = 100 points\n");
    printf("  5 in a row = 150 points\n");
    printf("  6 in a row = 200 points\n");
    printf("  7 in a row = 250 points\n\n");
    printf(COLOR_YELLOW "--- COMMANDS DURING A GAME ---" COLOR_RESET "\n\n");
    printf("  1-7 Drop    U Undo    R Redo\n");
    printf("  N Restart   S Save    Q Quit\n");
    pause_screen();}

void start_new_game(int mode) {
    GameState game = {0};
    clear_screen();
    newgame(&game, mode);
    playing(&game);}

void load_old_game(void){
    GameState game = {0};
    clear_screen();
    if (!storage_has_saved_games()) {
        print_error("No saved games found!");
        pause_screen();
        return;
    }
    int gameId = read_int("Enter Game ID to load (1000-9999): ", MIN_GAME_ID, MAX_GAME_ID);
    if (storage_game_id_finished(gameId)) {
        printf(COLOR_RED "Error: Game ID #%d has already finished and cannot be loaded." COLOR_RESET "\n", gameId);
        pause_screen();
    } else if (storage_load_game(gameId, &game) == 0) {
        playing(&game);
    } else {
        print_error("Error: No saved game found with that Game ID.");
        pause_screen();
    }}

int main() {
    int choice = 0;
    console_startup();
    srand((unsigned int)time(NULL));   
    while (choice != 6) {
        clear_screen();
        print_banner();
        print_main_menu();
        choice = read_int(COLOR_YELLOW "Please select an option [1-6]: " COLOR_RESET , 1, 6);

        switch (choice) {
            case 1: start_new_game(MODE_PVP); break;
            case 2: start_new_game(MODE_PVC); break;
            case 3: load_old_game();          break;
            case 4: leaderboardMenu();        break;
            case 5: print_how_to_play();      break;
            case 6:
                    clear_screen();
                    print_success("Thanks for playing. Goodbye!");
                    end_screen();             break;
        }}
    return 0;}
