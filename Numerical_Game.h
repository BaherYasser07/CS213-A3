#pragma once

#include "BoardGame_Framework.h"
using namespace std;
using namespace bgf;

// Numerical Tic-Tac-Toe board: numbers 1 to 9, each used once.
// Player 1 plays odd numbers, Player 2 plays even numbers.
// Whoever makes a line (row, column or diagonal) that sums to 15 wins.
class NumBoard : public Board<int> {
private:
    bool used(int n) const;
    bool line(int r1, int c1, int r2, int c2, int r3, int c3) const;

public:
    NumBoard();

    bool update_board(const Move<int>& move) override;
    bool is_win(const Player<int>& player) const override;
    bool is_draw(const Player<int>& player) const override;

    vector<Move<int>> get_valid_moves(int symbol) const override;
};

// Console UI for the Numerical game (creates players, reads moves, prints the board)
class NumUI : public ConsoleUI<int> {
public:
    NumUI();

    array<shared_ptr<Player<int>>, 2> setup_players() override;
    optional<Move<int>> get_human_move(const Player<int>& player) override;
    void display_board_matrix(const vector<vector<int>>& matrix) const override;
};
