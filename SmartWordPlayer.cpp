
#include "SmartWordPlayer.h"
#include <vector>
#include <random>
#include <limits>

namespace {

    int minimax(
        const bgf::Board<char>& board,
        const bgf::Player<char>& ai,
        int depth,
        bool maximizing,
        bool last_move_by_ai
    ) {
        if (board.is_win(ai)) {
            return last_move_by_ai ? 1000 + depth : -1000 - depth;
        }

        if (board.is_draw(ai)) {
            return 0;
        }

        if (depth == 0) {
            return 0;
        }

        auto moves = board.get_valid_moves(ai.get_symbol());

        if (moves.empty()) {
            return 0;
        }

        int best_score = maximizing
            ? std::numeric_limits<int>::min()
            : std::numeric_limits<int>::max();

        for (const auto& move : moves) {
            auto next_board = board.clone();

            if (!next_board) {
                continue;
            }

            if (!next_board->update_board(move)) {
                continue;
            }

            int score = minimax(
                *next_board,
                ai,
                depth - 1,
                !maximizing,
                !last_move_by_ai
            );

            if (maximizing) {
                best_score = std::max(best_score, score);
            }
            else {
                best_score = std::min(best_score, score);
            }
        }

        return best_score;
    }

}

std::optional<bgf::Move<char>> SmartWordPlayer::choose_move() {

    const bgf::Board<char>* current_board = get_board_ptr();

    if (!current_board) {
        return std::nullopt;
    }

    auto moves = current_board->get_valid_moves(get_symbol());

    if (moves.empty()) {
        return std::nullopt;
    }

    int best_score = std::numeric_limits<int>::min();

    std::vector<bgf::Move<char>> best_moves;

    for (const auto& move : moves) {

        auto next_board = current_board->clone();

        if (!next_board) {
            continue;
        }

        if (!next_board->update_board(move)) {
            continue;
        }

        int score;

        if (next_board->is_win(*this)) {
            score = 1000;
        }
        else {
            score = minimax(
                *next_board,
                *this,
                1,
                false,
                true
            );
        }

        if (score > best_score) {
            best_score = score;
            best_moves.clear();
            best_moves.push_back(move);
        }
        else if (score == best_score) {
            best_moves.push_back(move);
        }
    }

    if (best_moves.empty()) {
        return std::nullopt;
    }

    static std::mt19937 rng(std::random_device{}());

    std::uniform_int_distribution<std::size_t> distribution(
        0, best_moves.size() - 1
    );

    return best_moves[distribution(rng)];
}
