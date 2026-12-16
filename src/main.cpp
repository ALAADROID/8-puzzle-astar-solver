#include <iostream>
#include <cstdlib>
#include <queue>
#include <vector>
#include <map>
#include <string>
#include <chrono>
using namespace std;

// Check whether the puzzle is solvable.
bool isSolvable(int board[3][3]) {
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

    int inversions = 0;

    for (int i = 0; i < 8; i++) {
        for (int j = i + 1; j < 8; j++) {
            if (tiles[i] > tiles[j]) {
                inversions++;
            }
        }
    }

    return inversions % 2 == 0;
}

// Calculate Manhattan Distance.
int manhattanDistance(int board[3][3]) {
    int total = 0;

    for (int row = 0; row < 3; row++) {
        for (int col = 0; col < 3; col++) {
            int tile = board[row][col];

            if (tile == 0) continue;

            int goalRow = (tile - 1) / 3;
            int goalCol = (tile - 1) % 3;

            total += abs(row - goalRow) + abs(col - goalCol);
        }
    }

    return total;
}

// Print a puzzle board.
void printBoard(int board[3][3]) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            cout << board[i][j] << " ";
        }
        cout << endl;
    }
}

// Each node stores a board, its costs, and the path.
struct Node {
    int board[3][3];
    int g;
    int h;
    vector<int> moves;
};

// Give higher priority to the node with the lowest f = g + h.
struct LowerPriority {
    bool operator()(const Node& a, const Node& b) const {
        int scoreA = a.g + a.h;
        int scoreB = b.g + b.h;

        if (scoreA == scoreB) return a.h > b.h;
        return scoreA > scoreB;
    }
};

// Convert a board into a string key.
string boardKey(int board[3][3]) {
    string key;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            key += to_string(board[i][j]);
        }
    }

    return key;
}

// Select the best available state.
Node selectNextState(priority_queue<Node, vector<Node>, LowerPriority>& open) {
    Node current = open.top();
    open.pop();
    return current;
}

// Solve the puzzle using A*.
void aStar(int board[3][3]) {
    priority_queue<Node, vector<Node>, LowerPriority> open;
    map<string, int> bestG;

    int exploredStates = 0;

    int rowChange[] = {-1, 1, 0, 0};
    int colChange[] = {0, 0, -1, 1};
    string directions[] = {"Up", "Down", "Left", "Right"};

    Node start;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            start.board[i][j] = board[i][j];
        }
    }

    start.g = 0;
    start.h = manhattanDistance(board);

    bestG[boardKey(board)] = 0;
    open.push(start);

    while (!open.empty()) {
        Node current = selectNextState(open);

        if (current.g > bestG[boardKey(current.board)]) {
            continue;
        }

        // Count states actually processed by A*.
        exploredStates++;

        if (current.h == 0) {
            cout << "\nMinimum moves: " << current.g << endl;

            for (int i = 0; i < current.g; i++) {
                int direction = current.moves[i];
                cout << "Move " << i + 1 << ": "
                     << directions[direction] << endl;
            }

            cout << "\nGoal Board:\n";
            printBoard(current.board);

            cout << "\nExplored states: " << exploredStates << endl;

            return;
        }

        int row = -1, col = -1;

        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (current.board[i][j] == 0) {
                    row = i;
                    col = j;
                }
            }
        }

        for (int i = 0; i < 4; i++) {
            int newRow = row + rowChange[i];
            int newCol = col + colChange[i];

            if (newRow >= 0 && newRow < 3 &&
                newCol >= 0 && newCol < 3) {

                Node next = current;

                next.board[row][col] = next.board[newRow][newCol];
                next.board[newRow][newCol] = 0;

                next.g = current.g + 1;

                string key = boardKey(next.board);

                if (bestG.count(key) == 0 || next.g < bestG[key]) {
                    bestG[key] = next.g;
                    next.h = manhattanDistance(next.board);
                    next.moves.push_back(i);

                    open.push(next);
                }
            }
        }
    }

    cout << "No solution found." << endl;
    cout << "Explored states: " << exploredStates << endl;
}

int main() {
    int board[3][3] = {
        {1, 2, 3},
        {4, 0, 6},
        {7, 5, 8}
    };

    cout << "Initial Board:\n";
    printBoard(board);

    if (isSolvable(board)) {
        cout << "\nPuzzle is solvable!\n";

        // Measure the execution time of A*.
        auto startTime = chrono::high_resolution_clock::now();

        aStar(board);

        auto endTime = chrono::high_resolution_clock::now();

        chrono::duration<double, milli> duration = endTime - startTime;

        cout << "\nExecution time: " << duration.count()
             << " milliseconds" << endl;
    }
    else {
        cout << "\nPuzzle is NOT solvable!\n";
    }

    return 0;
}
