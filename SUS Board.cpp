#include "SUS Board.h"

SUSBoard::SUSBoard() : bgf::Board<char>(3, 3, BLANK) {}

int SUSBoard::get_score(char symbol) const {
    if (symbol == 'S') {
        return score_s;
    }
    if (symbol == 'U') {
        return score_u;
    }
    return 0;
}

int SUSBoard::count_sequences() const {
    auto is_sus = [](char first, char middle, char last) {
        return first == 'S' && middle == 'U' && last == 'S';
        };

    int count = 0;

    for (int i = 0; i < 3; ++i) {
        count += is_sus(board[i][0], board[i][1], board[i][2]);
        count += is_sus(board[0][i], board[1][i], board[2][i]);
    }

    count += is_sus(board[0][0], board[1][1], board[2][2]);
    count += is_sus(board[0][2], board[1][1], board[2][0]);

    return count;
}

bool SUSBoard::update_board(const bgf::Move<char>& move) {
    const int row = move.get_x();
    const int col = move.get_y();
    const char symbol = move.get_symbol();

    if ((symbol != 'S' && symbol != 'U') ||
        !in_bounds(row, col) || board[row][col] != BLANK) {
        return false;
    }

    const int before = count_sequences();
    board[row][col] = symbol;
    const int points = count_sequences() - before;

    if (symbol == 'S') {
        score_s += points;
    }
    else {
        score_u += points;
    }

    ++n_moves;
    return true;
}

bool SUSBoard::undo_move(const bgf::Move<char>& move) {
    const int row = move.get_x();
    const int col = move.get_y();
    const char symbol = move.get_symbol();

    if ((symbol != 'S' && symbol != 'U') ||
        !in_bounds(row, col) || board[row][col] != symbol) {
        return false;
    }

    const int before = count_sequences();
    board[row][col] = BLANK;
    const int points_removed = before - count_sequences();

    if (symbol == 'S') {
        score_s -= points_removed;
    }
    else {
        score_u -= points_removed;
    }

    --n_moves;
    return true;
}

bool SUSBoard::is_win(const bgf::Player<char>& player) const {
    if (n_moves != rows * columns) {
        return false;
    }

    const char symbol = player.get_symbol();
    return (symbol == 'S' && score_s > score_u) ||
        (symbol == 'U' && score_u > score_s);
}

bool SUSBoard::is_lose(const bgf::Player<char>& player) const {
    if (n_moves != rows * columns) {
        return false;
    }

    const char symbol = player.get_symbol();
    return (symbol == 'S' && score_s < score_u) ||
        (symbol == 'U' && score_u < score_s);
}

bool SUSBoard::is_draw(const bgf::Player<char>&) const {
    return n_moves == rows * columns && score_s == score_u;
}

std::unique_ptr<bgf::Board<char>> SUSBoard::clone() const {
    return std::make_unique<SUSBoard>(*this);
}

std::vector<bgf::Move<char>> SUSBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    if (symbol != 'S' && symbol != 'U') {
        return moves;
    }

    for (int row = 0; row < rows; ++row) {
        for (int col = 0; col < columns; ++col) {
            if (board[row][col] == BLANK) {
                moves.emplace_back(row, col, symbol);
            }
        }
    }

    return moves;
}