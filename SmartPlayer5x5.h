#pragma once

#include "BoardGame_Framework.h"
#include <memory>
#include <optional>
#include <vector>
#include <limits>

class SmartPlayer5x5 : public bgf::Player<char> {
private:
    int max_depth;

    int evaluate_board(const bgf::Board<char>& board) const;

    int count_sequences(
        const bgf::Board<char>& board,
        char symbol
    ) const;

    int minimax(
        bgf::Board<char>& board,
        int depth,
        char current_symbol,
        int alpha,
        int beta
    ) const;

public:
    SmartPlayer5x5(
        std::string name,
        char symbol,
        int depth = 3
    );

    std::optional<bgf::Move<char>> choose_move() override;
};

