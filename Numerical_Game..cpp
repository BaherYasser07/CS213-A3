#include "Numerical_Game.h"

// Creates an empty 3x3 board (0 means empty)
NumBoard::NumBoard() : Board<int>(3, 3, 0) {}

// Checks if the number was already played on the board
bool NumBoard::used(int n) const {
    for (const auto& row : board)
        for (int cell : row)
            if (cell == n) return true;
    return false;
}

// Checks one line of 3 cells (r,c pairs): all must be filled and sum to 15
bool NumBoard::line(int r1, int c1, int r2, int c2, int r3, int c3) const {
    return board[r1][c1] && board[r2][c2] && board[r3][c3] &&
        board[r1][c1] + board[r2][c2] + board[r3][c3] == 15;
}

// The move symbol is the number to place. Rejects cells outside the board,
// taken cells, numbers outside 1-9 and numbers that were already used.
bool NumBoard::update_board(const Move<int>& move) {
    int x = move.get_x(), y = move.get_y(), n = move.get_symbol();
    if (!in_bounds(x, y) || board[x][y] != 0 || n < 1 || n > 9 || used(n)) return false;

    board[x][y] = n;
    ++n_moves;
    return true;
}

// Checks all 8 lines for a sum of 15. The player is not needed here because
// the engine calls this right after a player's move, so the line belongs to him.
bool NumBoard::is_win(const Player<int>& player) const {
    for (int i = 0; i < 3; ++i)
        if (line(i, 0, i, 1, i, 2) || line(0, i, 1, i, 2, i)) return true;
    return line(0, 0, 1, 1, 2, 2) || line(0, 2, 1, 1, 2, 0);
}

// Draw when all 9 cells are filled and nobody made 15
bool NumBoard::is_draw(const Player<int>& player) const {
    return n_moves == 9 && !is_win(player);
}

// symbol is 1 for the odd player and 2 for the even player.
// Returns every unused number of that type in every empty cell.
vector<Move<int>> NumBoard::get_valid_moves(int symbol) const {
    vector<Move<int>> moves;
    for (int n = symbol; n <= 9; n += 2) {
        if (used(n)) continue;
        for (int i = 0; i < 3; ++i)
            for (int j = 0; j < 3; ++j)
                if (board[i][j] == 0) moves.emplace_back(i, j, n);
    }
    return moves;
}

NumUI::NumUI() : ConsoleUI<int>(3) {}

// Asks for name and type of both players. The symbol 1 means odd, 2 means even.
// "Smart AI" is treated as a random player in this game.
array<shared_ptr<Player<int>>, 2> NumUI::setup_players() {
    auto create_player = [this](const string& label, int symbol) -> shared_ptr<Player<int>> {
        string name = prompt_player_name(label);
        if (prompt_player_type(label) == PlayerType::HUMAN)
            return make_shared<Player<int>>(name, symbol, PlayerType::HUMAN);
        return make_shared<RandomPlayer<int>>(name, symbol);
        };

    return { create_player("Player 1 (odd numbers)", 1), create_player("Player 2 (even numbers)", 2) };
}

// Reads x, y and a number. The number must be 1-9 and match the player's type
// (odd or even). Taken cells and used numbers are rejected later by the board.
optional<Move<int>> NumUI::get_human_move(const Player<int>& player) {
    int x, y, n;
    cout << "\n" << player.get_name() << ", enter x y and number: ";

    while (!(cin >> x >> y >> n) || x < 0 || x > 2 || y < 0 || y > 2 ||
        n < 1 || n > 9 || n % 2 != player.get_symbol() % 2) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Enter x y (0 to 2) and your own odd/even number: ";
    }
    return Move<int>(x, y, n);
}

// Same layout as the base class, but empty cells (0) are printed as spaces
void NumUI::display_board_matrix(const vector<vector<int>>& matrix) const {
    cout << "\n    ";
    for (int j = 0; j < 3; ++j)
        cout << setw(cell_width + 1) << j;
    cout << "\n   " << string((cell_width + 2) * 3, '-') << "\n";

    for (int i = 0; i < 3; ++i) {
        cout << setw(2) << i << " |";
        for (int j = 0; j < 3; ++j) {
            if (matrix[i][j] == 0) cout << setw(cell_width) << " " << " |";
            else cout << setw(cell_width) << matrix[i][j] << " |";
        }
        cout << "\n   " << string((cell_width + 2) * 3, '-') << "\n";
    }
    cout << endl;
}
