// segment_tree.cpp  -  Segment Tree: fast range queries with point updates.
//
// Problem it solves: given an array, answer many "combine everything from index
// l to r" questions (sum, minimum, maximum, gcd, ...) while ALSO allowing the
// array to change. A plain array answers a range query in O(n) by scanning. A
// prefix-sum array answers range SUM in O(1) but breaks as soon as you update a
// value. A segment tree gives you both: O(log n) per query AND O(log n) per
// update, for any associative combine operation.
//
// Idea: build a binary tree over the array where each leaf is one element and
// each internal node stores the combined value of its range. A query walks down
// only the O(log n) nodes whose ranges it needs; an update fixes only the
// O(log n) nodes on the path from one leaf to the root.
//
// Complexity: build O(n), query O(log n), point update O(log n).
//
// This implementation is generic over the combine operation, so the same code
// serves sum and min (and would serve max, gcd, ... by adding an op struct).
//
// Build: g++ -std=c++23 -O2 -Wall -Wextra -o bin/trees/segment_tree src/trees/segment_tree.cpp

#include <iostream>
#include <format>
#include <vector>
#include <algorithm>
#include <limits>

struct SumOp {
    int operator()(int a, int b) const { return a + b; }
    static constexpr int identity = 0; // combining with identity changes nothing
};

struct MinOp {
    int operator()(int a, int b) const { return std::min(a, b); }
    static constexpr int identity = std::numeric_limits<int>::max();
};

template <class Op>
class SegmentTree {
public:
    explicit SegmentTree(const std::vector<int>& data)
        : n(static_cast<int>(data.size())), tree(4 * data.size(), Op::identity) {
        if (n > 0) build(1, 0, n - 1, data);
    }

    // Set position idx to value v.
    void update(int idx, int v) { update(1, 0, n - 1, idx, v); }

    // Combine over the inclusive range [l, r].
    int query(int l, int r) const { return query(1, 0, n - 1, l, r); }

private:
    int n;
    std::vector<int> tree;
    Op op;

    void build(int node, int lo, int hi, const std::vector<int>& data) {
        if (lo == hi) { tree[node] = data[lo]; return; }
        int mid = (lo + hi) / 2;
        build(2 * node, lo, mid, data);
        build(2 * node + 1, mid + 1, hi, data);
        tree[node] = op(tree[2 * node], tree[2 * node + 1]);
    }

    void update(int node, int lo, int hi, int idx, int v) {
        if (lo == hi) { tree[node] = v; return; }
        int mid = (lo + hi) / 2;
        if (idx <= mid) update(2 * node, lo, mid, idx, v);
        else            update(2 * node + 1, mid + 1, hi, idx, v);
        tree[node] = op(tree[2 * node], tree[2 * node + 1]);
    }

    int query(int node, int lo, int hi, int l, int r) const {
        if (r < lo || hi < l) return Op::identity; // this node's range is outside
        if (l <= lo && hi <= r) return tree[node];  // fully inside: use stored value
        int mid = (lo + hi) / 2;
        return op(query(2 * node, lo, mid, l, r),
                  query(2 * node + 1, mid + 1, hi, l, r));
    }
};

int main() {
    std::vector<int> data{2, 1, 5, 3, 4, 8, 6, 7};
    std::cout << "Array: ";
    for (int x : data) std::cout << x << ' ';
    std::cout << "\n\n";

    SegmentTree<SumOp> sum(data);
    std::cout << "-- Range SUM tree --\n";
    std::cout << std::format("sum of [0..7] = {}\n", sum.query(0, 7));
    std::cout << std::format("sum of [2..5] = {}\n", sum.query(2, 5)); // 5+3+4+8 = 20
    std::cout << "update index 3 from 3 to 10\n";
    sum.update(3, 10);
    std::cout << std::format("sum of [2..5] after update = {}\n", sum.query(2, 5)); // 5+10+4+8 = 27

    SegmentTree<MinOp> mn(data);
    std::cout << "\n-- Range MIN tree (same code, different op) --\n";
    std::cout << std::format("min of [0..7] = {}\n", mn.query(0, 7)); // 1
    std::cout << std::format("min of [3..5] = {}\n", mn.query(3, 5)); // min(3,4,8) = 3
}
