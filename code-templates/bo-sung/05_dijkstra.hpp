#pragma once
#include <limits>
#include <queue>
#include <utility>
#include <vector>

namespace vnoi_extra {

using WeightedGraph = std::vector<std::vector<std::pair<int, long long>>>;

std::vector<long long> dijkstra(const WeightedGraph& graph, int source) {
    const long long INF = std::numeric_limits<long long>::max() / 4;
    std::vector<long long> dist(graph.size(), INF);
    std::priority_queue<std::pair<long long, int>, std::vector<std::pair<long long, int>>, std::greater<>> pq;
    dist[source] = 0; pq.push({0, source});
    while (!pq.empty()) {
        auto [du, u] = pq.top(); pq.pop();
        if (du != dist[u]) continue;
        for (auto [v, w] : graph[u]) if (dist[v] > du + w) {
            dist[v] = du + w;
            pq.push({dist[v], v});
        }
    }
    return dist;
}

}  // namespace vnoi_extra
