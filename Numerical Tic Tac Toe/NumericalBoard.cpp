#include "NumericalBoard.h"
#include <iostream>
using namespace std;

bool NumericalBoard::update_board(const bgf::Move<int>& move) {

	int x = move.get_x();
	int y = move.get_y();
	int sym = move.get_symbol();
	if (!in_bounds(x, y) || board[x][y] != 0) {
		return false;
	}
	if (sym < 1 || sym > 9) {
		return false;
	}
	if(n_moves % 2 == 0 && sym % 2 == 0) {
		return false;
	}
	if(n_moves % 2 == 1 && sym % 2 == 1) {
		return false;
	}
	for(int i = 0; i < 3; ++i) {
		for(int j = 0; j < 3; ++j) {
			if(board[i][j] == sym) {
				return false;
			}
		}
	}
	board[x][y] = sym;
	++n_moves;
	return true;
}

bool NumericalBoard::is_win(const bgf::Player<int>& player) const {
	int sum = 0;
	for (int i = 0; i < 3; ++i) {
		sum = board[i][0] + board[i][1] + board[i][2];
		if (sum == 15 && board[i][0] != 0 && board[i][1] != 0 && board[i][2] != 0) {
			return true;
		}
		sum = board[0][i] + board[1][i] + board[2][i];
		if (sum == 15 && board[0][i] != 0 && board[1][i] != 0 && board[2][i] != 0) {
			return true;
		}
	}
	sum = board[0][0] + board[1][1] + board[2][2];
	if (sum == 15 && board[0][0] != 0 && board[1][1] != 0 && board[2][2] != 0) {
		return true;
	}
	sum = board[0][2] + board[1][1] + board[2][0];
	if (sum == 15 && board[0][2] != 0 && board[1][1] != 0 && board[2][0] != 0) {
		return true;
	}
	return false;
}
bool NumericalBoard::is_draw(const bgf::Player<int>& player) const {
	return n_moves == 9 && !is_win(player);
}
std::unique_ptr<bgf::Board<int>> NumericalBoard::clone() const {
	return std::make_unique<NumericalBoard>(*this);
}

std::vector<bgf::Move<int>> NumericalBoard::get_valid_moves(int symbol) const {
	std::vector<bgf::Move<int>> valid_moves;
	for (int z = 1; z <= 9; ++z)
	{
		if (symbol == 1 && z % 2 == 0) {
			continue;
		}
		else if (symbol == 2 && z % 2 == 1) {
			continue;
		}
		bool symbol_used = false;
		for (int x = 0; x < 3; ++x) {
			for (int y = 0; y < 3; ++y) {
				if (board[x][y] == z) {
					symbol_used = true;
				}
			}

		}
		if (symbol_used) {
			continue;
		}
		for (int x = 0; x < 3; ++x) {
			for (int y = 0; y < 3; ++y) {
				if (board[x][y] == 0) {
					valid_moves.push_back(bgf::Move<int>(x, y, z));
				}
			}
		}

	}
	return valid_moves;
}