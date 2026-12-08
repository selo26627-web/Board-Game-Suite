#include "BoardGame_Framework.h"
#include "NumericalUI.h"
#include "NumericalBoard.h"

#include <iostream>
#include <sstream>
#include <string>

std::array<std::shared_ptr<bgf::Player<int>>, 2>
NumericalUI::setup_players()
{
    std::array<std::shared_ptr<bgf::Player<int>>, 2> players;

    for (int i = 0; i < 2; ++i) {
        const std::string label = "Player " + std::to_string(i + 1);
        const std::string name = prompt_player_name(label);
        const bgf::PlayerType type = prompt_player_type(label);
        const int symbol = i + 1;

        switch (type) {
        case bgf::PlayerType::HUMAN:
            players[i] = std::make_shared<bgf::Player<int>>(name, symbol, type);
            break;

        case bgf::PlayerType::RANDOM:
            players[i] = std::make_shared<bgf::RandomPlayer<int>>(name, symbol);
            break;

        case bgf::PlayerType::AI:
            std::cout << "AI is not implemented. Using Random Player instead." << std::endl;
            players[i] = std::make_shared<bgf::RandomPlayer<int>>(name, symbol);
            break;
        }
    }

    return players;
}

std::optional<bgf::Move<int>> NumericalUI::get_human_move(
    const bgf::Player<int>& player)
{
    std::cout << player.get_name()
        << ", enter row (0-2), column (0-2), and number: ";

    std::string line;
    if (!std::getline(std::cin >> std::ws, line)) {
        return std::nullopt;
    }

    std::istringstream input(line);
    int row, column, number;
    char extra;

    if (!(input >> row >> column >> number) || (input >> extra)) {
        return std::nullopt;
    }

    return bgf::Move<int>(row, column, number);
}
void run_numerical_game()
{
    auto board = std::make_shared<NumericalBoard>();
    auto ui = std::make_shared<NumericalUI>();
    auto players = ui->setup_players();

    bgf::GameEngine<int> engine(board, players, ui);
    engine.run();
}
