#include "XO_Game.h"
#include "Memory_Game.h"
#include "Numerical_Game.h"
#include "SUS_Game.h"
#include "FourInRow_Game.h"

// Runs any game: T is the cell type, B the board class, U the UI class
template <typename T, typename B, typename U>
void play() {
    auto ui = make_shared<U>();
    auto board = make_shared<B>();
    auto players = ui->setup_players();

    GameEngine<T> game(board, players, ui);
    game.run();
}

// Main menu: choose a game, then the game asks for the player types
int main() {
    while (true) {
        cout << "\n==============================\n"
            << "   FCAI Board Games Menu\n"
            << "==============================\n"
            << "1. Classic X-O (3x3)\n"
            << "2. Memory Tic-Tac-Toe\n"
            << "3. Numerical Tic-Tac-Toe\n"
            << "4. SUS\n"
            << "5. Four-in-a-row\n"
            << "0. Exit\n"
            << "Choose a game: ";

        int choice;
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0) break;

        switch (choice) {
        case 1: play<char, XOBoard, XOConsoleUI>(); break;
        case 2: play<char, MemoryBoard, MemoryUI>(); break;
        case 3: play<int, NumBoard, NumUI>(); break;
        case 4: play<char, SUS_Board, SUS_UI>(); break;
        case 5: play<char, FourInRow_Board, FourInRow_UI>(); break;
        
        default: cout << "Invalid choice. Try again.\n";
        }
    }
    return 0;
}
