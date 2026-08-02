#pragma once
#include <queue>
#include <vector>

namespace vnoi_extra {

std::vector<int> topological_sort(const std::vector<std::vector<int>>& graph) {
    std::vector<int> indegree(graph.size());
    for (const auto& edges : graph) for (int v : edges) ++indegree[v];
    std::queue<int> q;
    for (int v = 0; v < (int)graph.size(); ++v) if (!indegree[v]) q.push(v);
    std::vector<int> order;
    while (!q.empty()) {
        int u = q.front(); q.pop(); order.push_back(u);
        for (int v : graph[u]) if (--indegree[v] == 0) q.push(v);
    }
    return order.size() == graph.size() ? order : std::vector<int>{};
}

}  // namespace vnoi_extra
