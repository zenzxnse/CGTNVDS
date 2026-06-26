// strongly_connected.cpp  -  Strongly Connected Components (Kosaraju).
//
// In a DIRECTED graph, a strongly connected component (SCC) is a maximal group
// of vertices where every vertex can reach every other vertex (following edge
// directions). Collapsing each SCC to a single point turns any directed graph
// into a directed acyclic graph, which is why SCCs matter: they expose the
// graph's cyclic "knots".
//
// Kosaraju's algorithm finds all SCCs in O(V + E) with two depth-first passes:
//
//   1. DFS the graph, pushing each vertex onto a stack when it FINISHES. This
//      orders vertices by descending finish time.
//   2. Reverse every edge. Pop vertices from the stack; each unvisited one
//      starts a DFS in the reversed graph, and everything it reaches is one SCC.
//
// The intuition: reversing the edges keeps vertices inside the same SCC mutually
// reachable but cuts the one-way links between different SCCs, so each DFS in
// pass 2 stays within a single component.
//
// (Tarjan's algorithm finds the same SCCs in a single DFS using "low-link"
// numbers; Kosaraju is shown here because its two-pass structure is easier to
// follow first.)
//
// Build: g++ -std=c++23 -O2 -Wall -Wextra -o bin/graphs/strongly_connected src/graphs/strongly_connected.cpp

#include <iostream>
#include <format>
#include <vector>
#include <stack>

using Graph = std::vector<std::vector<int>>; // directed adjacency list

// Pass 1: record vertices by finish time.
void fill_order(const Graph& g, int u, std::vector<bool>& seen, std::stack<int>& finished) {
    seen[u] = true;
    for (int v : g[u])
        if (!seen[v]) fill_order(g, v, seen, finished);
    finished.push(u); // u finishes after all its descendants
}

// Pass 2: collect one component in the reversed graph.
void collect(const Graph& gr, int u, std::vector<bool>& seen, std::vector<int>& comp) {
    seen[u] = true;
    comp.push_back(u);
    for (int v : gr[u])
        if (!seen[v]) collect(gr, v, seen, comp);
}

std::vector<std::vector<int>> kosaraju(const Graph& g) {
    int n = static_cast<int>(g.size());

    std::stack<int> finished;
    std::vector<bool> seen(n, false);
    for (int u = 0; u < n; ++u)
        if (!seen[u]) fill_order(g, u, seen, finished);

    // Build the reversed graph.
    Graph gr(n);
    for (int u = 0; u < n; ++u)
        for (int v : g[u]) gr[v].push_back(u);

    std::fill(seen.begin(), seen.end(), false);
    std::vector<std::vector<int>> sccs;
    while (!finished.empty()) {
        int u = finished.top(); finished.pop();
        if (!seen[u]) {
            std::vector<int> comp;
            collect(gr, u, seen, comp);
            sccs.push_back(comp);
        }
    }
    return sccs;
}

int main() {
    // A directed graph with three SCCs:
    //   {0,1,2} form a cycle 0->1->2->0
    //   {3,4}   form a cycle 3->4->3
    //   {5}     alone
    // plus one-way links 2->3 and 4->5 between the components.
    Graph g(6);
    g[0] = {1};
    g[1] = {2};
    g[2] = {0, 3};
    g[3] = {4};
    g[4] = {3, 5};
    g[5] = {};

    std::cout << "Directed graph on 6 vertices.\n";
    auto sccs = kosaraju(g);
    std::cout << std::format("Found {} strongly connected components:\n", sccs.size());
    for (std::size_t i = 0; i < sccs.size(); ++i) {
        std::cout << std::format("   SCC {}:", i + 1);
        for (int v : sccs[i]) std::cout << ' ' << v;
        std::cout << '\n';
    }
}
