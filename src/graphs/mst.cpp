// mst.cpp  -  Minimum Spanning Tree: cheapest way to connect everything.
//
// Given a connected, undirected, weighted graph, a spanning tree is a subset of
// edges that connects all vertices with no cycle (so exactly V-1 edges). The
// MINIMUM spanning tree is the one with the least total weight. Think laying
// cable to connect every house for the least total length.
//
// Two classic greedy algorithms, both guaranteed to find an optimal MST:
//
//   - Prim's: grow ONE tree outward. Repeatedly add the cheapest edge that
//     joins a new vertex to the tree. With a min-heap: O(E log V).
//
//   - Kruskal's: consider ALL edges from cheapest to most expensive, adding each
//     one unless it would form a cycle. "Would it form a cycle?" is answered by
//     a union-find structure (see union_find.cpp). Sorting dominates: O(E log E).
//
// Both are greedy and both are provably correct because of the "cut property":
// the lightest edge crossing any split of the vertices is always safe to include.
//
// Build: g++ -std=c++23 -O2 -Wall -Wextra -o bin/graphs/mst src/graphs/mst.cpp

#include <iostream>
#include <format>
#include <vector>
#include <queue>
#include <tuple>
#include <algorithm>
#include <numeric>

using WGraph = std::vector<std::vector<std::pair<int, int>>>; // (neighbor, weight)

// Prim's algorithm starting from vertex 0. Returns total MST weight.
int prim(const WGraph& g) {
    int n = static_cast<int>(g.size());
    std::vector<bool> in_tree(n, false);
    // Min-heap of (edge weight, vertex it would add).
    using Item = std::pair<int, int>;
    std::priority_queue<Item, std::vector<Item>, std::greater<>> pq;
    pq.push({0, 0}); // start at vertex 0 with cost 0
    int total = 0, added = 0;
    std::cout << "   Prim adds vertices in order:";
    while (!pq.empty() && added < n) {
        auto [w, u] = pq.top(); pq.pop();
        if (in_tree[u]) continue;   // already connected: skip
        in_tree[u] = true;
        total += w;
        ++added;
        std::cout << ' ' << u;
        for (auto [v, weight] : g[u])
            if (!in_tree[v]) pq.push({weight, v});
    }
    std::cout << '\n';
    return total;
}

// A minimal union-find for Kruskal (the standalone version is union_find.cpp).
struct DSU {
    std::vector<int> parent, rank_;
    explicit DSU(int n) : parent(n), rank_(n, 0) { std::iota(parent.begin(), parent.end(), 0); }
    int find(int x) { return parent[x] == x ? x : parent[x] = find(parent[x]); }
    bool unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return false;              // same set: joining would make a cycle
        if (rank_[a] < rank_[b]) std::swap(a, b);
        parent[b] = a;
        if (rank_[a] == rank_[b]) ++rank_[a];
        return true;
    }
};

// Kruskal's algorithm. edges are (weight, u, v). Returns total MST weight.
int kruskal(int n, std::vector<std::tuple<int, int, int>> edges) {
    std::ranges::sort(edges); // by weight first (tuple compares lexicographically)
    DSU dsu(n);
    int total = 0;
    std::cout << "   Kruskal picks edges:";
    for (auto [w, u, v] : edges) {
        if (dsu.unite(u, v)) {                 // u and v were in different trees
            total += w;
            std::cout << std::format(" {}-{}({})", u, v, w);
        }
    }
    std::cout << '\n';
    return total;
}

int main() {
    // The same undirected weighted graph in both adjacency-list and edge-list form.
    //   0-1:4  0-2:1  1-2:2  1-3:5  2-3:8  3-4:3  2-4:7
    const int V = 5;
    std::vector<std::tuple<int,int,int>> edge_list{ // (weight, u, v)
        {4,0,1}, {1,0,2}, {2,1,2}, {5,1,3}, {8,2,3}, {3,3,4}, {7,2,4}
    };
    WGraph g(V);
    for (auto [w, u, v] : edge_list) { g[u].push_back({v,w}); g[v].push_back({u,w}); }

    std::cout << "Undirected weighted graph on 5 vertices.\n";
    int p = prim(g);
    int k = kruskal(V, edge_list);
    std::cout << std::format("\n   Prim total weight    = {}\n", p);
    std::cout << std::format("   Kruskal total weight = {}\n", k);
    std::cout << "   (both find the same minimum total: "
              << (p == k ? "they agree" : "MISMATCH") << ")\n";
}
