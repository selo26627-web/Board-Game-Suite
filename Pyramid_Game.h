#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <vector>

// Pyramid Tic-Tac-Toe: a pyramid with 1 cell on top, 3 in the middle and 5 at the base.
// It is stored in a 3x5 grid; cells outside the pyramid are marked '#'.
//
//   column:   0 1 2 3 4
//   row 0:        . 
//   row 1:      . . .
//   row 2:    . . . . .
//
// The first player to align 3 marks (horizontally, vertically or diagonally) wins.
// Extends the framework (bgf::Board) without modifying BoardGame_Framework.h.
class PyramidBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';    // empty playable cell
    static constexpr char OUTSIDE = '#';  // cell that is not part of the pyramid

    bool is_playable(int x, int y) const;   // true if (x, y) is inside the pyramid
    bool has_line(char s) const;            // 3 consecutive marks of symbol s

public:
    PyramidBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

// Console UI: player setup and reading a (row, column) move.
class PyramidConsoleUI : public bgf::ConsoleUI<char> {
public:
    PyramidConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};