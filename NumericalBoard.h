#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class NumericalBoard : public bgf::Board<int> {
public:
	NumericalBoard() : bgf::Board<int>(3, 3, 0) {
	}

	bool update_board(const bgf::Move<int>& move) override;
	bool is_win(const bgf::Player<int>& player) const override;
	bool is_draw(const bgf::Player<int>& player) const override;
	std::vector<bgf::Move<int>> get_valid_moves(int symbol) const override;
	std::unique_ptr<bgf::Board<int>> clone() const override;

};

