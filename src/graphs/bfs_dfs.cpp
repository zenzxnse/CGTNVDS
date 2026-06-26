// bfs_dfs.cpp  -  Breadth-First and Depth-First Search, the two ways to explore.
//
// Almost every graph algorithm is a variation on one of these two traversals.
//
//   BFS explores in rings: the source, then all neighbors, then all of THEIR
//   neighbors, and so on. It uses a QUEUE (first in, first out). Because it
//   reaches nearer vertices first, BFS finds the shortest path in number of
//   edges on an unweighted graph.
//
//   DFS dives as deep as possible before backtracking. It uses a STACK, either
//   an explicit one or the call stack via recursion. It is the basis for cycle
//   detection, topological sort, and finding connected components.
//
// Both visit every vertex and edge once, so both run in O(V + E) on an adjacency
// list. The difference is the ORDER, and the order is what each algorithm builds
// on.
//
// Build: g++ -std=c++23 -O2 -Wall -Wextra -o bin/graphs/bfs_dfs src/graphs/bfs_dfs.cpp

#include <iostream>
#include <format>
#include <vector>
#include <queue>
#include <stack>

using Graph = std::vector<std::vector<int>>; // unweighted adjacency list

// BFS from source: returns the distance (in edges) to every reachable vertex,
// and prints the order vertices are first reached.
std::vector<int> bfs(const Graph& g, int source) {
    std::vector<int> dist(g.size(), -1); // -1 means "not reached yet"
    std::queue<int> q;
    dist[source] = 0;
    q.push(source);
    std::cout << "   BFS visit order from " << source << ":";
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        std::cout << ' ' << u;
        for (int v : g[u]) {
            if (dist[v] == -1) {        // first time we see v
                dist[v] = dist[u] + 1;  // one edge farther than u
                q.push(v);
            }
        }
    }
    std::cout << '\n';
    return dist;
}

// DFS using recursion (the call stack is the stack).
void dfs_recursive(const Graph& g, int u, std::vector<bool>& seen) {
    seen[u] = true;
    std::cout << ' ' << u;
    for (int v : g[u])
        if (!seen[v]) dfs_recursive(g, v, seen);
}

// DFS using an explicit stack, which avoids deep recursion on large graphs.
void dfs_iterative(const Graph& g, int source) {
    std::vector<bool> seen(g.size(), false);
    std::stack<int> st;
    st.push(source);
    std::cout << "   DFS (iterative) from " << source << ":";
    while (!st.empty()) {
        int u = st.top();
        st.pop();
        if (seen[u]) continue;
        seen[u] = true;
        std::cout << ' ' << u;
        // Push neighbors; they will be popped in reverse, which is fine: any
        // depth-first order is a valid DFS.
        for (int v : g[u])
            if (!seen[v]) st.push(v);
    }
    std::cout << '\n';
}

// Count connected components of an UNDIRECTED graph by starting a fresh DFS from
// every not-yet-seen vertex.
int connected_components(const Graph& g) {
    std::vector<bool> seen(g.size(), false);
    int count = 0;
    for (int s = 0; s < std::ssize(g); ++s) {
        if (!seen[s]) {
            ++count;
            std::cout << std::format("   component {}:", count);
            dfs_recursive(g, s, seen);
            std::cout << '\n';
        }
    }
    return count;
}

int main() {
    // An undirected, connected graph (edges added both ways).
    //   0 - 1 - 3
    //   |   |   |
    //   2 --+   4
    Graph connected(5);
    auto add = [&](int a, int b) { connected[a].push_back(b); connected[b].push_back(a); };
    add(0, 1); add(0, 2); add(1, 2); add(1, 3); add(3, 4);

    std::cout << "Connected undirected graph on 5 vertices.\n";
    auto dist = bfs(connected, 0);
    std::cout << "   BFS distances from 0:";
    for (int d : dist) std::cout << ' ' << d;
    std::cout << "  (shortest path in edges)\n";

    std::cout << "   DFS (recursive) from 0:";
    std::vector<bool> seen(connected.size(), false);
    dfs_recursive(connected, 0, seen);
    std::cout << '\n';
    dfs_iterative(connected, 0);

    // A graph with two separate pieces: {0,1,2} and {3,4}.
    Graph two_pieces(5);
    auto add2 = [&](int a, int b) { two_pieces[a].push_back(b); two_pieces[b].push_back(a); };
    add2(0, 1); add2(1, 2); add2(3, 4);
    std::cout << "\nGraph with two disconnected pieces:\n";
    int c = connected_components(two_pieces);
    std::cout << std::format("   number of connected components = {}\n", c);
}
