#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <vector>
#include <string>
#include <unordered_set>
#include <fstream>

class Word_TicTacToeBoard : public bgf::Board<char> {
private:
	std::unordered_set<std::string> valid_words;
	int load_words_from_file(const std::string& filename);
	bool is_valid_word(const std::string& word) const;
public:
	Word_TicTacToeBoard() : bgf::Board<char>(3, 3, ' ') {
		load_words_from_file("dic.txt");
	}
	bool update_board(const bgf::Move<char>&move) override;
	bool is_win(const bgf::Player<char>& player) const override;
	bool is_draw(const bgf::Player<char>& player) const override;

	std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
	std::unique_ptr<bgf::Board<char>> clone() const override;
};

class Word_TicTacToeUI : public bgf::ConsoleUI<char> {
public:
	std::array < std::shared_ptr<bgf::Player<char>>, 2>setup_players()override;
	std::optional<bgf::Move<char>>get_human_move(
		const bgf::Player<char>& player
	)override;
};
void run_word_tic_tac_toe_game();


