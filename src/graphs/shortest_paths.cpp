// shortest_paths.cpp  -  Four shortest-path algorithms and when to use each.
//
// "Shortest path" means least total edge weight from a source to other vertices.
// Which algorithm you pick depends on the graph:
//
//   - Unweighted graph              -> BFS               O(V + E)
//   - Non-negative weights, 1 source-> Dijkstra          O((V + E) log V)
//   - Negative weights allowed      -> Bellman-Ford      O(V * E), finds neg. cycles
//   - Shortest path between ALL pairs-> Floyd-Warshall    O(V^3)
//
// The big rule to remember: Dijkstra is fastest but BREAKS on negative edges,
// because it commits to a vertex's distance as soon as it pops it, assuming no
// later path can beat it; a negative edge can violate that. Bellman-Ford is
// slower but handles negatives and can report a negative-weight cycle (where
// "shortest" becomes meaningless because you can loop to lower the cost forever).
//
// Build: g++ -std=c++23 -O2 -Wall -Wextra -o bin/graphs/shortest_paths src/graphs/shortest_paths.cpp

#include <iostream>
#include <format>
#include <vector>
#include <queue>
#include <tuple>
#include <limits>
#include <optional>
#include <string_view>

constexpr int INF = std::numeric_limits<int>::max() / 2; // /2 avoids overflow on add

using WGraph = std::vector<std::vector<std::pair<int, int>>>; // (neighbor, weight)

// 1. BFS shortest path on an UNWEIGHTED graph (every edge counts as 1).
std::vector<int> bfs_dist(const std::vector<std::vector<int>>& g, int src) {
    std::vector<int> dist(g.size(), INF);
    std::queue<int> q;
    dist[src] = 0;
    q.push(src);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v : g[u])
            if (dist[v] == INF) { dist[v] = dist[u] + 1; q.push(v); }
    }
    return dist;
}

// 2. Dijkstra with a min-heap. Non-negative weights only.
std::vector<int> dijkstra(const WGraph& g, int src) {
    std::vector<int> dist(g.size(), INF);
    using Item = std::pair<int, int>; // (distance, vertex), ordered by distance
    std::priority_queue<Item, std::vector<Item>, std::greater<>> pq;
    dist[src] = 0;
    pq.push({0, src});
    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (d > dist[u]) continue; // a stale, longer entry: skip it
        for (auto [v, w] : g[u]) {
            if (dist[u] + w < dist[v]) {   // relax the edge u -> v
                dist[v] = dist[u] + w;
                pq.push({dist[v], v});
            }
        }
    }
    return dist;
}

// 3. Bellman-Ford. Handles negative weights; reports a negative cycle.
std::optional<std::vector<int>> bellman_ford(
        int n, const std::vector<std::tuple<int, int, int>>& edges, int src) {
    std::vector<int> dist(n, INF);
    dist[src] = 0;
    // Relax every edge V-1 times: enough for any real shortest path.
    for (int i = 0; i < n - 1; ++i)
        for (auto [u, v, w] : edges)
            if (dist[u] != INF && dist[u] + w < dist[v])
                dist[v] = dist[u] + w;
    // One more pass: any further improvement means a reachable negative cycle.
    for (auto [u, v, w] : edges)
        if (dist[u] != INF && dist[u] + w < dist[v])
            return std::nullopt;
    return dist;
}

// 4. Floyd-Warshall. Shortest path between EVERY pair of vertices.
std::vector<std::vector<int>> floyd_warshall(std::vector<std::vector<int>> d) {
    int n = static_cast<int>(d.size());
    // d[i][j] starts as the direct edge (or INF). Try every vertex k as a
    // possible intermediate stop on the path from i to j.
    for (int k = 0; k < n; ++k)
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                if (d[i][k] + d[k][j] < d[i][j])
                    d[i][j] = d[i][k] + d[k][j];
    return d;
}

void print_dist(std::string_view label, const std::vector<int>& dist) {
    std::cout << std::format("   {}:", label);
    for (int d : dist) {
        if (d >= INF) std::cout << "  inf";
        else          std::cout << std::format("{:>5}", d);
    }
    std::cout << '\n';
}

int main() {
    std::cout << "Vertices 0..4. Distances shown from source 0.\n\n";

    // Unweighted version for BFS.
    std::vector<std::vector<int>> unweighted(5);
    auto uadd = [&](int a, int b){ unweighted[a].push_back(b); unweighted[b].push_back(a); };
    uadd(0,1); uadd(0,2); uadd(1,3); uadd(2,3); uadd(3,4);
    std::cout << "1. BFS on the unweighted version:\n";
    print_dist("dist", bfs_dist(unweighted, 0));

    // Weighted, non-negative version for Dijkstra.
    WGraph wg(5);
    auto wadd = [&](int a, int b, int w){ wg[a].push_back({b,w}); wg[b].push_back({a,w}); };
    wadd(0,1,4); wadd(0,2,1); wadd(2,1,2); wadd(1,3,1); wadd(2,3,5); wadd(3,4,3);
    std::cout << "\n2. Dijkstra on the weighted version:\n";
    print_dist("dist", dijkstra(wg, 0));

    // Directed edge list with a negative edge for Bellman-Ford.
    std::vector<std::tuple<int,int,int>> edges{
        {0,1,4}, {0,2,1}, {2,1,-2}, {1,3,1}, {2,3,5}, {3,4,3}
    };
    std::cout << "\n3. Bellman-Ford with a negative edge 2 -> 1 (w=-2):\n";
    if (auto r = bellman_ford(5, edges, 0)) print_dist("dist", *r);
    else std::cout << "   negative cycle detected\n";

    // Matrix for Floyd-Warshall (all-pairs).
    std::vector<std::vector<int>> m(5, std::vector<int>(5, INF));
    for (int i = 0; i < 5; ++i) m[i][i] = 0;
    auto madd = [&](int a, int b, int w){ m[a][b] = w; m[b][a] = w; };
    madd(0,1,4); madd(0,2,1); madd(2,1,2); madd(1,3,1); madd(2,3,5); madd(3,4,3);
    auto all = floyd_warshall(m);
    std::cout << "\n4. Floyd-Warshall all-pairs distances (row = source):\n";
    for (int i = 0; i < 5; ++i) print_dist(std::format("from {}", i), all[i]);
}
