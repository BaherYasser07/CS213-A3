#ifndef FOURINROW_GAME_H
#define FOURINROW_GAME_H
#include "BoardGame_Framework.h"
using namespace std;
using namespace bgf;

class FourInRow_Board : public Board<char> {
public:
    FourInRow_Board();
    bool update_board(const Move<char>& move) override;
    bool is_win(const Player<char>& player) const override;
    bool is_draw(const Player<char>& player) const override;
    vector<Move<char>> get_valid_moves(char symbol) const override;
};

class FourInRow_UI : public ConsoleUI<char> {
public:
    FourInRow_UI();
    array<shared_ptr<Player<char>>, 2> setup_players() override;
    optional<Move<char>> get_human_move(const Player<char>& player) override;
};
#endif
