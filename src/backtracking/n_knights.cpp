// n_knights.cpp  -  Placing non-attacking knights, the N-Queens idea on knights.
//
// Sibling problem to N-Queens: place K knights on an N x N board so that none
// attacks another. A knight moves in an "L" (two squares one way, one square
// perpendicular), so unlike a queen it does NOT slide along rows or diagonals;
// it jumps to up to eight specific squares. That changes the safety test but not
// the backtracking shape.
//
// Because knights are not confined one-per-row, we walk the board cell by cell
// in a fixed order and, at each cell, branch two ways: place a knight here (if
// it attacks none already placed) and recurse, or skip this cell and recurse.
// We count every arrangement that reaches K placed knights. Treating cells in a
// fixed order is what stops us from counting the same arrangement twice.
//
// Build: g++ -std=c++23 -O2 -Wall -Wextra -o bin/backtracking/n_knights src/backtracking/n_knights.cpp

#include <iostream>
#include <format>
#include <vector>

// The eight L-shaped knight moves.
const int kr[8] = {-2, -2, -1, -1, +1, +1, +2, +2};
const int kc[8] = {-1, +1, -2, +2, -2, +2, -1, +1};

class Knights {
public:
    Knights(int n, int k) : N(n), K(k), board(n, std::vector<bool>(n, false)) {}

    long long count_arrangements() {
        arrangements = 0;
        search(0, 0);          // start at cell (0,0) with 0 knights placed
        return arrangements;
    }

private:
    int N, K;
    long long arrangements = 0;
    std::vector<std::vector<bool>> board;

    bool safe(int r, int c) const {
        for (int i = 0; i < 8; ++i) {
            int nr = r + kr[i], nc = c + kc[i];
            if (nr >= 0 && nr < N && nc >= 0 && nc < N && board[nr][nc])
                return false; // a placed knight attacks (r,c)
        }
        return true;
    }

    // cell runs 0..N*N-1 in row-major order; placed counts knights so far.
    void search(int cell, int placed) {
        if (placed == K) { ++arrangements; return; } // got all K down
        if (cell == N * N) return;                    // ran out of board

        int r = cell / N, c = cell % N;

        // Branch 1: place a knight here if it is safe.
        if (safe(r, c)) {
            board[r][c] = true;
            search(cell + 1, placed + 1);
            board[r][c] = false;       // BACKTRACK
        }
        // Branch 2: leave this cell empty.
        search(cell + 1, placed);
    }
};

int main() {
    std::cout << "Ways to place K non-attacking knights on an N x N board:\n";

    struct Case { int n, k; };
    for (Case c : {Case{3,3}, Case{3,5}, Case{4,4}, Case{4,6}, Case{5,5}}) {
        Knights knights(c.n, c.k);
        std::cout << std::format("   N = {}, K = {} : {} arrangement(s)\n",
                                 c.n, c.k, knights.count_arrangements());
    }

    std::cout << "\nSanity check: on a 3x3 board the four corners and the center\n"
                 "are mutually non-attacking (knight jumps from any of them land\n"
                 "off-board or on an empty square), so the maximum is 5 knights.\n";
}
