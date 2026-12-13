#include "TicTacToe5x5.h"
#include "SmartPlayer5x5.h"
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
using namespace std;

bool tic_tac_toe_5x5::update_board(const bgf::Move<char>& move) {
	if (n_moves >= 24) {
		return false;
	}
	int x = move.get_x();
	int y = move.get_y();
	char sym = move.get_symbol();
	if (!in_bounds(x, y) || board[x][y] != ' ') {
		return false;
	}
	if (sym != 'X' && sym != 'O') {
		return false;
	}
	board[x][y] = sym;
	++n_moves;
	return true;
}
int tic_tac_toe_5x5::count_sequences(char sym) const {
	int count = 0;

	for (int i = 0; i < 5; ++i) {
		for (int j = 0; j <= 2; ++j) {
			if (board[i][j] == sym &&
				board[i][j + 1] == sym &&
				board[i][j + 2] == sym) {
				count++;
			}
		}
	}
	for (int i = 0; i <= 2; ++i) {
		for (int j = 0; j < 5; ++j) {
			if (board[i][j] == sym &&
				board[i + 1][j] == sym &&
				board[i + 2][j] == sym) {
				count++;
			}
		}
	}
	for (int i = 0; i <= 2; ++i) {
		for (int j = 0; j <= 2; ++j) {
			if (board[i][j] == sym &&
				board[i + 1][j + 1] == sym &&
				board[i + 2][j + 2] == sym) {
				count++;
			}
		}
	}
	for (int i = 0; i <= 2; ++i) {
		for (int j = 2; j < 5; ++j) {
			if (board[i][j] == sym &&
				board[i + 1][j - 1] == sym &&
				board[i + 2][j - 2] == sym) {
				count++;
			}
		}
	}

	return count;
}	
bool tic_tac_toe_5x5::is_win(
	const bgf::Player<char>& player) const {

	char sym = player.get_symbol();
	char opponent = (sym == 'X') ? 'O' : 'X';

	if (n_moves < 24) {
		return false;
	}

	return count_sequences(sym) > count_sequences(opponent);
}
bool tic_tac_toe_5x5::is_draw(
	const bgf::Player<char>& player) const {

	if (n_moves < 24) {
		return false;
	}

	return count_sequences('X') == count_sequences('O');
}
unique_ptr<bgf::Board<char>> tic_tac_toe_5x5::clone() const {
	return std::make_unique<tic_tac_toe_5x5>(*this);
}
vector <bgf::Move<char>> tic_tac_toe_5x5::get_valid_moves(char symbol) const {
	vector<bgf::Move<char>> moves;
	if (n_moves >= 24) {
		return moves;
	}
	for (int i = 0; i < 5; ++i) {
		for (int j = 0; j < 5; ++j) {
			if (board[i][j] == ' ') {
				moves.emplace_back(i, j, symbol);
			}
		}
	}
	return moves;
}
std::array<std::shared_ptr<bgf::Player<char>>, 2>
tic_tac_toe_5x5_UI::setup_players() {

	auto create_player = [this](char symbol)
		-> std::shared_ptr<bgf::Player<char>> {
		const std::string label = std::string("Player ") + symbol;
		const std::string name = prompt_player_name(label);
		const bgf::PlayerType type = prompt_player_type(label);
		switch (type) {
		case bgf::PlayerType::RANDOM:
			return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);

		case bgf::PlayerType::AI:
			return std::make_shared<SmartPlayer5x5>(name, symbol);

		case bgf::PlayerType::HUMAN:
		default:
			return std::make_shared<bgf::Player<char>>(
				name, symbol, bgf::PlayerType::HUMAN);
		}
		};

	return { create_player('X'), create_player('O') };
}
std::optional<bgf::Move<char>>
tic_tac_toe_5x5_UI::get_human_move(
	const bgf::Player<char>& player)
{
	std::cout << player.get_name()
		<< ", enter row (0-4) and column (0-4): ";

	std::string line;
	if (!std::getline(std::cin >> std::ws, line)) {
		return std::nullopt;
	}

	std::istringstream input(line);
	int row, column;
	char extra;

	if (!(input >> row >> column) || (input >> extra)) {
		return std::nullopt;
	}

	return bgf::Move<char>(
		row, column, player.get_symbol()
	);
}

void run_tic_tac_toe_5x5_game()
{
	auto board = std::make_shared<tic_tac_toe_5x5>();
	auto ui = std::make_shared<tic_tac_toe_5x5_UI>();
	auto players = ui->setup_players();

	bgf::GameEngine<char> engine(board, players, ui);
	engine.run();
}