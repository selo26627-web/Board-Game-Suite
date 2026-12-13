#pragma once

#include "SUS Board.h"
#include <optional>
#include <string>

class SUSSmartPlayer : public bgf::Player<char> {
private:
    int minimax(SUSBoard& board, char turn) const;

public:
    SUSSmartPlayer(const std::string& name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};
