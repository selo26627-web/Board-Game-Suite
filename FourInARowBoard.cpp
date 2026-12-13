#include "FourInARowBoard.h"

FourInARowBoard::FourInARowBoard()
    : bgf::Board<char>(6, 7, BLANK) {}

int FourInARowBoard::find_drop_row(int column) const {
    if (column < 0 || column >= columns) {
        return -1;
    }

    for (int row = rows - 1; row >= 0; --row) {
        if (board[row][column] == BLANK) {
            return row;
        }
    }

    return -1;
}

bool FourInARowBoard::update_board(const bgf::Move<char>& move) {
    const char symbol = move.get_symbol();
    if (symbol != 'X' && symbol != 'O') {
        return false;
    }

    const int column = move.get_y();
    const int row = find_drop_row(column);
    if (row == -1) {
        return false;
    }

    board[row][column] = symbol;
    ++n_moves;
    return true;
}

bool FourInARowBoard::undo_move(const bgf::Move<char>& move) {
    const int column = move.get_y();
    const char symbol = move.get_symbol();
    if (column < 0 || column >= columns ||
        (symbol != 'X' && symbol != 'O')) {
        return false;
    }

    const int row = find_drop_row(column) + 1;
    if (row >= rows || board[row][column] != symbol) {
        return false;
    }

    board[row][column] = BLANK;
    --n_moves;
    return true;
}

bool FourInARowBoard::is_win(const bgf::Player<char>& player) const {
    const char symbol = player.get_symbol();
    if (symbol != 'X' && symbol != 'O') {
        return false;
    }

    constexpr int directions[][2] = {
        {0, 1}, {1, 0}, {1, 1}, {1, -1}
    };

    for (int row = 0; row < rows; ++row) {
        for (int column = 0; column < columns; ++column) {
            if (board[row][column] != symbol) {
                continue;
            }

            for (const auto& direction : directions) {
                const int dr = direction[0];
                const int dc = direction[1];

                if (in_bounds(row + 3 * dr, column + 3 * dc) &&
                    board[row + dr][column + dc] == symbol &&
                    board[row + 2 * dr][column + 2 * dc] == symbol &&
                    board[row + 3 * dr][column + 3 * dc] == symbol) {
                    return true;
                }
            }
        }
    }

    return false;
}

bool FourInARowBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == rows * columns && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> FourInARowBoard::clone() const {
    return std::make_unique<FourInARowBoard>(*this);
}

std::vector<bgf::Move<char>>
FourInARowBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    if (symbol != 'X' && symbol != 'O') {
        return moves;
    }

    for (int column = 0; column < columns; ++column) {
        const int row = find_drop_row(column);
        if (row != -1) {
            moves.emplace_back(row, column, symbol);
        }
    }

    return moves;
}