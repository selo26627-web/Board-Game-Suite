#pragma once
#include<array>
#include<memory>
#include<optional>
#include "BoardGame_Framework.h"
class NumericalUI :public bgf::ConsoleUI<int> {
public:
	std::array < std::shared_ptr<bgf::Player<int>>, 2>setup_players()override;
	std::optional<bgf::Move<int>>get_human_move(
		const bgf::Player<int>& player

	)override;
};	
