#include "Memory_XO.h"
#include <iostream>
#include <limits>

// Build board filled with blanks
MemoryBoard::MemoryBoard()
    : bgf::Board<char>(3, 3, BLANK) {
}

bool MemoryBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    // Reject invalid moves
    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = move.get_symbol();
    ++n_moves;
    return true;
}

bool MemoryBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();
    // check winning conditions
    // Check every row and column
    for (int i = 0; i < 3; ++i) {
        bool row_win = (board[i][0] == s && board[i][1] == s && board[i][2] == s);
        bool col_win = (board[0][i] == s && board[1][i] == s && board[2][i] == s);
        if (row_win || col_win) {
            return true;
        }
    }

    // Check the diagonals
    bool diag1 = (board[0][0] == s && board[1][1] == s && board[2][2] == s);
    bool diag2 = (board[0][2] == s && board[1][1] == s && board[2][0] == s);
    return diag1 || diag2;
}

bool MemoryBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}

std::vector<bgf::Move<char>> MemoryBoard::get_valid_moves(char symbol) const {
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

std::vector<std::vector<char>> MemoryBoard::get_display_matrix() const {
    // Start from a copy so the real board is never changed (and that's what's special abt this game)
    std::vector<std::vector<char>> shown = board;

    // Replace every taken cell with HIDDEN icon
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (shown[i][j] != BLANK) {
                shown[i][j] = HIDDEN;
            }
        }
    }
    return shown;
}

MemoryConsoleUI::MemoryConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> MemoryConsoleUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    const char symbols[2] = { 'X', 'O' };

    // Create players
    for (int i = 0; i < 2; ++i) {
        char symbol = symbols[i];
        std::string label = std::string("Player ") + symbol;
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::HUMAN:
            //player enters their move
            players[i] = std::make_shared<bgf::Player<char>>(name, symbol, type);
            break;

        case bgf::PlayerType::RANDOM:
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
            break;

        case bgf::PlayerType::AI:
            // Since this game has no smart AI we use a random player instead
            std::cout << "AI is not implemented. Using Random Player instead.\n";
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
            break;
        }
    }

    return players;
}

std::optional<bgf::Move<char>> MemoryConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), enter row and column (0 to 2): ";

    if (!(std::cin >> x >> y)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
void run_memory_game() {
    auto ui = std::make_shared<MemoryConsoleUI>();
    auto board = std::make_shared<MemoryBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
int main() {
    run_memory_game();
}

