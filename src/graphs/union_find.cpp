// union_find.cpp  -  Union-Find (Disjoint Set Union, DSU): track groupings fast.
//
// Union-Find maintains a collection of disjoint sets and answers two questions
// quickly: "merge the sets containing a and b" (union) and "are a and b in the
// same set?" (find/connected). It is the engine behind Kruskal's MST, behind
// detecting cycles in an undirected graph as you add edges, and behind any
// "are these two things connected yet?" problem.
//
// Representation: each element points to a parent; following parents leads to a
// representative "root" for the set. Two optimizations make it almost O(1):
//
//   - Path compression: during find, point every node directly at the root, so
//     future finds are flat.
//   - Union by rank: attach the shorter tree under the taller one, so trees stay
//     shallow.
//
// Together these give an amortized cost per operation of O(alpha(n)), where
// alpha is the inverse Ackermann function: it is at most about 4 for any input
// that fits in the universe, so effectively constant.
//
// Build: g++ -std=c++23 -O2 -Wall -Wextra -o bin/graphs/union_find src/graphs/union_find.cpp

#include <iostream>
#include <format>
#include <vector>
#include <numeric>

class UnionFind {
public:
    explicit UnionFind(int n) : parent(n), rank_(n, 0), set_count(n) {
        std::iota(parent.begin(), parent.end(), 0); // each element is its own set
    }

    // Find the representative of x's set, compressing the path on the way.
    int find(int x) {
        if (parent[x] != x) parent[x] = find(parent[x]); // point straight at root
        return parent[x];
    }

    // Merge the sets of a and b. Returns false if they were already together.
    bool unite(int a, int b) {
        int ra = find(a), rb = find(b);
        if (ra == rb) return false;
        if (rank_[ra] < rank_[rb]) std::swap(ra, rb); // attach shorter under taller
        parent[rb] = ra;
        if (rank_[ra] == rank_[rb]) ++rank_[ra];
        --set_count;
        return true;
    }

    bool connected(int a, int b) { return find(a) == find(b); }
    int count() const { return set_count; } // number of disjoint sets remaining

private:
    std::vector<int> parent, rank_;
    int set_count;
};

int main() {
    UnionFind uf(6); // elements 0..5, each in its own set
    std::cout << std::format("Start: {} separate sets (0..5)\n", uf.count());

    auto join = [&](int a, int b) {
        uf.unite(a, b);
        std::cout << std::format("  unite({}, {}) -> {} sets remain\n", a, b, uf.count());
    };
    join(0, 1);
    join(2, 3);
    join(0, 3); // merges {0,1} with {2,3}

    std::cout << '\n';
    std::cout << std::format("connected(1, 2)? {}  (1-0-3-2 path of unions)\n", uf.connected(1, 2));
    std::cout << std::format("connected(1, 4)? {}  (4 is still on its own)\n", uf.connected(1, 4));
    std::cout << std::format("connected(4, 5)? {}\n", uf.connected(4, 5));

    // Bonus: use it to detect a cycle while adding undirected edges.
    std::cout << "\nCycle detection while adding undirected edges to 4 vertices:\n";
    UnionFind g(4);
    auto add_edge = [&](int a, int b) {
        if (!g.unite(a, b))
            std::cout << std::format("  edge {}-{} closes a CYCLE\n", a, b);
        else
            std::cout << std::format("  edge {}-{} added (no cycle yet)\n", a, b);
    };
    add_edge(0, 1);
    add_edge(1, 2);
    add_edge(2, 3);
    add_edge(3, 0); // connects two vertices already linked: a cycle
}
