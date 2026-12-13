
#include <iostream>
using namespace std;

int main() {

    int board[3][3] = {
        {1, 2, 3},
        {4, 0, 6},
        {7, 5, 8}
    };

    // Find the empty tile (0)
    int row, col;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {

            if (board[i][j] == 0) {
                row = i;
                col = j;
            }
        }
    }

    // Possible movement directions
    int rowChange[] = {-1, 1, 0, 0};
    int colChange[] = {0, 0, -1, 1};

    string directions[] = {"Up", "Down", "Left", "Right"};

    cout << "Empty tile position: "
         << row << ", " << col << endl;

    cout << "\nValid moves:\n";

    for (int i = 0; i < 4; i++) {

        int newRow = row + rowChange[i];
        int newCol = col + colChange[i];

        // Check board boundaries
        if (newRow >= 0 && newRow < 3 &&
            newCol >= 0 && newCol < 3) {

            cout << directions[i] << endl;
        }
    }

    return 0;
}
