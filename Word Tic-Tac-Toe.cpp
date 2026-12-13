
#include "Word Tic-Tac-Toe.h"
#include "SmartWordPlayer.h"
#include <fstream>
#include <string>
#include <iostream>
#include <limits>

int Word_TicTacToeBoard::load_words_from_file(const std::string& filename) {
    std::ifstream file(filename);
    if (file.is_open()) {
        std::string word;
        while (file >> word) {
            valid_words.insert(word);
        }
        file.close();
    }

    return static_cast<int>(valid_words.size());
}
bool Word_TicTacToeBoard::is_valid_word(const std::string& word) const {
    return valid_words.find(word) != valid_words.end();
}
bool Word_TicTacToeBoard::update_board(const bgf::Move<char>& move) {
    if (!in_bounds(move.get_x(), move.get_y()) ||
        board[move.get_x()][move.get_y()] != ' ' ||
        move.get_symbol() < 'A' ||
        move.get_symbol() > 'Z') {
        return false;
    }
    board[move.get_x()][move.get_y()] = move.get_symbol();
    n_moves++;

    return true;
}
bool Word_TicTacToeBoard::is_win(const bgf::Player<char>& player) const {
    std::string word;
    for (int i = 0; i < rows; ++i) {
        word.clear();

        for (int j = 0; j < columns; ++j) {
            word += board[i][j];
        }

        if (is_valid_word(word)) {
            return true;
        }
    }
    for (int j = 0; j < columns; ++j) {
        word.clear();

        for (int i = 0; i < rows; ++i) {
            word += board[i][j];
        }

        if (is_valid_word(word)) {
            return true;
        }
    }
    word.clear();

    for (int i = 0; i < rows; ++i) {
        word += board[i][i];
    }
    if (is_valid_word(word)) {
        return true;
    }
    word.clear();

    for (int i = 0; i < rows; ++i) {
        word += board[i][columns - 1 - i];
    }

    if (is_valid_word(word)) {
        return true;
    }

    return false;
}
bool Word_TicTacToeBoard::is_draw(const bgf::Player<char>& player) const {
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == ' ') {
                return false;
            }
        }
    }

    return true;
}
std::vector<bgf::Move<char>> Word_TicTacToeBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> valid_moves;

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == ' ') {
                for (int k = 0; k < 26; ++k) {
                    char letter = 'A' + k;
                    valid_moves.push_back(bgf::Move<char>(i, j, letter));
                }
            }
        }
    }

    return valid_moves;
}
std::unique_ptr<bgf::Board<char>> Word_TicTacToeBoard::clone() const {
    return std::make_unique<Word_TicTacToeBoard>(*this);
}
std::array<std::shared_ptr<bgf::Player<char>>, 2>
Word_TicTacToeUI::setup_players() {

    auto create_player = [this](char symbol)
        -> std::shared_ptr<bgf::Player<char>> {

        const std::string label = std::string("Player ") + symbol;
        const std::string name = prompt_player_name(label);
        const bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);

        case bgf::PlayerType::AI:
            return std::make_shared<SmartWordPlayer>(name, symbol);

        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(
                name, symbol, bgf::PlayerType::HUMAN);
        }
        };

    return {
        create_player('X'),
        create_player('Y')
    };
}
std::optional<bgf::Move<char>>Word_TicTacToeUI::get_human_move(const bgf::Player<char>& player) {
	std::cout << "Enter the row and column (0-2) and letter (A-Z) for "
		<< player.get_name() << " (" << player.get_symbol() << "): ";
	int row, col;
	char letter;
	if (!(std::cin >> row >> col >> letter)) {
		std::cin.clear();
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		return std::nullopt;
	}
	return bgf::Move<char>(row, col, letter);
}
void run_word_tic_tac_toe_game() {
	auto ui = std::make_shared<Word_TicTacToeUI>();
	auto board = std::make_shared<Word_TicTacToeBoard>();
	auto players = ui->setup_players();
	bgf::GameEngine<char> game(board, players, ui);
	game.run();
}
