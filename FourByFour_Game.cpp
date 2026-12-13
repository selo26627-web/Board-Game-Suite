#include "FourByFour_Game.h"
#include <cstdlib>
#include <iostream>
#include <limits>

// ==================== FourByFourBoard ====================

// Starting position (as in the assignment picture):
//   O X O X
//   . . . .
//   . . . .
//   X O X O
FourByFourBoard::FourByFourBoard()
    : bgf::Board<char>(4, 4, BLANK) {
    board[0] = { 'O', 'X', 'O', 'X' };
    board[3] = { 'X', 'O', 'X', 'O' };
}

// True if symbol s has 3 consecutive tokens in any of the 4 directions.
bool FourByFourBoard::has_line(char s) const {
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

// Moves a token. Returns false for an invalid move so the engine asks again.
bool FourByFourBoard::update_board(const bgf::Move<char>& move) {
    if (!move.has_origin()) return false;            // this game needs a "from" cell

    int tx = move.get_x();
    int ty = move.get_y();
    int fx = *move.get_from_x();
    int fy = *move.get_from_y();
    char sym = move.get_symbol();

    if (sym != 'X' && sym != 'O') return false;
    if (!in_bounds(tx, ty) || !in_bounds(fx, fy)) return false;
    if (board[fx][fy] != sym) return false;          // must move one of your own tokens
    if (board[tx][ty] != BLANK) return false;        // destination must be empty

    int distance = std::abs(tx - fx) + std::abs(ty - fy);
    if (distance != 1) return false;                 // one step, horizontal or vertical only

    board[fx][fy] = BLANK;
    board[tx][ty] = sym;
    ++n_moves;
    return true;
}

// Reverses a move (used by AI search): moves the token back to its origin.
bool FourByFourBoard::undo_move(const bgf::Move<char>& move) {
    if (!move.has_origin()) return false;

    int tx = move.get_x();
    int ty = move.get_y();
    int fx = *move.get_from_x();
    int fy = *move.get_from_y();

    if (!in_bounds(tx, ty) || !in_bounds(fx, fy)) return false;
    if (board[tx][ty] != move.get_symbol() || board[fx][fy] != BLANK) return false;

    board[tx][ty] = BLANK;
    board[fx][fy] = move.get_symbol();
    --n_moves;
    return true;
}

bool FourByFourBoard::is_win(const bgf::Player<char>& player) const {
    return has_line(player.get_symbol());
}

// Tokens can keep moving forever, so a draw only happens when the next player is
// completely blocked and cannot move.
bool FourByFourBoard::is_draw(const bgf::Player<char>& player) const {
    return !has_line(player.get_symbol()) &&
           get_valid_moves(opponent_of(player.get_symbol())).empty();
}

std::unique_ptr<bgf::Board<char>> FourByFourBoard::clone() const {
    return std::make_unique<FourByFourBoard>(*this);
}

// Every legal step of every token of the given symbol.
std::vector<bgf::Move<char>> FourByFourBoard::get_valid_moves(char symbol) const {
    const int dx[4] = { -1, 1, 0, 0 };
    const int dy[4] = { 0, 0, -1, 1 };

    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] != symbol) continue;
            for (int d = 0; d < 4; ++d) {
                int nx = i + dx[d];
                int ny = j + dy[d];
                if (in_bounds(nx, ny) && board[nx][ny] == BLANK) {
                    moves.emplace_back(nx, ny, symbol, i, j);
                }
            }
        }
    }
    return moves;
}

// ==================== FourByFourConsoleUI ====================

FourByFourConsoleUI::FourByFourConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FourByFourConsoleUI::setup_players() {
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

// Reads 4 numbers (0 to 3): the token's current cell, then the cell to move it to.
std::optional<bgf::Move<char>> FourByFourConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int fx, fy, tx, ty;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), enter: from_x from_y to_x to_y (0 to 3): ";

    auto in_range = [](int v) { return v >= 0 && v <= 3; };

    while (!(std::cin >> fx >> fy >> tx >> ty) ||
           !in_range(fx) || !in_range(fy) || !in_range(tx) || !in_range(ty)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter four numbers between 0 and 3: ";
    }

    return bgf::Move<char>(tx, ty, player.get_symbol(), fx, fy);
}