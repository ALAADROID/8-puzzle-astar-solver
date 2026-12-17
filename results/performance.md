# 8-Puzzle Solver Using A* Search Algorithm

Test Results and Performance Measurements

## Test 1: Solvable Puzzle (2 Moves)
Initial board:  
1 2 3  
4 0 6  
7 5 8

Observed result:
- Puzzle status: Solvable
- Minimum moves: 2
- Move sequence: Down -> Right
- Explored states: 3
- Execution time: 0.095634 milliseconds


## Test 2: Already Solved Puzzle (0 Moves)
Initial board:  
1 2 3  
4 5 6  
7 8 0

Observed result:
- Puzzle status: Solvable
- Minimum moves: 0
- Explored states: 1
- Execution time: 0.032298 milliseconds


## Test 3: Unsolvable Puzzle
Initial board:  
1 2 3  
4 5 6  
8 7 0

Observed result:
- Puzzle status: NOT Solvable
- Inversion count: 1 (odd)
- A* search: Not executed; the solvability check rejected the board first.
- Explored states / execution time: Not applicable because A* was not executed.


Measurement note:
Execution times are the values observed in the reported runs. They are single-run
measurements and may vary with the compiler, machine, and system load. The timer
in the current program measures the call to aStar() only; it does not include
the solvability check or initial-board printing.
