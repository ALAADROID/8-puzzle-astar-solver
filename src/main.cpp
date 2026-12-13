#include <iostream>
using namespace std;

int main() {

    int board[3][3] = {
        {1, 2, 3},
        {4, 0, 6},
        {7, 5, 8}
    };

    // Find the empty tile
    int row, col;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {

            if (board[i][j] == 0) {
                row = i;
                col = j;
            }
        }
    }

    // Movement directions
    int rowChange[] = {-1, 1, 0, 0};
    int colChange[] = {0, 0, -1, 1};

    string directions[] = {"Up", "Down", "Left", "Right"};

    cout << "Initial Board:\n";

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            cout << board[i][j] << " ";
        }
        cout << endl;
    }

    // Generate new states
    for (int i = 0; i < 4; i++) {

        int newRow = row + rowChange[i];
        int newCol = col + colChange[i];

        // Check boundaries
        if (newRow >= 0 && newRow < 3 &&
            newCol >= 0 && newCol < 3) {

            // Create a copy of the original board
            int newBoard[3][3];

            for (int r = 0; r < 3; r++) {
                for (int c = 0; c < 3; c++) {
                    newBoard[r][c] = board[r][c];
                }
            }

            // Swap empty tile with its neighbor
            newBoard[row][col] = newBoard[newRow][newCol];
            newBoard[newRow][newCol] = 0;

            cout << "\nMove: " << directions[i] << endl;

            // Print the new board
            for (int r = 0; r < 3; r++) {
                for (int c = 0; c < 3; c++) {
                    cout << newBoard[r][c] << " ";
                }
                cout << endl;
            }
        }
    }

    return 0;
}
