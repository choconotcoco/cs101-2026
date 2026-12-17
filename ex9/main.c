#include <iostream>
#include <limits>
#include <string>

using namespace std;

class TicTacToe {
private:
    char board[9];
    int currentPlayer;
    int moveCount;

    static constexpr const char* V_BAR = "██";
    static constexpr const char* H_BAR = "███████████████████";

    char getCurrentMark() const {
        return (currentPlayer == 1) ? 'X' : 'O';
    }

    void drawBoard() const {
        cout << "-- Tic Tac Toe -- CSIE@CGU\n";
        cout << "Player 1 (X)  -  Player 2 (O)\n\n";

        for (int row = 0; row < 3; ++row) {
            int i = row * 3;
            cout << "     " << V_BAR << "     " << V_BAR << "     \n";
            cout << "  " << board[i] << "  " << V_BAR
                 << "  " << board[i + 1] << "  " << V_BAR
                 << "  " << board[i + 2] << "  \n";
            cout << "     " << V_BAR << "     " << V_BAR << "     \n";

            if (row < 2) {
                cout << H_BAR << "\n";
            }
        }
        cout << "\n";
    }

    bool isValidMove(int choice) const {
        if (choice < 1 || choice > 9) {
            return false;
        }
        char cell = board[choice - 1];
        return (cell != 'X' && cell != 'O');
    }

    bool checkWin() const {
        const int winPatterns[8][3] = {
            {0, 1, 2}, {3, 4, 5}, {6, 7, 8}, 
            {0, 3, 6}, {1, 4, 7}, {2, 5, 8}, 
            {0, 4, 8}, {2, 4, 6}
        };

        for (int i = 0; i < 8; ++i) {
            int a = winPatterns[i][0];
            int b = winPatterns[i][1];
            int c = winPatterns[i][2];
            if (board[a] == board[b] && board[b] == board[c]) {
                return true;
            }
        }
        return false;
    }

    bool isDraw() const {
        return moveCount == 9;
    }

    void switchPlayer() {
        currentPlayer = (currentPlayer == 1) ? 2 : 1;
    }

public:
    TicTacToe() : currentPlayer(1), moveCount(0) {
        for (int i = 0; i < 9; ++i) {
            board[i] = static_cast<char>('1' + i);
        }
    }

    void run() {
        while (true) {
            drawBoard();
            cout << "Player " << currentPlayer << ", 請輸入『1~9』的數字：";

            int choice = 0;
            if (!(cin >> choice)) {
                if (cin.eof()) {
                    break;
                }
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "請重新輸入下一步\n";
                continue;
            }

            if (!isValidMove(choice)) {
                cout << "請重新輸入下一步\n";
                continue;
            }

            board[choice - 1] = getCurrentMark();
            ++moveCount;

            if (checkWin()) {
                drawBoard();
                cout << "==>Player " << currentPlayer << " win\n";
                break;
            }

            if (isDraw()) {
                drawBoard();
                cout << "==>Game draw\n";
                break;
            }

            switchPlayer();
        }
    }
};

int main() {
    TicTacToe game;
    game.run();
    return 0;
}
