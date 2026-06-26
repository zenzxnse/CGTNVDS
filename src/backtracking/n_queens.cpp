// n_queens.cpp  -  The N-Queens problem, the textbook backtracking example.
//
// Place N queens on an N x N chessboard so that none attack another. Queens
// attack along rows, columns, and both diagonals. Since no two queens can share
// a row, we place exactly one queen per row and only have to choose its column,
// which shrinks the search a lot.
//
// Same backtracking pattern as the maze: for the current row, try each column;
// if placing a queen there is safe, recurse to the next row; if the recursion
// fails (or we want all solutions, after it returns), REMOVE the queen and try
// the next column.
//
// The key to making it fast is an O(1) safety check. A queen at (row, col)
// occupies one column and two diagonals. We track which are used with three
// boolean arrays:
//   - col[c]            : column c is occupied
//   - diag[row + col]   : the "/" diagonals share a constant row + col
//   - anti[row - col + N]: the "\" diagonals share a constant row - col
//
// Build: g++ -std=c++23 -O2 -Wall -Wextra -o bin/backtracking/n_queens src/backtracking/n_queens.cpp

#include <iostream>
#include <format>
#include <vector>

class NQueens {
public:
    explicit NQueens(int n)
        : N(n), col(n, false), diag(2 * n, false), anti(2 * n, false), placement(n, -1) {}

    int count_solutions() {
        solutions = 0;
        first_solution.clear();
        place_row(0);
        return solutions;
    }

    const std::vector<int>& example() const { return first_solution; }

private:
    int N;
    int solutions = 0;
    std::vector<bool> col, diag, anti;
    std::vector<int> placement;       // placement[r] = column of the queen in row r
    std::vector<int> first_solution;  // saved copy of the first full placement

    void place_row(int row) {
        if (row == N) {                       // all rows filled: a solution
            ++solutions;
            if (first_solution.empty()) first_solution = placement;
            return;
        }
        for (int c = 0; c < N; ++c) {
            if (col[c] || diag[row + c] || anti[row - c + N]) continue; // attacked
            // Place the queen and mark its lines.
            col[c] = diag[row + c] = anti[row - c + N] = true;
            placement[row] = c;

            place_row(row + 1);               // recurse to the next row

            // BACKTRACK: remove the queen and unmark its lines.
            col[c] = diag[row + c] = anti[row - c + N] = false;
            placement[row] = -1;
        }
    }
};

int main() {
    std::cout << "Number of solutions to the N-Queens problem:\n";
    for (int n = 1; n <= 9; ++n) {
        NQueens q(n);
        std::cout << std::format("   N = {} : {} solution(s)\n", n, q.count_solutions());
    }

    // Show one solution for N = 8.
    NQueens q8(8);
    q8.count_solutions();
    std::cout << "\nOne solution for N = 8 (Q = queen):\n";
    for (int r = 0; r < 8; ++r) {
        std::cout << "   ";
        for (int c = 0; c < 8; ++c)
            std::cout << (q8.example()[r] == c ? 'Q' : '.') << ' ';
        std::cout << '\n';
    }
}
