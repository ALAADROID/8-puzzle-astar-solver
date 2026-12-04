# 8-Puzzle Solver Using A* Search Algorithm

## Project Overview

This project aims to develop an AI-based program that automatically solves the **8-Puzzle game** using the **A* Search Algorithm**.

The 8-Puzzle consists of a 3×3 board containing eight numbered tiles and one empty space. The objective is to rearrange the tiles until they reach a predefined goal state.

The program will search for a solution by exploring possible tile movements and finding an efficient path from the initial state to the goal state.

## AI Techniques and Algorithms

The project uses the following concepts:

- **A* Search Algorithm:** An informed search algorithm used to find an efficient path to the goal state.
- **Manhattan Distance:** A heuristic function that estimates the remaining distance by calculating how far each tile is from its correct position.
- **Priority Queue:** A data structure used to prioritize states with the lowest estimated total cost.

A* evaluates each state using the following function:

\[
f(n) = g(n) + h(n)
\]

Where:
- `g(n)` represents the cost of reaching the current state.
- `h(n)` represents the estimated cost from the current state to the goal.
- `f(n)` represents the estimated total cost.

## Technologies

- **Programming Language:** C++
- **Development Environment:** Visual Studio Code
- **Algorithm:** A* Search
- **Heuristic Function:** Manhattan Distance

## Project Objectives

- Understand and implement the A* Search Algorithm.
- Apply heuristic search to a practical problem.
- Find a solution to the 8-Puzzle automatically.
- Display the sequence of moves from the initial state to the goal state.
- Evaluate the algorithm's performance through different test cases.
