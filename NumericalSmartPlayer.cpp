#include "NumericalSmartPlayer.h"

NumericalSmartPlayer::NumericalSmartPlayer(std::string name, int symbol)
    : bgf::Player<int>(name, symbol, bgf::PlayerType::AI)
{
}

std::optional<bgf::Move<int>> NumericalSmartPlayer::choose_move()
{
    const auto* board = get_board_ptr();
    if (!board) {
        return std::nullopt;
    }

    const int my_symbol = get_symbol();
    const auto my_moves = board->get_valid_moves(my_symbol);
    if (my_moves.empty()) {
        return std::nullopt;
    }
    const int opponent_symbol = (my_symbol == 1) ? 2 : 1;
    const bgf::Player<int> opponent(
        "Opponent", opponent_symbol, bgf::PlayerType::HUMAN
    );

    std::optional<bgf::Move<int>> first_safe_move;

    for (const auto& my_move : my_moves) {
        auto after_my_move = board->clone();
        if (!after_my_move || !after_my_move->update_board(my_move)) {
            continue;
        }

        if (after_my_move->is_win(*this)) {
            return my_move;
        }

        if (first_safe_move) {
            continue;
        }

        bool opponent_can_win = false;
        const auto opponent_moves =
            after_my_move->get_valid_moves(opponent_symbol);

        for (const auto& reply : opponent_moves) {
            auto after_reply = after_my_move->clone();
            if (!after_reply || !after_reply->update_board(reply)) {
                continue;
            }

            if (after_reply->is_win(opponent)) {
                opponent_can_win = true;
                break;
            }
        }

        if (!opponent_can_win) {
            first_safe_move = my_move;
        }
    }

    if (first_safe_move) {
        return first_safe_move;
    }

    return my_moves.front();
}