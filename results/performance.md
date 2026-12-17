# 8-Puzzle A* Solver - Test Results

## Test 1: Solvable Puzzle (2 Moves)
Initial Board:  
1 2 3  
4 0 6  
7 5 8

Result:
- Status: Solvable
- Minimum moves: 2
- Move sequence: Down -> Right
- Explored states: 3
- Execution time: 0.095634 milliseconds


## Test 2: Already Solved Puzzle (0 Moves)
Initial Board:  
1 2 3  
4 5 6  
7 8 0

Result:
- Status: Solvable
- Minimum moves: 0
- Explored states: 1
- Execution time: 0.032298 milliseconds


## Test 3: Unsolvable Puzzle
Initial Board:  
1 2 3  
4 5 6  
8 7 0

Result:
- Status: NOT Solvable
- Reason: Odd number of inversions.
- A* was not executed because the solvability check rejected the puzzle.
