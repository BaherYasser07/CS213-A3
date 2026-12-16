#include "SUS_Game.h"

// ---------- Board ----------
// Creates an empty 3x3 board
SUS_Board::SUS_Board() : Board<char>(3, 3, ' ') {}

// counts every S-U-S line on the whole board
int SUS_Board::count_sus() const {
    int c = 0;
    for (int i = 0; i < 3; i++) {
        if (board[i][0]=='S' && board[i][1]=='U' && board[i][2]=='S') c++; // row
        if (board[0][i]=='S' && board[1][i]=='U' && board[2][i]=='S') c++; // column
    }
    if (board[0][0]=='S' && board[1][1]=='U' && board[2][2]=='S') c++;
    if (board[0][2]=='S' && board[1][1]=='U' && board[2][0]=='S') c++;
    return c;
}

// Counts the lines before and after placing the letter.
// The difference is added to the score of the player who played.
bool SUS_Board::update_board(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char s = move.get_symbol();
    if (x < 0 || x > 2 || y < 0 || y > 2 || board[x][y] != ' ') return false;

    int before = count_sus();
    board[x][y] = s;
    n_moves++;
    int gained = count_sus() - before;

    if (s == 'S') score_s += gained;
    else          score_u += gained;
    return true;
}

// When the board is full, the player with more points wins
bool SUS_Board::is_win(const Player<char>& p) const {
    if (n_moves < 9) return false;
    if (p.get_symbol() == 'S') return score_s > score_u;
    return score_u > score_s;
}

// When the board is full, the player with fewer points loses
bool SUS_Board::is_lose(const Player<char>& p) const {
    if (n_moves < 9) return false;
    if (p.get_symbol() == 'S') return score_s < score_u;
    return score_u < score_s;
}

// Draw when the board is full and both players have the same points
bool SUS_Board::is_draw(const Player<char>& p) const {
    return n_moves == 9 && score_s == score_u;
}

// Returns every empty cell as a possible move (used by the random player)
vector<Move<char>> SUS_Board::get_valid_moves(char symbol) const {
    vector<Move<char>> moves;
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            if (board[i][j] == ' ') moves.emplace_back(i, j, symbol);
    return moves;
}

// ---------- UI ----------
SUS_UI::SUS_UI() : ConsoleUI<char>(3) {}

// player 1 = 'S' , player 2 = 'U'  (fixed)
array<shared_ptr<Player<char>>, 2> SUS_UI::setup_players() {
    auto create_player = [this](const string& label, char symbol) -> shared_ptr<Player<char>> {
        string name = prompt_player_name(label);
        if (prompt_player_type(label) == PlayerType::HUMAN)
            return make_shared<Player<char>>(name, symbol, PlayerType::HUMAN);
        return make_shared<RandomPlayer<char>>(name, symbol);
        };

    return { create_player("Player 1 (S)", 'S'), create_player("Player 2 (U)", 'U') };
}

// Reads x and y from the human player and repeats until they are between 0 and 2
optional<Move<char>> SUS_UI::get_human_move(const Player<char>& player) {
    int x, y;
    cout << "\n" << player.get_name() << " (" << player.get_symbol() << "), enter x and y (0 to 2): ";

    while (!(cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }
    return Move<char>(x, y, player.get_symbol());
}
