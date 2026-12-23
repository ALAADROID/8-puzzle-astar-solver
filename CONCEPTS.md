# Important AI Concepts – 8-Puzzle A* Solver

## 1. A* Search Algorithm

A* is an informed search algorithm used to find the shortest path from an initial state to a goal state.

It selects the most promising state using:

`f(n) = g(n) + h(n)`

**Why did we use it?**

We used A* because we want to solve the 8-puzzle with the minimum number of moves. It uses a heuristic to guide the search instead of exploring states blindly.

## 2. Heuristic Function

A heuristic is an estimate of the cost or distance from the current state to the goal state.

In A*, the heuristic is represented by `h(n)`.

**Why did we use it?**

It helps A* choose states that appear closer to the goal, making the search more efficient.

## 3. Manhattan Distance

Manhattan Distance calculates how far each numbered tile is from its correct position.

For each tile, we calculate:

`Distance = |Current Row - Goal Row| + |Current Column - Goal Column|`

Then, we add the distances of all numbered tiles. The empty tile (0) is ignored.

**Why did we use it?**

It estimates the minimum number of moves still needed to solve the puzzle. It helps A* search toward the goal efficiently.

## 4. Admissible Heuristic

An admissible heuristic never overestimates the actual minimum cost to reach the goal.

**Why is it important?**

Manhattan Distance is admissible for the 8-puzzle. This property helps A* guarantee an optimal solution when using the standard search conditions.

## 5. Path Cost – g(n)

`g(n)` represents the actual cost from the initial state to the current state.

In our project, every move costs 1.

For example, if a state is reached after 3 moves:

`g(n) = 3`

## 6. Heuristic Cost – h(n)

`h(n)` represents the estimated remaining cost from the current state to the goal.

In our project, this value is calculated using Manhattan Distance.

## 7. Evaluation Function – f(n)

`f(n)` is the total estimated cost of a solution path through a state.

`f(n) = g(n) + h(n)`

A* prioritizes the state with the lowest `f(n)` value.

## 8. State Space

The state space is the collection of all possible board configurations that can be reached by making legal moves.

In our project, each different 3×3 board configuration represents a state.

## 9. Node

A node represents a state being processed by the search algorithm.

In our implementation, each Node stores:
- `board`: The current board configuration.
- `g`: The actual path cost.
- `h`: The heuristic value.
- `moves`: The sequence of moves used to reach this state.

## 10. Priority Queue

A priority queue is a data structure that retrieves elements according to their priority.

**Why did we use it?**

We use it to select the state with the lowest `f(n)` value, allowing A* to process the most promising state first.

## 11. Inversion

An inversion occurs when a larger numbered tile appears before a smaller numbered tile in the flattened board sequence, ignoring the empty tile (0).

For example:

`1 2 3 4 5 6 8 7`

There is one inversion because 8 appears before 7.

## 12. Solvability Check

The solvability check determines whether a board configuration can reach the goal state.

For a 3×3 puzzle:
- Even number of inversions → Solvable.
- Odd number of inversions → Unsolvable.

**Why did we use it?**

It prevents A* from searching configurations that cannot reach the goal.

## 13. Successor States

Successor states are the new board configurations generated from the current state by performing legal moves.

In our project, the empty tile can move:
- Up
- Down
- Left
- Right

Only moves that stay inside the board are allowed.

## 14. Goal State

The goal state is the target configuration that the search algorithm tries to reach.

Our goal state is:

```text
1 2 3
4 5 6
7 8 0
```

When the Manhattan Distance becomes zero, the goal has been reached.

## 15. Explored States

Explored states are the states that A* removes from the priority queue and actually processes.

In our implementation, the goal state is also counted as an explored state.

## 16. Optimal Solution

An optimal solution is a solution that has the lowest possible total cost.

In our project, it means solving the puzzle using the minimum number of moves.

A* with Manhattan Distance guarantees an optimal solution for the 8-puzzle under the standard conditions used by our implementation.

## 17. Best Known Path Cost – bestG

`bestG` stores the lowest known path cost (`g`) for each board configuration.

**Why did we use it?**

It helps prevent processing outdated paths and allows the algorithm to update a state when a shorter path is found.

---

## Quick Summary

| Concept | Meaning |
|---|---|
| A* | Search algorithm for finding an optimal path |
| Heuristic | Estimate of the remaining cost |
| Manhattan Distance | Sum of tile distances from their goal positions |
| g(n) | Actual cost so far |
| h(n) | Estimated remaining cost |
| f(n) | Total estimated cost: g(n) + h(n) |
| State | A board configuration |
| Node | A state with its search information |
| Priority Queue | Selects the lowest-priority-cost state first |
| Inversion | A pair of tiles in the wrong relative order |
| Solvability Check | Determines whether a solution is possible |
| Successor | A state generated by a legal move |
| Explored State | A state actually processed by A* |
| bestG | Lowest known path cost for each state |

## Quick Summary

| Concept | Meaning |
|---|---|
| State-Space | All possible board configurations and legal transitions (9! = 362,880 total; 181,440 reachable) |
| Initial State | Starting board configuration (configured directly in `main()`) |
| Goal State | Target board configuration (`1 2 3 / 4 5 6 / 7 8 0`, where `h(n) = 0`) |
| State | A board configuration |
| Tile vs. Cell | A **tile** is a movable number (`1–8`); a **cell** is a fixed `(row, col)` position on the 3×3 grid |
| Empty Position (`0`) | Blank slot swapped with adjacent tiles; excluded from Manhattan Distance |
| Node | A state with its search information (`board`, `g`, `h`, and `moves` vector) |
| Successor | A state generated by a legal move (Up, Down, Left, or Right inside `[0, 2]`) |
| Informed Search | Search guided toward the goal using a heuristic `h(n)` (unlike blind BFS/DFS) |
| A* | Informed search algorithm for finding an optimal path |
| Heuristic | Estimate of the remaining cost to the goal |
| Admissible Heuristic | A heuristic that never overestimates true remaining cost, guaranteeing A* optimality |
| Misplaced Tiles (`h₁`) | Simpler heuristic counting out-of-place tiles; dominated by Manhattan Distance (`h₂`) |
| Manhattan Distance (`h₂`) | Sum of horizontal and vertical distances of tiles `1–8` from their goal positions |
| `g(n)` | Actual cost (number of moves) so far |
| `h(n)` | Estimated remaining cost to the goal |
| `f(n)` | Total estimated cost: `g(n) + h(n)` |
| Completeness & Optimality | A* always finds a solution if solvable (complete) with minimum moves (optimal) |
| Priority Queue | Min-heap that selects the lowest-priority-cost state first |
| `LowerPriority` | Custom comparator ordering the queue by lowest `f = g + h` (tie-breaking on smaller `h`) |
| `boardKey()` | Converts the 3×3 `int` board into a 9-character string key for `map<string, int>` |
| `bestG` | Lowest known path cost `g` for each state (prevents cycles and worse revisits) |
| Stale Entry | Outdated queue item skipped when `current.g > bestG[key]` |
| Explored State | A state actually processed by A* after passing the stale check (excludes stale entries) |
| Inversion | A pair of numbered tiles (`1–8`) in the wrong relative order (`tiles[i] > tiles[j]`) |
| Inversion Parity | Rule that a 3×3 puzzle is solvable if and only if its inversion count is even |
| Solvability Check | Determines before A* runs whether a solution is possible (`isSolvable()`) |
| Execution Timer (`chrono`) | High-resolution clock measuring only the `aStar()` execution time |
