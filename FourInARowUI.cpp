#include "FourInARowUI.h"
#include "FourInARowBoard.h"
#include "FourInARowSmartAI.h"

#include <iostream>
#include <sstream>
#include <string>

std::array<std::shared_ptr<bgf::Player<char>>, 2>
FourInARowConsoleUI::setup_players() {
    auto create_player = [this](char symbol)
        -> std::shared_ptr<bgf::Player<char>> {
        const std::string label = std::string("Player ") + symbol;
        const std::string name = prompt_player_name(label);
        const bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);

        case bgf::PlayerType::AI:
            return std::make_shared<FourInARowSmartPlayer>(name, symbol);

        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(
                name, symbol, bgf::PlayerType::HUMAN);
        }
        };

    return { create_player('X'), create_player('O') };
}

std::optional<bgf::Move<char>>
FourInARowConsoleUI::get_human_move(const bgf::Player<char>& player) {
    std::cout << player.get_name() << " (" << player.get_symbol()
        << "), enter column (0 to 6): ";

    std::string line;
    std::getline(std::cin >> std::ws, line);
    std::istringstream input(line);

    int column;
    char extra;
    if (!(input >> column) || (input >> extra) ||
        column < 0 || column > 6) {
        return std::nullopt;
    }

    return bgf::Move<char>(0, column, player.get_symbol());
}

void play_four_in_a_row() {
    auto board = std::make_shared<FourInARowBoard>();
    auto ui = std::make_shared<FourInARowConsoleUI>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}