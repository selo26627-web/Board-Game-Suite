#pragma once

#include "FourInARowBoard.h"
#include <optional>
#include <string>

class FourInARowSmartPlayer : public bgf::Player<char> {
private:
    int minimax(FourInARowBoard& board, char turn, int depth) const;

public:
    FourInARowSmartPlayer(const std::string& name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};
