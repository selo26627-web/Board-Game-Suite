#include "Smart AI.h"

#include <algorithm>
#include <limits>

SUSSmartPlayer::SUSSmartPlayer(const std::string& name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {}

std::optional<bgf::Move<char>> SUSSmartPlayer::choose_move() {
    const auto* live_board = get_board_ptr();
    if (!live_board) {
        return std::nullopt;
    }

    auto board_copy = live_board->clone();
    auto* simulation = dynamic_cast<SUSBoard*>(board_copy.get());
    if (!simulation) {
        return std::nullopt;
    }

    const char my_symbol = get_symbol();
    const char opponent = (my_symbol == 'S') ? 'U' : 'S';

    std::optional<bgf::Move<char>> best_move;
    int best_score = std::numeric_limits<int>::lowest();

    for (const auto& move : simulation->get_valid_moves(my_symbol)) {
        simulation->update_board(move);
        const int score = minimax(*simulation, opponent);
        simulation->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}

int SUSSmartPlayer::minimax(SUSBoard& board, char turn) const {
    const char my_symbol = get_symbol();
    const char opponent = (my_symbol == 'S') ? 'U' : 'S';
    const auto moves = board.get_valid_moves(turn);

    if (moves.empty()) {
        return board.get_score(my_symbol) - board.get_score(opponent);
    }

    const bool my_turn = (turn == my_symbol);
    const char next_turn = (turn == 'S') ? 'U' : 'S';
    int best_score = my_turn ? std::numeric_limits<int>::lowest()
        : std::numeric_limits<int>::max();

    for (const auto& move : moves) {
        board.update_board(move);
        const int score = minimax(board, next_turn);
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