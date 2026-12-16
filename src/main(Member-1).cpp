#include <iostream>
using namespace std;

bool isSolvable(int board[3][3]) {

    // Convert the board into a 1D array
    int tiles[8];
    int index = 0;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {

            if (board[i][j] != 0) {
                tiles[index] = board[i][j];
                index++;
            }
        }
    }

    // Count inversions
    int inversions = 0;

    for (int i = 0; i < 8; i++) {
        for (int j = i + 1; j < 8; j++) {

            if (tiles[i] > tiles[j]) {
                inversions++;
            }
        }
    }

    // Check if the number of inversions is even
    return inversions % 2 == 0;
}

int main() {

    int board[3][3] = {
        {1, 2, 3},
        {4, 0, 6},
        {7, 5, 8}
    };

    if (isSolvable(board)) {
    cout << "Puzzle is solvable!\n";
    }
    else {
        cout << "Puzzle is NOT solvable!\n";
        return 0;
    }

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
