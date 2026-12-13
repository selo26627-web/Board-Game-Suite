#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>

class FourInARowConsoleUI : public bgf::ConsoleUI<char> {
public:
    std::array<std::shared_ptr<bgf::Player<char>>, 2>
        setup_players() override;

    std::optional<bgf::Move<char>>
        get_human_move(const bgf::Player<char>& player) override;
};

void play_four_in_a_row();

