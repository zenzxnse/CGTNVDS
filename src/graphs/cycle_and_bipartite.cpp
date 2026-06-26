// cycle_and_bipartite.cpp  -  Two classic DFS/BFS property checks.
//
// This file covers two questions you ask of UNDIRECTED graphs. (Directed cycle
// detection lives in topological_sort.cpp, since a directed graph has a
// topological order exactly when it has no cycle.)
//
//   1. Does the graph contain a cycle? Run DFS and remember each vertex's
//      parent. If DFS reaches an already-visited vertex that is NOT the parent
//      it came from, that back edge closes a cycle.
//
//   2. Is the graph bipartite? A graph is bipartite if its vertices can be split
//      into two groups with every edge going between the groups (never within
//      one). Equivalently, it can be 2-colored. BFS-color the graph; if any edge
//      joins two same-colored vertices, it is not bipartite. Bipartite graphs
//      are exactly the graphs with no odd-length cycle.
//
// Both run in O(V + E).
//
// Build: g++ -std=c++23 -O2 -Wall -Wextra -o bin/graphs/cycle_and_bipartite src/graphs/cycle_and_bipartite.cpp

#include <iostream>
#include <format>
#include <vector>
#include <queue>

using Graph = std::vector<std::vector<int>>; // undirected adjacency list

// --- 1. Undirected cycle detection via DFS. ---
bool has_cycle_dfs(const Graph& g, int u, int parent, std::vector<bool>& seen) {
    seen[u] = true;
    for (int v : g[u]) {
        if (!seen[v]) {
            if (has_cycle_dfs(g, v, u, seen)) return true;
        } else if (v != parent) {
            return true; // a visited neighbor that is not where we came from
        }
    }
    return false;
}

bool has_cycle(const Graph& g) {
    std::vector<bool> seen(g.size(), false);
    for (int s = 0; s < std::ssize(g); ++s)
        if (!seen[s] && has_cycle_dfs(g, s, -1, seen))
            return true;
    return false;
}

// --- 2. Bipartite check via BFS 2-coloring. ---
bool is_bipartite(const Graph& g) {
    std::vector<int> color(g.size(), -1); // -1 = uncolored, 0/1 = the two groups
    for (int s = 0; s < std::ssize(g); ++s) {
        if (color[s] != -1) continue;
        color[s] = 0;
        std::queue<int> q;
        q.push(s);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int v : g[u]) {
                if (color[v] == -1) {            // color v opposite to u
                    color[v] = 1 - color[u];
                    q.push(v);
                } else if (color[v] == color[u]) {
                    return false;                // same color on both ends: fail
                }
            }
        }
    }
    return true;
}

Graph make_undirected(int n, const std::vector<std::pair<int,int>>& es) {
    Graph g(n);
    for (auto [a, b] : es) { g[a].push_back(b); g[b].push_back(a); }
    return g;
}

int main() {
    // A path 0-1-2-3: a tree, so no cycle, and bipartite (alternating colors).
    Graph path = make_undirected(4, {{0,1},{1,2},{2,3}});
    std::cout << "Path 0-1-2-3:\n";
    std::cout << std::format("   has_cycle?   {}\n", has_cycle(path));
    std::cout << std::format("   bipartite?   {}\n", is_bipartite(path));

    // A square 0-1-2-3-0: one cycle of even length, still bipartite.
    Graph square = make_undirected(4, {{0,1},{1,2},{2,3},{3,0}});
    std::cout << "\nSquare 0-1-2-3-0 (even cycle):\n";
    std::cout << std::format("   has_cycle?   {}\n", has_cycle(square));
    std::cout << std::format("   bipartite?   {}\n", is_bipartite(square));

    // A triangle 0-1-2-0: an odd cycle, so NOT bipartite.
    Graph triangle = make_undirected(3, {{0,1},{1,2},{2,0}});
    std::cout << "\nTriangle 0-1-2-0 (odd cycle):\n";
    std::cout << std::format("   has_cycle?   {}\n", has_cycle(triangle));
    std::cout << std::format("   bipartite?   {}  (odd cycles are never bipartite)\n",
                             is_bipartite(triangle));
}
