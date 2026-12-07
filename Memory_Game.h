#pragma once

#include "BoardGame_Framework.h"
using namespace std;
using namespace bgf;

// Memory Tic-Tac-Toe board: same rules as X-O, but the symbols are hidden
class MemoryBoard : public Board<char> {
private:
    bool win(char s) const;

public:
    MemoryBoard();

    bool update_board(const Move<char>& move) override;
    bool is_win(const Player<char>& player) const override;
    bool is_draw(const Player<char>& player) const override;

    vector<Move<char>> get_valid_moves(char symbol) const override;
    vector<vector<char>> get_display_matrix() const override;
};

// Console UI for the Memory game (creates players and reads human moves)
class MemoryUI : public ConsoleUI<char> {
public:
    MemoryUI();

    array<shared_ptr<Player<char>>, 2> setup_players() override;
    optional<Move<char>> get_human_move(const Player<char>& player) override;
};
