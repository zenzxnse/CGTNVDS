// sudoku.cpp  -  A Sudoku solver: backtracking on a 9x9 grid.
//
// Fill the grid so every row, every column, and every 3x3 box contains the
// digits 1..9 exactly once. The solver is the same backtracking pattern as the
// rest of this folder, applied to one empty cell at a time:
//
//   1. Find the next empty cell. If there is none, the grid is solved.
//   2. Try digits 1..9 in it. For each digit that does not already appear in the
//      cell's row, column, or 3x3 box:
//        - write it and recurse;
//        - if the recursion fails, ERASE it (backtrack) and try the next digit.
//   3. If no digit works, return failure so the previous cell backtracks.
//
// What makes this efficient is that the validity check prunes the search early:
// the moment a partial grid becomes inconsistent, that whole branch is abandoned
// instead of explored to the bottom.
//
// Build: g++ -std=c++23 -O2 -Wall -Wextra -o bin/backtracking/sudoku src/backtracking/sudoku.cpp

#include <iostream>
#include <format>
#include <array>

using Grid = std::array<std::array<int, 9>, 9>; // 0 marks an empty cell

bool can_place(const Grid& g, int row, int col, int d) {
    for (int i = 0; i < 9; ++i) {
        if (g[row][i] == d) return false;   // already in this row
        if (g[i][col] == d) return false;   // already in this column
    }
    int br = (row / 3) * 3, bc = (col / 3) * 3; // top-left of the 3x3 box
    for (int r = 0; r < 3; ++r)
        for (int c = 0; c < 3; ++c)
            if (g[br + r][bc + c] == d) return false; // already in this box
    return true;
}

bool solve(Grid& g) {
    for (int row = 0; row < 9; ++row) {
        for (int col = 0; col < 9; ++col) {
            if (g[row][col] != 0) continue;        // skip filled cells
            for (int d = 1; d <= 9; ++d) {
                if (can_place(g, row, col, d)) {
                    g[row][col] = d;               // try d
                    if (solve(g)) return true;     // recurse on the rest
                    g[row][col] = 0;               // BACKTRACK: erase and retry
                }
            }
            return false; // no digit fit here: signal the caller to backtrack
        }
    }
    return true; // no empty cell remained: solved
}

void print(const Grid& g) {
    for (int r = 0; r < 9; ++r) {
        if (r % 3 == 0) std::cout << "   +-------+-------+-------+\n";
        std::cout << "   ";
        for (int c = 0; c < 9; ++c) {
            if (c % 3 == 0) std::cout << "| ";
            std::cout << (g[r][c] == 0 ? '.' : char('0' + g[r][c])) << ' ';
        }
        std::cout << "|\n";
    }
    std::cout << "   +-------+-------+-------+\n";
}

int main() {
    // A well-known puzzle (0 = blank).
    Grid puzzle{{
        {5, 3, 0, 0, 7, 0, 0, 0, 0},
        {6, 0, 0, 1, 9, 5, 0, 0, 0},
        {0, 9, 8, 0, 0, 0, 0, 6, 0},
        {8, 0, 0, 0, 6, 0, 0, 0, 3},
        {4, 0, 0, 8, 0, 3, 0, 0, 1},
        {7, 0, 0, 0, 2, 0, 0, 0, 6},
        {0, 6, 0, 0, 0, 0, 2, 8, 0},
        {0, 0, 0, 4, 1, 9, 0, 0, 5},
        {0, 0, 0, 0, 8, 0, 0, 7, 9},
    }};

    std::cout << "Puzzle (. = blank):\n";
    print(puzzle);

    if (solve(puzzle)) {
        std::cout << "\nSolved:\n";
        print(puzzle);
    } else {
        std::cout << "\nThis puzzle has no solution.\n";
    }
}
