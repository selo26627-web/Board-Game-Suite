#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <vector>
using namespace bgf;
class tic_tac_toe_5x5 : public Board<char>{
private:
	int count_sequences(char sym) const;
public:
	tic_tac_toe_5x5() : Board<char>(5, 5, ' ') {

	}
	bool update_board(const bgf::Move<char>& move) override;
	bool is_win(const bgf::Player<char>& player) const override;
	bool is_draw(const bgf::Player<char>& player) const override;
	bool game_is_over(const bgf::Player<char>& player) const override {
		if (n_moves < 24) {
			return false;
		}
		return is_win(player) || is_draw(player);

	}
	std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
	std::unique_ptr<bgf::Board<char>> clone() const override;
};
class tic_tac_toe_5x5_UI : public ConsoleUI<char> {
	public:
		std::array < std::shared_ptr<bgf::Player<char>>, 2>setup_players()override;
		std::optional<bgf::Move<char>>get_human_move(
			const bgf::Player<char>& player

		)override;
	};
void run_tic_tac_toe_5x5_game();
