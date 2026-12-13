#pragma once

#include "BoardGame_Framework.h"
#include <string>
#include <optional>

class SmartWordPlayer : public bgf::Player<char> {
public:
    SmartWordPlayer(const std::string& name, char symbol)
        : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {
    }

    std::optional<bgf::Move<char>> choose_move() override;
};
