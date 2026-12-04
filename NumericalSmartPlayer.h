#pragma once
#include<optional>
#include<string>
#include"BoardGame_Framework.h"
class NumericalSmartPlayer : public bgf::Player<int> {
public:
	NumericalSmartPlayer(std::string name, int symbol);
	std::optional <bgf::Move<int>>choose_move()override;
};