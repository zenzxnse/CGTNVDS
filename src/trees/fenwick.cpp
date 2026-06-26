// fenwick.cpp  -  Fenwick Tree (a.k.a. Binary Indexed Tree, BIT).
//
// A Fenwick tree solves the same "prefix sum with updates" problem as a sum
// segment tree, but with less code and less memory. It is the tool of choice
// when you only need prefix sums (and therefore range sums by subtraction).
//
// The trick is in the indexing. Each index i is made responsible for a range of
// the array whose length is the lowest set bit of i. The expression i & (-i)
// isolates that lowest set bit, and adding or subtracting it walks between the
// O(log n) indices that a query or update needs to touch. You do not need to
// follow the bit math to use the structure; the two loops below are the whole
// implementation.
//
// Complexity: point update O(log n), prefix sum O(log n). Uses 1-based indexing
// internally because the bit trick relies on index 0 being unused.
//
// Build: g++ -std=c++23 -O2 -Wall -Wextra -o bin/trees/fenwick src/trees/fenwick.cpp

#include <iostream>
#include <format>
#include <vector>

class Fenwick {
public:
    explicit Fenwick(int n) : tree(n + 1, 0) {} // indices 1..n

    // Add delta to position i (1-based).
    void add(int i, long long delta) {
        for (; i < std::ssize(tree); i += i & (-i))
            tree[i] += delta;
    }

    // Sum of positions 1..i (a prefix sum).
    long long prefix_sum(int i) const {
        long long s = 0;
        for (; i > 0; i -= i & (-i))
            s += tree[i];
        return s;
    }

    // Sum of the inclusive range [l, r], by subtracting two prefixes.
    long long range_sum(int l, int r) const {
        return prefix_sum(r) - prefix_sum(l - 1);
    }

private:
    std::vector<long long> tree;
};

int main() {
    // Values at 1-based positions 1..8.
    std::vector<int> values{3, 2, 5, 1, 4, 6, 2, 7};
    Fenwick fen(static_cast<int>(values.size()));
    for (int i = 0; i < std::ssize(values); ++i)
        fen.add(i + 1, values[i]); // load the data

    std::cout << "Values (1-based): ";
    for (int v : values) std::cout << v << ' ';
    std::cout << "\n\n";

    std::cout << std::format("prefix_sum(5)  = {} (3+2+5+1+4)\n", fen.prefix_sum(5));
    std::cout << std::format("range_sum(3,6) = {} (5+1+4+6)\n", fen.range_sum(3, 6));

    std::cout << "\nadd 10 to position 4\n";
    fen.add(4, 10);
    std::cout << std::format("range_sum(3,6) after update = {} (5+11+4+6)\n",
                             fen.range_sum(3, 6));
}
