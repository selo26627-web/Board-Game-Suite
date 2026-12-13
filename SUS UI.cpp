#include "SUS UI.h"
#include "Smart AI.h"

#include <iostream>
#include <sstream>
#include <string>

SUSConsoleUI::SUSConsoleUI(const SUSBoard& board)
    : sus_board(board) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2>
SUSConsoleUI::setup_players() {
    auto create_player = [this](char symbol)
        -> std::shared_ptr<bgf::Player<char>> {
        const std::string label = std::string("Player ") + symbol;
        const std::string name = prompt_player_name(label);
        const bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);

        case bgf::PlayerType::AI:
            return std::make_shared<SUSSmartPlayer>(name, symbol);

        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(
                name, symbol, bgf::PlayerType::HUMAN);
        }
        };

    return { create_player('S'), create_player('U') };
}

std::optional<bgf::Move<char>>
SUSConsoleUI::get_human_move(const bgf::Player<char>& player) {
    std::cout << player.get_name() << " (" << player.get_symbol()
        << "), enter row and column (0 to 2): ";

    std::string line;
    std::getline(std::cin >> std::ws, line);
    std::istringstream input(line);

    int row, col;
    char extra;

    if (!(input >> row >> col) || (input >> extra) ||
        !sus_board.in_bounds(row, col)) {
        return std::nullopt;
    }

    return bgf::Move<char>(row, col, player.get_symbol());
}

void SUSConsoleUI::display_board_matrix(
    const std::vector<std::vector<char>>& matrix) const {
    bgf::ConsoleUI<char>::display_board_matrix(matrix);

    std::cout << "Score | S: " << sus_board.get_score('S')
        << " | U: " << sus_board.get_score('U') << '\n';
}    void play_sus() {
    auto board = std::make_shared<SUSBoard>();
    auto ui = std::make_shared<SUSConsoleUI>(*board);
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}