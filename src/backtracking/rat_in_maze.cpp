// rat_in_maze.cpp  -  The gentlest introduction to backtracking.
//
// Backtracking is just disciplined trial and error: try a move, recurse, and if
// it leads nowhere, UNDO the move and try the next option. Every problem in this
// folder (N-Queens, N-Knights, Sudoku) is the same pattern; this one is the
// easiest to see it in.
//
// Problem: a rat sits at the top-left of a grid and wants the bottom-right. Some
// cells are open (1) and some are walls (0). It may step up, down, left, or
// right onto open cells. Find a path.
//
// The pattern, which you will see repeated:
//   1. If we reached the goal, record success.
//   2. Otherwise try each move in turn:
//        - if the move is legal, MARK the cell and recurse;
//        - if the recursion fails, UNMARK the cell (this is the "backtrack")
//          and try the next move.
//   3. If no move works, return failure so the caller backtracks.
//
// Build: g++ -std=c++23 -O2 -Wall -Wextra -o bin/backtracking/rat_in_maze src/backtracking/rat_in_maze.cpp

#include <iostream>
#include <format>
#include <vector>

using Grid = std::vector<std::vector<int>>;

// Four moves and their human-readable names, in a fixed try-order.
const int dr[4] = {-1, +1, 0, 0};
const int dc[4] = {0, 0, -1, +1};

bool in_bounds(const Grid& m, int r, int c) {
    return r >= 0 && r < std::ssize(m) && c >= 0 && c < std::ssize(m[0]);
}

// solution[r][c] = 1 marks the cells on the path we are currently trying.
bool solve(const Grid& maze, int r, int c, Grid& solution) {
    int R = static_cast<int>(maze.size()), C = static_cast<int>(maze[0].size());

    if (r == R - 1 && c == C - 1) {   // reached the goal
        solution[r][c] = 1;
        return true;
    }

    solution[r][c] = 1;               // tentatively step onto this cell
    for (int k = 0; k < 4; ++k) {
        int nr = r + dr[k], nc = c + dc[k];
        if (in_bounds(maze, nr, nc) && maze[nr][nc] == 1 && solution[nr][nc] == 0) {
            if (solve(maze, nr, nc, solution)) return true; // this move worked
        }
    }
    solution[r][c] = 0;               // BACKTRACK: undo the step, none worked
    return false;
}

int main() {
    // 1 = open, 0 = wall. There is a path; some routes are dead ends, which is
    // where backtracking earns its keep.
    Grid maze{
        {1, 0, 0, 0},
        {1, 1, 0, 1},
        {0, 1, 0, 0},
        {1, 1, 1, 1},
    };
    int R = static_cast<int>(maze.size()), C = static_cast<int>(maze[0].size());
    Grid solution(R, std::vector<int>(C, 0));

    std::cout << "Maze (1 = open, 0 = wall):\n";
    for (auto& row : maze) {
        std::cout << "   ";
        for (int x : row) std::cout << x << ' ';
        std::cout << '\n';
    }

    if (solve(maze, 0, 0, solution)) {
        std::cout << "\nA path was found (* marks the route):\n";
        for (int r = 0; r < R; ++r) {
            std::cout << "   ";
            for (int c = 0; c < C; ++c)
                std::cout << (solution[r][c] ? '*' : '.') << ' ';
            std::cout << '\n';
        }
    } else {
        std::cout << "\nNo path exists.\n";
    }
}
