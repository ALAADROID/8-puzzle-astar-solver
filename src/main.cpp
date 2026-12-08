
#include <iostream>
using namespace std;

int main() {

    int board[3][3] = {
        {1, 2, 3},
        {4, 0, 6},
        {7, 5, 8}
    };

    cout << "Initial Puzzle State:" << endl;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {

            if (board[i][j] == 0)
                cout << "  ";
            else
                cout << board[i][j] << " ";

        }
        cout << endl;
    }

    return 0;
}
