#include "Pyramid_Game.h"
#include <iostream>
#include <limits>

// ==================== PyramidBoard ====================

// 3x5 grid. Everything starts as OUTSIDE, then the 9 pyramid cells are opened:
// 1 cell in row 0, 3 cells in row 1, 5 cells in row 2.
PyramidBoard::PyramidBoard()
    : bgf::Board<char>(3, 5, OUTSIDE) {
    board[0][2] = BLANK;
    for (int c = 1; c <= 3; ++c) board[1][c] = BLANK;
    for (int c = 0; c <= 4; ++c) board[2][c] = BLANK;
}

// A cell is playable if it is on the grid and not marked OUTSIDE.
bool PyramidBoard::is_playable(int x, int y) const {
    return in_bounds(x, y) && board[x][y] != OUTSIDE;
}

// True if symbol s has 3 consecutive marks in any direction. A line only counts
// if all 3 of its cells are inside the pyramid, so the lines are automatically:
// the middle row, 3 groups in the base row, the middle column and the 2 long diagonals.
bool PyramidBoard::has_line(char s) const {
    const int dx[4] = { 0, 1, 1, 1 };
    const int dy[4] = { 1, 0, 1, -1 };

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            for (int d = 0; d < 4; ++d) {
                int count = 0;
                for (int k = 0; k < 3; ++k) {
                    int x = i + k * dx[d];
                    int y = j + k * dy[d];
                    if (in_bounds(x, y) && board[x][y] == s) ++count;
                }
                if (count == 3) return true;
            }
        }
    }
    return false;
}

// Places a mark. Returns false for an invalid move so the engine asks again.
bool PyramidBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!is_playable(x, y) || board[x][y] != BLANK) return false;  // outside or occupied
    if (sym != 'X' && sym != 'O') return false;

    board[x][y] = sym;
    ++n_moves;
    return true;
}

// Removes a mark (used by AI search).
bool PyramidBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!is_playable(x, y) || board[x][y] == BLANK) return false;

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool PyramidBoard::is_win(const bgf::Player<char>& player) const {
    return has_line(player.get_symbol());
}

// The pyramid has 9 cells: if all are filled and nobody has a line, it is a draw.
bool PyramidBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !has_line(player.get_symbol());
}

std::unique_ptr<bgf::Board<char>> PyramidBoard::clone() const {
    return std::make_unique<PyramidBoard>(*this);
}

// All empty playable cells (used by RandomPlayer).
std::vector<bgf::Move<char>> PyramidBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) moves.emplace_back(i, j, symbol);
        }
    }
    return moves;
}

// ==================== PyramidConsoleUI ====================

PyramidConsoleUI::PyramidConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> PyramidConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            std::cout << "No smart AI for this game yet, using a random computer.\n";
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

// Reads a row (0 to 2) and a column (0 to 4). Cells marked '#' are rejected by the board.
std::optional<bgf::Move<char>> PyramidConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), enter row (0-2) and column (0-4): ";

    while (!(std::cin >> x >> y)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter two numbers: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}