#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <vector>

// 4x4 Tic-Tac-Toe: each player has 4 tokens on a 4x4 board.
// A turn moves ONE of your tokens one step up/down/left/right into an empty cell.
// The first player to align 3 of his tokens (row, column or diagonal) wins.
// Extends the framework (bgf::Board) without modifying BoardGame_Framework.h.
class FourByFourBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';

    bool has_line(char s) const;                      // 3 consecutive tokens of symbol s
    static char opponent_of(char s) { return s == 'X' ? 'O' : 'X'; }

public:
    FourByFourBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

// Console UI: player setup and reading a token move (from cell -> to cell).
class FourByFourConsoleUI : public bgf::ConsoleUI<char> {
public:
    FourByFourConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};