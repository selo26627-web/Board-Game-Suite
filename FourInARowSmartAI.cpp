#include "FourInARowSmartAI.h"

#include <algorithm>
#include <limits>

namespace {
    constexpr int SEARCH_DEPTH = 5;
    constexpr int WIN_SCORE = 10000;
    constexpr int LINE_SCORE[] = { 0, 1, 8, 50, 0 };
    constexpr int DIRECTIONS[][2] = {
        {0, 1}, {1, 0}, {1, 1}, {1, -1}
    };

    char other_symbol(char symbol) {
        return symbol == 'X' ? 'O' : 'X';
    }

    int evaluate_board(const FourInARowBoard& board, char my_symbol) {
        const char opponent = other_symbol(my_symbol);
        int score = 0;

        for (int row = 0; row < board.get_rows(); ++row) {
            for (int col = 0; col < board.get_columns(); ++col) {
                for (const auto& direction : DIRECTIONS) {
                    const int dr = direction[0];
                    const int dc = direction[1];

                    if (!board.in_bounds(row + 3 * dr, col + 3 * dc)) {
                        continue;
                    }

                    int mine = 0;
                    int theirs = 0;

                    for (int step = 0; step < 4; ++step) {
                        const char cell = board.get_cell(
                            row + step * dr, col + step * dc);
                        mine += (cell == my_symbol);
                        theirs += (cell == opponent);
                    }

                    if (theirs == 0) {
                        score += LINE_SCORE[mine];
                    }
                    if (mine == 0) {
                        score -= LINE_SCORE[theirs];
                    }
                }
            }
        }

        return score;
    }
}

FourInARowSmartPlayer::FourInARowSmartPlayer(
    const std::string& name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {}

std::optional<bgf::Move<char>> FourInARowSmartPlayer::choose_move() {
    const auto* live_board = get_board_ptr();
    if (!live_board) {
        return std::nullopt;
    }

    auto board_copy = live_board->clone();
    auto* simulation = dynamic_cast<FourInARowBoard*>(board_copy.get());
    if (!simulation) {
        return std::nullopt;
    }

    const char my_symbol = get_symbol();
    std::optional<bgf::Move<char>> best_move;
    int best_score = std::numeric_limits<int>::lowest();

    for (const auto& move : simulation->get_valid_moves(my_symbol)) {
        simulation->update_board(move);
        const int score = minimax(
            *simulation, other_symbol(my_symbol), SEARCH_DEPTH - 1);
        simulation->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}

int FourInARowSmartPlayer::minimax(
    FourInARowBoard& board, char turn, int depth) const {
    const char my_symbol = get_symbol();

    const bgf::Player<char> previous_player(
        "", other_symbol(turn), bgf::PlayerType::HUMAN);

    if (board.is_win(previous_player)) {
        return previous_player.get_symbol() == my_symbol
            ? WIN_SCORE + depth
            : -WIN_SCORE - depth;
    }

    if (board.get_n_moves() == board.get_rows() * board.get_columns()) {
        return 0;
    }

    if (depth == 0) {
        return evaluate_board(board, my_symbol);
    }

    const bool my_turn = turn == my_symbol;
    int best_score = my_turn
        ? std::numeric_limits<int>::lowest()
        : std::numeric_limits<int>::max();

    for (const auto& move : board.get_valid_moves(turn)) {
        board.update_board(move);
        const int score = minimax(board, other_symbol(turn), depth - 1);
        board.undo_move(move);

        if (my_turn) {
            best_score = std::max(best_score, score);
        }
        else {
            best_score = std::min(best_score, score);
        }
    }

    return best_score;
}