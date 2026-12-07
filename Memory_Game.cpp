#include "Memory_Game.h"

// Creates an empty 3x3 board (' ' means empty)
MemoryBoard::MemoryBoard() : Board<char>(3, 3, ' ') {}

// Checks if the given symbol has 3 in a row, column or diagonal
bool MemoryBoard::win(char s) const {
    for (int i = 0; i < 3; ++i) {
        if ((board[i][0] == s && board[i][1] == s && board[i][2] == s) ||
            (board[0][i] == s && board[1][i] == s && board[2][i] == s))
            return true;
    }
    return (board[0][0] == s && board[1][1] == s && board[2][2] == s) ||
        (board[0][2] == s && board[1][1] == s && board[2][0] == s);
}

// Places the symbol if the cell is empty, returns false if outside the board
// or already taken (the engine then asks the player to try again)
bool MemoryBoard::update_board(const Move<char>& move) {
    int x = move.get_x(), y = move.get_y();
    if (!in_bounds(x, y) || board[x][y] != ' ') return false;

    board[x][y] = move.get_symbol();
    ++n_moves;
    return true;
}

// The player wins if his symbol makes 3 in a row
bool MemoryBoard::is_win(const Player<char>& player) const {
    return win(player.get_symbol());
}

// Draw when all 9 cells are filled and the player did not win
bool MemoryBoard::is_draw(const Player<char>& player) const {
    return n_moves == 9 && !win(player.get_symbol());
}

// Returns every empty cell as a possible move (used by the random player)
vector<Move<char>> MemoryBoard::get_valid_moves(char symbol) const {
    vector<Move<char>> moves;
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            if (board[i][j] == ' ') moves.emplace_back(i, j, symbol);
    return moves;
}

// Hides the symbols: taken cells show '?', empty cells stay empty.
// When the game ends, the real board is shown.
vector<vector<char>> MemoryBoard::get_display_matrix() const {
    if (win('X') || win('O') || n_moves == 9) return board;

    vector<vector<char>> hidden = board;
    for (auto& row : hidden)
        for (char& cell : row)
            if (cell != ' ') cell = '?';
    return hidden;
}

MemoryUI::MemoryUI() : ConsoleUI<char>(3) {}

// Asks for name and type of both players.
// "Smart AI" is treated as a random player in this game.
array<shared_ptr<Player<char>>, 2> MemoryUI::setup_players() {
    auto create_player = [this](const string& label, char symbol) -> shared_ptr<Player<char>> {
        string name = prompt_player_name(label);
        if (prompt_player_type(label) == PlayerType::HUMAN)
            return make_shared<Player<char>>(name, symbol, PlayerType::HUMAN);
        return make_shared<RandomPlayer<char>>(name, symbol);
        };

    return { create_player("Player X", 'X'), create_player("Player O", 'O') };
}

// Reads x and y from the human player and repeats until they are between 0 and 2
optional<Move<char>> MemoryUI::get_human_move(const Player<char>& player) {
    int x, y;
    cout << "\n" << player.get_name() << " (" << player.get_symbol() << "), enter x and y (0 to 2): ";

    while (!(cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }
    return Move<char>(x, y, player.get_symbol());
}
