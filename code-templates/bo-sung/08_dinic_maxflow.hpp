#pragma once
#include <algorithm>
#include <limits>
#include <queue>
#include <vector>

namespace vnoi_extra {

struct Dinic {
    struct Edge { int to, rev; long long cap; };
    int n;
    std::vector<std::vector<Edge>> graph;
    std::vector<int> level, ptr;
    explicit Dinic(int n) : n(n), graph(n), level(n), ptr(n) {}
    void add_edge(int u, int v, long long cap) {
        Edge a{v, (int)graph[v].size(), cap}, b{u, (int)graph[u].size(), 0};
        graph[u].push_back(a); graph[v].push_back(b);
    }
    bool bfs(int s, int t) {
        std::fill(level.begin(), level.end(), -1);
        std::queue<int> q; q.push(s); level[s] = 0;
        while (!q.empty()) { int u = q.front(); q.pop(); for (auto& e : graph[u]) if (e.cap && level[e.to] < 0) level[e.to] = level[u] + 1, q.push(e.to); }
        return level[t] >= 0;
    }
    long long dfs(int u, int t, long long pushed) {
        if (!pushed) return 0;
        if (u == t) return pushed;
        for (int& i = ptr[u]; i < (int)graph[u].size(); ++i) {
            Edge& e = graph[u][i];
            if (level[e.to] != level[u] + 1 || !e.cap) continue;
            long long flow = dfs(e.to, t, std::min(pushed, e.cap));
            if (flow) { e.cap -= flow; graph[e.to][e.rev].cap += flow; return flow; }
        }
        return 0;
    }
    long long max_flow(int s, int t) {
        long long result = 0, flow;
        while (bfs(s, t)) { std::fill(ptr.begin(), ptr.end(), 0); while ((flow = dfs(s, t, std::numeric_limits<long long>::max())) > 0) result += flow; }
        return result;
    }
};

}  // namespace vnoi_extra
