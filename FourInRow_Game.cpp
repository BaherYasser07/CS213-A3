#include "FourInRow_Game.h"

// ---------- Board ----------
// Creates an empty board with 6 rows and 7 columns
FourInRow_Board::FourInRow_Board() : Board<char>(6, 7, ' ') {}

// y = column number, x is ignored.
// The mark falls to the lowest empty cell of the column.
bool FourInRow_Board::update_board(const Move<char>& move) {
    int col = move.get_y();
    if (col < 0 || col > 6) return false;

    for (int r = 5; r >= 0; r--) {
        if (board[r][col] == ' ') {
            board[r][col] = move.get_symbol();
            n_moves++;
            return true;
        }
    }
    return false;   // column full
}

// Tries 4 directions from every cell and looks for 4 equal marks in a row
bool FourInRow_Board::is_win(const Player<char>& p) const {
    char s = p.get_symbol();
    int dr[4] = {0, 1, 1, 1};     // right, down, down-right, down-left
    int dc[4] = {1, 0, 1, -1};

    for (int r = 0; r < 6; r++) {
        for (int c = 0; c < 7; c++) {
            for (int d = 0; d < 4; d++) {
                int k = 0;
                while (k < 4) {
                    int rr = r + dr[d] * k;
                    int cc = c + dc[d] * k;
                    if (rr < 0 || rr > 5 || cc < 0 || cc > 6 || board[rr][cc] != s) break;
                    k++;
                }
                if (k == 4) return true;
            }
        }
    }
    return false;
}

// Draw when all 42 cells are filled and nobody won
bool FourInRow_Board::is_draw(const Player<char>& p) const {
    return n_moves == 42 && !is_win(p);
}

// Returns one move for every column that is not full (used by the random player)
vector<Move<char>> FourInRow_Board::get_valid_moves(char symbol) const {
    vector<Move<char>> moves;
    for (int c = 0; c < 7; ++c)
        if (board[0][c] == ' ') moves.emplace_back(0, c, symbol);
    return moves;
}

// ---------- UI ----------
FourInRow_UI::FourInRow_UI() : ConsoleUI<char>(3) {}

// player 1 = 'X' , player 2 = 'O'
array<shared_ptr<Player<char>>, 2> FourInRow_UI::setup_players() {
    auto create_player = [this](const string& label, char symbol) -> shared_ptr<Player<char>> {
        string name = prompt_player_name(label);
        if (prompt_player_type(label) == PlayerType::HUMAN)
            return make_shared<Player<char>>(name, symbol, PlayerType::HUMAN);
        return make_shared<RandomPlayer<char>>(name, symbol);
        };

    return { create_player("Player X", 'X'), create_player("Player O", 'O') };
}

// Reads one column number (0 to 6) and repeats until it is valid
optional<Move<char>> FourInRow_UI::get_human_move(const Player<char>& player) {
    int col;
    cout << "\n" << player.get_name() << " (" << player.get_symbol() << "), enter column (0 to 6): ";

    while (!(cin >> col) || col < 0 || col > 6) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter a number between 0 and 6: ";
    }
    return Move<char>(0, col, player.get_symbol());
}
