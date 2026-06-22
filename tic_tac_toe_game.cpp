#include <iostream>
#include <vector>
#include <string>
#include <limits>

using namespace std;

// Class encapsulating Tic-Tac-Toe game mechanics
class TicTacToe {
private:
    char board[3][3];
    char currentPlayer;

public:
    // Constructor initializes the board and sets the starting player
    TicTacToe() {
        resetBoard();
    }

    // Reset the board to empty state for a new game
    void resetBoard() {
        char cellNumber = '1';
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                board[i][j] = cellNumber++;
            }
        }
        currentPlayer = 'X';
    }

    // Display the board with dynamic UI formatting
    void displayBoard() const {
        cout << "\n     |     |     " << endl;
        cout << "  " << board[0][0] << "  |  " << board[0][1] << "  |  " << board[0][2] << "  " << endl;
        cout << "_____|_____|_____" << endl;
        cout << "     |     |     " << endl;
        cout << "  " << board[1][0] << "  |  " << board[1][1] << "  |  " << board[1][2] << "  " << endl;
        cout << "_____|_____|_____" << endl;
        cout << "     |     |     " << endl;
        cout << "  " << board[2][0] << "  |  " << board[2][1] << "  |  " << board[2][2] << "  " << endl;
        cout << "     |     |     \n" << endl;
    }

    // Switch turns between Player X and Player O
    void switchPlayer() {
        currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
    }

    // Validate and process player move input
    bool makeMove(int choice) {
        // Map choice (1-9) to 2D array coordinates [row][col]
        int row = (choice - 1) / 3;
        int col = (choice - 1) % 3;

        // Check if the slot is already taken (contains 'X' or 'O')
        if (board[row][col] == 'X' || board[row][col] == 'O') {
            cout << "\n[Alert] Slot " << choice << " is already occupied! Try another one.\n";
            return false;
        }

        // Place marker
        board[row][col] = currentPlayer;
        return true;
    }

    // Check row, column, and diagonal matches to detect a winner
    bool checkWin() const {
        // Check rows and columns
        for (int i = 0; i < 3; i++) {
            if (board[i][0] == board[i][1] && board[i][1] == board[i][2]) return true;
            if (board[0][i] == board[1][i] && board[1][i] == board[2][i]) return true;
        }
        // Check diagonals
        if (board[0][0] == board[1][1] && board[1][1] == board[2][2]) return true;
        if (board[0][2] == board[1][1] && board[1][1] == board[2][0]) return true;

        return false;
    }

    // Check if the board is completely full without any winner (Draw)
    bool checkDraw() const {
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] != 'X' && board[i][j] != 'O') {
                    return false; // Found an empty slot
                }
            }
        }
        return true;
    }

    // Return the active player character
    char getCurrentPlayer() const {
        return currentPlayer;
    }

    // Execution routine of a single game instance
    void start() {
        resetBoard();
        bool isRunning = true;
        int choice;

        cout << "\n============================================\n";
        cout << "            WELCOME TO TIC TAC TOE          \n";
        cout << "============================================\n";
        cout << "Rules: Enter a grid slot number (1-9) to place your marker.\n";

        while (isRunning) {
            displayBoard();
            cout << "Player [" << currentPlayer << "]'s Turn. Enter choice (1-9): ";
            
            // Safe input parsing to prevent console crash on non-integers
            if (!(cin >> choice)) {
                cout << "\n[Alert] Invalid input. Please enter a number between 1 and 9.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }

            if (choice < 1 || choice > 9) {
                cout << "\n[Alert] Out of range! Please choose a number from 1 to 9.\n";
                continue;
            }

            // Execute move
            if (makeMove(choice)) {
                if (checkWin()) {
                    displayBoard();
                    cout << "🎉 CONGRATULATIONS! Player [" << currentPlayer << "] Wins the Game!\n";
                    isRunning = false;
                } else if (checkDraw()) {
                    displayBoard();
                    cout << "🤝 IT'S A DRAW! The grid is completely filled.\n";
                    isRunning = false;
                } else {
                    switchPlayer();
                }
            }
        }
    }
};

int main() {
    TicTacToe game;
    char replayChoice;

    do {
        game.start();
        
        cout << "\n--------------------------------------------\n";
        cout << "Do you want to play another match? (y/n): ";
        cin >> replayChoice;
        
        // Ensure clean buffer clearing before restarting
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        
    } while (replayChoice == 'y' || replayChoice == 'Y');

    cout << "\nThank you for playing Tic Tac Toe! Exiting game system...\n";
    return 0;
}