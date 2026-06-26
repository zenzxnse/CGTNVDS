// topological_sort.cpp  -  Ordering the vertices of a directed acyclic graph.
//
// A topological order of a directed graph lists its vertices so that every edge
// points "forward": if there is an edge u -> v, then u comes before v. It answers
// "in what order can I do these tasks if some must precede others?" (build
// systems, course prerequisites, spreadsheet recalculation).
//
// Such an order exists if and only if the graph has NO directed cycle (a cycle
// would require a vertex to come before itself). So topological sort doubles as
// a cycle detector for directed graphs.
//
// Two standard methods, both O(V + E):
//   - Kahn's algorithm: repeatedly remove a vertex with no remaining incoming
//     edges (in-degree 0). If you cannot place every vertex, a cycle exists.
//   - DFS-based: run DFS and output each vertex AFTER its descendants, i.e. push
//     it when its recursion finishes; the reversed finish order is a valid
//     topological order.
//
// Build: g++ -std=c++23 -O2 -Wall -Wextra -o bin/graphs/topological_sort src/graphs/topological_sort.cpp

#include <iostream>
#include <format>
#include <vector>
#include <queue>
#include <optional>
#include <algorithm>

using Graph = std::vector<std::vector<int>>; // directed adjacency list

// Kahn's algorithm. Returns an ordering, or nullopt if the graph has a cycle.
std::optional<std::vector<int>> kahn(const Graph& g) {
    int n = static_cast<int>(g.size());
    std::vector<int> indeg(n, 0);
    for (int u = 0; u < n; ++u)
        for (int v : g[u]) ++indeg[v];

    std::queue<int> ready;          // vertices with no remaining prerequisites
    for (int u = 0; u < n; ++u)
        if (indeg[u] == 0) ready.push(u);

    std::vector<int> order;
    while (!ready.empty()) {
        int u = ready.front();
        ready.pop();
        order.push_back(u);
        for (int v : g[u])
            if (--indeg[v] == 0) ready.push(v); // v's last prerequisite is placed
    }
    if (std::ssize(order) != n) return std::nullopt; // some vertices stuck: cycle
    return order;
}

// DFS-based topological sort. Also reports a cycle by detecting a "back edge"
// (an edge to a vertex currently on the recursion stack).
class DfsTopo {
public:
    explicit DfsTopo(const Graph& graph) : g(graph), state(graph.size(), 0) {}

    std::optional<std::vector<int>> sort() {
        for (int u = 0; u < std::ssize(g); ++u)
            if (state[u] == 0 && !visit(u)) return std::nullopt; // cycle found
        std::ranges::reverse(order); // finish order reversed = topological order
        return order;
    }

private:
    const Graph& g;
    std::vector<int> state; // 0 = unvisited, 1 = on stack, 2 = done
    std::vector<int> order;

    bool visit(int u) {
        state[u] = 1; // u is now on the recursion stack
        for (int v : g[u]) {
            if (state[v] == 1) return false;            // back edge: a cycle
            if (state[v] == 0 && !visit(v)) return false;
        }
        state[u] = 2;
        order.push_back(u); // record u after all its descendants are done
        return true;
    }
};

void show(std::string_view label, const std::optional<std::vector<int>>& r) {
    if (!r) { std::cout << std::format("   {}: cycle detected, no ordering\n", label); return; }
    std::cout << std::format("   {}:", label);
    for (int v : *r) std::cout << ' ' << v;
    std::cout << '\n';
}

int main() {
    // A small dependency DAG. Edge u->v means "u must come before v".
    //   5 -> 0,  5 -> 2,  4 -> 0,  4 -> 1,  2 -> 3,  3 -> 1
    Graph dag(6);
    dag[5] = {0, 2}; dag[4] = {0, 1}; dag[2] = {3}; dag[3] = {1};

    std::cout << "Directed acyclic graph (a dependency graph):\n";
    show("Kahn's order ", kahn(dag));
    show("DFS order    ", DfsTopo(dag).sort());

    // Add an edge that creates a cycle 1 -> 4 -> 1 ... (4->1 already exists).
    Graph cyclic = dag;
    cyclic[1].push_back(4); // now 4 -> 1 -> 4 is a cycle
    std::cout << "\nAfter adding edge 1 -> 4, creating a cycle:\n";
    show("Kahn's order ", kahn(cyclic));
    show("DFS order    ", DfsTopo(cyclic).sort());
}
