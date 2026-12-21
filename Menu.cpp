#include <iostream>
#include <limits>
#include <memory>
#include "Menu.h"
#include "FourByFour_Game.h"
#include "Pyramid_Game.h"

void run_numerical_game();
void run_infinity_game();
void play_four_in_a_row();
void play_sus();
void run_memory_game();
void run_tic_tac_toe_5x5_game();
void run_word_tic_tac_toe_game();
void run_diamond_game();
void run_misere_game();

namespace {

    template <typename Board, typename ConsoleUI>
    void run_char_game() {
        auto board = std::make_shared<Board>();
        auto ui = std::make_shared<ConsoleUI>();
        auto players = ui->setup_players();

        bgf::GameEngine<char> game(board, players, ui);
        game.run();
    }

} 

void Menu::displayMenu() {
    std::cout << "====================================\n"
        << "     WELCOME TO BOARD GAME SUITE    \n"
        << "====================================\n\n";

    while (true) {
        std::cout << "============== GAME MENU ==============\n\n"
            << " 1. Numerical Game\n"
            << " 2. Infinity Tic-Tac-Toe\n"
            << " 3. Memory Tic-Tac-Toe\n"
            << " 4. Four by Four Tic-Tac-Toe\n"
            << " 5. Pyramid Tic-Tac-Toe\n"
            << " 6. Four-in-a-Row\n"
            << " 7. SUS\n"
            << " 8. 5x5 Tic-Tac-Toe\n"
            << " 9. Word Tic-Tac-Toe\n"
            << "10. Diamond Tic-Tac-Toe\n"
            << "11. Misere Tic-Tac-Toe\n"
            << " 0. Exit\n\n"
            << "=======================================\n"
            << "Enter your choice: ";

        int choice;
        if (!(std::cin >> choice)) {
            if (std::cin.eof()) {
                return;
            }

            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input! Please enter a number.\n\n";
            continue;
        }

        std::cout << '\n';

        switch (choice) {
        case 1:
            run_numerical_game();
            break;

        case 2:
            run_infinity_game();
            break;

        case 3:
            run_memory_game();
            break;

        case 4:
            run_char_game<FourByFourBoard, FourByFourConsoleUI>();
            break;

        case 5:
            run_char_game<PyramidBoard, PyramidConsoleUI>();
            break;

        case 6:
            play_four_in_a_row();
            break;

        case 7:
            play_sus();
            break;

        case 8:
            run_tic_tac_toe_5x5_game();
            break;

        case 9:
            run_word_tic_tac_toe_game();
            break;

        case 10:
            run_diamond_game();
            break;

        case 11:
            run_misere_game();
            break;

        case 0:
            std::cout << "Thank you for playing! :)\n";
            return;

        default:
            std::cout << "Wrong choice! Please select a game from the menu.\n\n";
            continue;
        }

        std::cout << "\nReturning to the main menu...\n\n";
    }
}

int main() {
    Menu menu;
    menu.displayMenu();
    return 0;
}
