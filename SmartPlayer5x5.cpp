
#include "SmartPlayer5x5.h"
#include <iostream>
#include <algorithm>

using namespace std;
using namespace bgf;

// Constructor
SmartPlayer5x5::SmartPlayer5x5(
    string name,
    char symbol,
    int depth
)
    : Player<char>(name, symbol, PlayerType::AI),
    max_depth(depth)
{
}

// Count all existing 3-in-a-row sequences
int SmartPlayer5x5::count_sequences(
    const Board<char>& board,
    char symbol
) const {
    const auto& matrix = board.get_board_matrix();

    int count = 0;
    const int directions[4][2] = {
        { 0, 1 },   // Horizontal
        { 1, 0 },   // Vertical
        { 1, 1 },   // Diagonal down-right
        { 1, -1 }   // Diagonal down-left
    };

    for (int i = 0; i < 5; ++i) {
        for (int j = 0; j < 5; ++j) {

            for (int d = 0; d < 4; ++d) {

                int dx = directions[d][0];
                int dy = directions[d][1];

                int end_x = i + 2 * dx;
                int end_y = j + 2 * dy;

                if (end_x < 0 || end_x >= 5 ||
                    end_y < 0 || end_y >= 5) {
                    continue;
                }

                if (matrix[i][j] == symbol &&
                    matrix[i + dx][j + dy] == symbol &&
                    matrix[end_x][end_y] == symbol) {
                    ++count;
                }
            }
        }
    }

    return count;
}

// Evaluate the current board
int SmartPlayer5x5::evaluate_board(
    const Board<char>& board
) const {
    char ai_symbol = this->get_symbol();
    char opponent = (ai_symbol == 'X') ? 'O' : 'X';

    // At the end, compare the actual number of sequences
    if (board.get_n_moves() >= 24) {
        int ai_score = count_sequences(board, ai_symbol);
        int opponent_score = count_sequences(board, opponent);

        if (ai_score > opponent_score)
            return 100000 + (ai_score - opponent_score);

        if (ai_score < opponent_score)
            return -100000 + (ai_score - opponent_score);

        return 0;
    }

    const auto& matrix = board.get_board_matrix();

    int score = 0;

    const int directions[4][2] = {
        { 0, 1 },
        { 1, 0 },
        { 1, 1 },
        { 1, -1 }
    };

    // Examine every possible group of three cells
    for (int i = 0; i < 5; ++i) {
        for (int j = 0; j < 5; ++j) {

            for (int d = 0; d < 4; ++d) {

                int dx = directions[d][0];
                int dy = directions[d][1];

                int end_x = i + 2 * dx;
                int end_y = j + 2 * dy;

                if (end_x < 0 || end_x >= 5 ||
                    end_y < 0 || end_y >= 5) {
                    continue;
                }

                int ai_count = 0;
                int opponent_count = 0;

                for (int k = 0; k < 3; ++k) {
                    char cell = matrix[i + k * dx][j + k * dy];

                    if (cell == ai_symbol)
                        ++ai_count;
                    else if (cell == opponent)
                        ++opponent_count;
                }

                // A group containing both symbols
                // cannot become a 3-in-a-row
                if (ai_count > 0 && opponent_count > 0)
                    continue;

                // Reward promising groups
                const int weights[4] = { 0, 1, 4, 20 };

                if (ai_count > 0)
                    score += weights[ai_count];

                else if (opponent_count > 0)
                    score -= weights[opponent_count];
            }
        }
    }

    return score;
}

// Minimax with Alpha-Beta Pruning
int SmartPlayer5x5::minimax(
    Board<char>& board,
    int depth,
    char current_symbol,
    int alpha,
    int beta
) const {

    // Stop searching at the required depth
    // or when the game is over
    if (depth == 0 || board.get_n_moves() >= 24)
        return evaluate_board(board);

    vector<Move<char>> moves =
        board.get_valid_moves(current_symbol);

    if (moves.empty())
        return evaluate_board(board);

    char ai_symbol = this->get_symbol();

    // AI tries to maximize the score
    bool maximizing = (current_symbol == ai_symbol);

    int best_score = maximizing
        ? numeric_limits<int>::min()
        : numeric_limits<int>::max();

    char opponent = (current_symbol == 'X') ? 'O' : 'X';

    for (const auto& move : moves) {

        // Work on a copy so the real board is unchanged
        unique_ptr<Board<char>> next_board = board.clone();

        if (!next_board)
            continue;

        if (!next_board->update_board(move))
            continue;

        int score = minimax(
            *next_board,
            depth - 1,
            opponent,
            alpha,
            beta
        );

        if (maximizing) {
            best_score = max(best_score, score);
            alpha = max(alpha, best_score);
        }
        else {
            best_score = min(best_score, score);
            beta = min(beta, best_score);
        }

        // Prune branches that cannot improve the result
        if (beta <= alpha)
            break;
    }

    return best_score;
}

// Choose the best move for the computer
optional<Move<char>> SmartPlayer5x5::choose_move() {

    const Board<char>* current_board = this->get_board_ptr();

    if (!current_board)
        return nullopt;

    vector<Move<char>> moves =
        current_board->get_valid_moves(this->get_symbol());

    if (moves.empty())
        return nullopt;

    char ai_symbol = this->get_symbol();
    char opponent = (ai_symbol == 'X') ? 'O' : 'X';

    int best_score = numeric_limits<int>::min();

    optional<Move<char>> best_move = nullopt;

    for (const auto& move : moves) {

        unique_ptr<Board<char>> next_board =
            current_board->clone();

        if (!next_board)
            continue;

        if (!next_board->update_board(move))
            continue;

        int score = minimax(
            *next_board,
            max_depth - 1,
            opponent,
            numeric_limits<int>::min(),
            numeric_limits<int>::max()
        );

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}
