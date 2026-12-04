#include <iostream>
#include <string>
#include <cstdlib>
using namespace std;

void initBoard(char board[3][3]) {
    for (int r = 0; r < 3; r++)
        for (int c = 0; c < 3; c++)
            board[r][c] = ' ';
}

void printBoard(const char board[3][3]) {
    cout << '\n';
    for (int r = 0; r < 3; r++) {
        cout << " " << board[r][0] << " | " << board[r][1] << " | " << board[r][2] << '\n';
        if (r < 2) cout << "---+---+---\n";
    }
}

bool isValid(const char board[3][3], int pos) {
    if (pos < 1 || pos > 9) return false;

    int r = (pos - 1) / 3;
    int c = (pos - 1) % 3;
    return board[r][c] == ' ';
}

int getMove(const char board[3][3], char currentPlayer) {
    while (true) {
        cout << "\nPlayer " << currentPlayer << ", enter a position (1-9): ";

        string input;
        cin >> input;

        int pos = input[0] - '0';
        if (input.length() == 1 && isValid(board, pos)) return pos;

        cout << "Invalid move! Please enter an empty position (1-9).\n";
    }
}

bool checkWin(const char board[3][3], char currentPlayer) {
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == currentPlayer && board[i][1] == currentPlayer && board[i][2] == currentPlayer) return true;
        if (board[0][i] == currentPlayer && board[1][i] == currentPlayer && board[2][i] == currentPlayer) return true;
    }

    if (board[0][0] == currentPlayer && board[1][1] == currentPlayer && board[2][2] == currentPlayer) return true;
    if (board[0][2] == currentPlayer && board[1][1] == currentPlayer && board[2][0] == currentPlayer) return true;

    return false;
}

bool isDraw(const char board[3][3]) {
    for (int r = 0; r < 3; r++)
        for (int c = 0; c < 3; c++)
            if (board[r][c] == ' ') return false;

    return true;
}

bool askReplay() {
    while (true) {
        cout << "\nPlay again? (y/n): ";

        string choice;
        cin >> choice;

        if (choice == "y" || choice == "Y") {
            system("cls");
            return true;
        }
        if (choice == "n" || choice == "N") return false;

        cout << "Invalid choice! Please enter y or n.\n";
    }
}

int main() {
    do {
        char board[3][3];
        initBoard(board);
        char currentPlayer = 'X';

        while (true) {
            printBoard(board);

            int pos = getMove(board, currentPlayer);
            board[(pos - 1) / 3][(pos - 1) % 3] = currentPlayer;

            if (checkWin(board, currentPlayer)) {
                printBoard(board);
                cout << "\nPlayer " << currentPlayer << " wins!\n";
                break;
            }

            if (isDraw(board)) {
                printBoard(board);
                cout << "\nIt's a draw!\n";
                break;
            }

            currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
        }
    } while (askReplay());

    cout << "\nThanks for playing!\n";
    return 0;
}
