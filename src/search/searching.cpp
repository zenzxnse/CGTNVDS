// searching.cpp  -  Searching: from linear scan to "binary search on the answer".
//
// Searching means locating a value, or the position where it belongs, inside a
// collection. The graph searches BFS and DFS live in the graphs folder; this
// file covers searching over arrays and over ranges of numbers.
//
// The progression:
//   1. Linear search    : O(n), works on any data.
//   2. Binary search    : O(log n), needs SORTED data; halve the range each step.
//   3. lower_bound / upper_bound : binary search variants that find a boundary
//      rather than an exact match (where would x go? how many are < x?).
//   4. Binary search on the answer : the powerful idea that you can binary-search
//      over a space of possible ANSWERS, not just array indices, whenever a
//      yes/no test on a candidate answer is "monotonic" (once true, stays true).
//
// Build: g++ -std=c++23 -O2 -Wall -Wextra -o bin/search/searching src/search/searching.cpp

#include <iostream>
#include <format>
#include <vector>

// 1. Linear search: check each element. The only option on unsorted data.
int linear_search(const std::vector<int>& a, int target) {
    for (int i = 0; i < std::ssize(a); ++i)
        if (a[i] == target) return i;
    return -1;
}

// 2. Binary search on SORTED data. Keep a window [lo, hi]; compare the middle to
// the target and throw away the half that cannot contain it. Note the (lo + hi)
// midpoint is written as lo + (hi - lo) / 2 to avoid integer overflow on large
// indices.
int binary_search(const std::vector<int>& a, int target) {
    int lo = 0, hi = static_cast<int>(a.size()) - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] == target) return mid;
        if (a[mid] < target)  lo = mid + 1; // target is in the right half
        else                  hi = mid - 1; // target is in the left half
    }
    return -1;
}

// 3a. lower_bound: index of the FIRST element >= target (where target would be
// inserted to keep the array sorted). This is how std::lower_bound works.
int lower_bound_index(const std::vector<int>& a, int target) {
    int lo = 0, hi = static_cast<int>(a.size()); // note: hi is one past the end
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] < target) lo = mid + 1; // mid is too small, go right
        else                 hi = mid;     // mid might be the answer, keep it
    }
    return lo;
}

// 3b. upper_bound: index of the FIRST element > target. The count of elements
// equal to target is upper_bound - lower_bound.
int upper_bound_index(const std::vector<int>& a, int target) {
    int lo = 0, hi = static_cast<int>(a.size());
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] <= target) lo = mid + 1;
        else                  hi = mid;
    }
    return lo;
}

// 4. Binary search on the answer.
// Question: given logs of these lengths, what is the smallest "cut length" L so
// that cutting every log into L-sized pieces yields at least `needed` pieces?
// The test "does length L produce enough pieces?" is MONOTONIC: smaller L always
// gives at least as many pieces as larger L. So the lengths that pass form a
// prefix, and we can binary-search for the boundary instead of trying every L.
long long pieces_at_length(const std::vector<long long>& logs, long long L) {
    long long total = 0;
    for (long long len : logs) total += len / L; // whole pieces from this log
    return total;
}

long long largest_piece_length(const std::vector<long long>& logs, long long needed) {
    long long lo = 1, hi = 0;
    for (long long len : logs) hi = std::max(hi, len); // longest log is the cap
    long long best = 0;
    while (lo <= hi) {
        long long mid = lo + (hi - lo) / 2;
        if (pieces_at_length(logs, mid) >= needed) {
            best = mid;        // mid works; try to do even better (longer pieces)
            lo = mid + 1;
        } else {
            hi = mid - 1;      // mid is too long, not enough pieces
        }
    }
    return best;
}

int main() {
    std::vector<int> sorted{1, 3, 3, 3, 5, 7, 9, 11};
    std::cout << "Sorted array: ";
    for (int x : sorted) std::cout << x << ' ';
    std::cout << "\n\n";

    std::cout << "1. linear_search(7)   -> index " << linear_search(sorted, 7) << '\n';
    std::cout << "2. binary_search(7)   -> index " << binary_search(sorted, 7) << '\n';
    std::cout << "   binary_search(8)   -> index " << binary_search(sorted, 8) << " (not found)\n";

    std::cout << std::format("3. lower_bound(3)     -> index {} (first 3)\n",
                             lower_bound_index(sorted, 3));
    std::cout << std::format("   upper_bound(3)     -> index {} (first past the 3s)\n",
                             upper_bound_index(sorted, 3));
    std::cout << std::format("   count of 3s        -> {}\n",
                             upper_bound_index(sorted, 3) - lower_bound_index(sorted, 3));

    std::vector<long long> logs{7, 9, 4, 12};
    long long needed = 6;
    std::cout << std::format(
        "\n4. Binary search on the answer:\n"
        "   logs of length {{7, 9, 4, 12}}, need {} pieces.\n"
        "   largest piece length that still yields {} pieces = {}\n",
        needed, needed, largest_piece_length(logs, needed));
}
