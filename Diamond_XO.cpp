#include "Diamond_XO.h"
#include <cstdlib>
#include <iostream>
#include <limits>

DiamondBoard::DiamondBoard()
    : bgf::Board<char>(SIZE, SIZE, DEAD) {
    const int mid = SIZE / 2;
    for (int r = 0; r < SIZE; ++r) {
        for (int c = 0; c < SIZE; ++c) {
            if (std::abs(r - mid) + std::abs(c - mid) <= mid) {
                board[r][c] = BLANK;   // inside the diamond
            }
        }
    }
}

bool DiamondBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    // Dead cells hold DEAD, not BLANK, so they are rejected here too (unplayable)
    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = move.get_symbol();
    ++n_moves;
    return true;
}

std::vector<DiamondBoard::Line> DiamondBoard::find_lines(char s, int len) const {
    static const int dr[] = { 0, 1, 1, 1 };
    static const int dc[] = { 1, 0, 1, -1 };

    std::vector<Line> out;
    for (int r = 0; r < SIZE; ++r) {
        for (int c = 0; c < SIZE; ++c) {
            for (int d = 0; d < 4; ++d) {
                Line line;
                line.dir = d;
                bool ok = true;
                for (int k = 0; k < len && ok; ++k) {
                    int rr = r + dr[d] * k;
                    int cc = c + dc[d] * k;
                    ok = in_bounds(rr, cc) && board[rr][cc] == s;
                    if (ok) line.cells.push_back(rr * SIZE + cc);
                }
                if (ok) out.push_back(std::move(line));
            }
        }
    }
    return out;
}

bool DiamondBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    auto threes = find_lines(s, 3);
    if (threes.empty()) return false;
    auto fours = find_lines(s, 4);

    for (const auto& a : threes) {
        for (const auto& b : fours) {
            if (a.dir == b.dir) continue;          // must be different directions

            int shared = 0;                         // may share at most one mark
            for (int p : a.cells)
                for (int q : b.cells)
                    if (p == q) ++shared;

            if (shared <= 1) return true;
        }
    }
    return false;
}

bool DiamondBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == CELLS && !is_win(player);
}

std::vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}


DiamondConsoleUI::DiamondConsoleUI()
    : bgf::ConsoleUI<char>(2) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            // No smart AI for this game so use Random
            std::cout << "AI is not implemented. Using Random Player instead.\n";
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return { create_player("Player X", 'X'), create_player("Player O", 'O') };
}

std::optional<bgf::Move<char>> DiamondConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int row, col;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), enter row and column (0 to 6): ";

    if (!(std::cin >> row >> col)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(row, col, player.get_symbol());
}

void run_diamond_game() {
    auto ui = std::make_shared<DiamondConsoleUI>();
    auto board = std::make_shared<DiamondBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

int main() {
    run_diamond_game();
}
