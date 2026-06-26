// graph_representation.cpp  -  The three ways to store a graph in memory.
//
// A graph is a set of vertices (nodes) connected by edges. Before any algorithm,
// you must choose how to store it. The choice is a space-versus-speed trade-off,
// and the rest of the graph files in this repo use the adjacency LIST because it
// is the best fit for sparse graphs (few edges), which is most real graphs.
//
// The same small directed, weighted graph is built in all three forms below.
//
//   Vertices: 0..4
//   Edges (from -> to, weight):
//     0 -> 1 (4),  0 -> 2 (1),  2 -> 1 (2),  1 -> 3 (1),  2 -> 3 (5),  3 -> 4 (3)
//
// Build: g++ -std=c++23 -O2 -Wall -Wextra -o bin/graphs/graph_representation src/graphs/graph_representation.cpp

#include <iostream>
#include <format>
#include <vector>
#include <tuple>

int main() {
    const int V = 5;
    // Each edge: (from, to, weight). Treated as DIRECTED here.
    std::vector<std::tuple<int, int, int>> edges{
        {0, 1, 4}, {0, 2, 1}, {2, 1, 2}, {1, 3, 1}, {2, 3, 5}, {3, 4, 3}
    };

    // --- 1. Edge list: literally the list of edges above. ---
    // Smallest to store. Good for algorithms that just iterate edges, like
    // Kruskal's MST and Bellman-Ford. Bad for "who are v's neighbors?", which
    // requires scanning every edge: O(E).
    std::cout << "1. EDGE LIST (just the edges):\n";
    for (auto [u, v, w] : edges)
        std::cout << std::format("   {} -> {} (w={})\n", u, v, w);

    // --- 2. Adjacency matrix: a V x V grid. ---
    // matrix[u][v] = weight if an edge u->v exists, else a sentinel (here 0).
    // Space O(V^2) whether the graph is dense or sparse. Edge lookup is O(1).
    // Good for dense graphs and for algorithms like Floyd-Warshall.
    std::vector<std::vector<int>> matrix(V, std::vector<int>(V, 0));
    for (auto [u, v, w] : edges) matrix[u][v] = w;
    std::cout << "\n2. ADJACENCY MATRIX (row u, column v, 0 = no edge):\n   ";
    for (int v = 0; v < V; ++v) std::cout << std::format("{:>3}", v);
    std::cout << "\n";
    for (int u = 0; u < V; ++u) {
        std::cout << std::format("{:>2} ", u);
        for (int v = 0; v < V; ++v) std::cout << std::format("{:>3}", matrix[u][v]);
        std::cout << '\n';
    }

    // --- 3. Adjacency list: for each vertex, a list of (neighbor, weight). ---
    // Space O(V + E), which is tiny for sparse graphs. Listing v's neighbors is
    // O(degree). This is the default choice for BFS, DFS, Dijkstra, and most
    // graph work, so the other graph files all use this form.
    std::vector<std::vector<std::pair<int, int>>> adj(V);
    for (auto [u, v, w] : edges) adj[u].push_back({v, w});
    std::cout << "\n3. ADJACENCY LIST (each vertex -> its out-neighbors):\n";
    for (int u = 0; u < V; ++u) {
        std::cout << std::format("   {}:", u);
        for (auto [v, w] : adj[u]) std::cout << std::format(" ({}, w={})", v, w);
        std::cout << '\n';
    }

    std::cout << "\nTrade-off summary:\n";
    std::cout << "   edge list   : space O(E),     neighbors O(E)\n";
    std::cout << "   matrix      : space O(V*V),   neighbors O(V),  edge lookup O(1)\n";
    std::cout << "   adjacency   : space O(V+E),   neighbors O(deg), best for sparse graphs\n";
    std::cout << "\nNote: for an UNDIRECTED graph, add each edge in both directions.\n";
}
