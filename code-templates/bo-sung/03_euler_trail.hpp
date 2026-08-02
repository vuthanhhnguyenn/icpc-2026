#pragma once
#include <algorithm>
#include <utility>
#include <vector>

namespace vnoi_extra {

// edges là danh sách (u, v), đỉnh đánh số 0..n-1. Kết quả có m+1 đỉnh.
// Trả về rỗng nếu đồ thị không có chu trình/đường đi Euler.
std::vector<int> euler_directed(int n, const std::vector<std::pair<int, int>>& edges, int start) {
    std::vector<std::vector<std::pair<int, int>>> graph(n);
    std::vector<int> indegree(n), outdegree(n);
    for (int id = 0; id < (int)edges.size(); ++id) {
        auto [u, v] = edges[id];
        graph[u].push_back({v, id});
        ++outdegree[u]; ++indegree[v];
    }
    for (int v = 0; v < n; ++v)
        if (indegree[v] != outdegree[v]) return {};
    std::vector<char> used(edges.size());
    std::vector<int> ptr(n), stack{start}, result;
    while (!stack.empty()) {
        int u = stack.back();
        while (ptr[u] < (int)graph[u].size() && used[graph[u][ptr[u]].second]) ++ptr[u];
        if (ptr[u] == (int)graph[u].size()) result.push_back(u), stack.pop_back();
        else {
            auto [v, id] = graph[u][ptr[u]++];
            if (!used[id]) used[id] = true, stack.push_back(v);
        }
    }
    if (result.size() != edges.size() + 1) return {};
    std::reverse(result.begin(), result.end());
    return result;
}

// Chu trình Euler vô hướng: mọi đỉnh có bậc khác 0 phải có bậc chẵn.
std::vector<int> euler_undirected(int n, const std::vector<std::pair<int, int>>& edges, int start) {
    std::vector<std::vector<std::pair<int, int>>> graph(n);
    std::vector<int> degree(n);
    for (int id = 0; id < (int)edges.size(); ++id) {
        auto [u, v] = edges[id];
        graph[u].push_back({v, id}); graph[v].push_back({u, id});
        ++degree[u]; ++degree[v];
    }
    for (int v = 0; v < n; ++v) if (degree[v] & 1) return {};
    std::vector<char> used(edges.size());
    std::vector<int> ptr(n), stack{start}, result;
    while (!stack.empty()) {
        int u = stack.back();
        while (ptr[u] < (int)graph[u].size() && used[graph[u][ptr[u]].second]) ++ptr[u];
        if (ptr[u] == (int)graph[u].size()) result.push_back(u), stack.pop_back();
        else {
            auto [v, id] = graph[u][ptr[u]++];
            if (!used[id]) used[id] = true, stack.push_back(v);
        }
    }
    if (result.size() != edges.size() + 1) return {};
    std::reverse(result.begin(), result.end());
    return result;
}

}  // namespace vnoi_extra
