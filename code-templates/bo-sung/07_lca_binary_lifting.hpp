#pragma once
#include <algorithm>
#include <vector>

namespace vnoi_extra {

struct LCA {
    int n, log;
    std::vector<int> depth;
    std::vector<std::vector<int>> up;
    explicit LCA(const std::vector<std::vector<int>>& tree, int root = 0)
        : n(tree.size()), log(1), depth(n), up() {
        while ((1 << log) <= std::max(1, n)) ++log;
        up.assign(log, std::vector<int>(n, root));
        auto dfs = [&](auto&& self, int u, int p) -> void {
            up[0][u] = p;
            for (int v : tree[u]) if (v != p) depth[v] = depth[u] + 1, self(self, v, u);
        };
        dfs(dfs, root, root);
        for (int k = 1; k < log; ++k)
            for (int v = 0; v < n; ++v) up[k][v] = up[k - 1][up[k - 1][v]];
    }
    int query(int u, int v) const {
        if (depth[u] < depth[v]) std::swap(u, v);
        int diff = depth[u] - depth[v];
        for (int k = 0; k < log; ++k) if (diff >> k & 1) u = up[k][u];
        if (u == v) return u;
        for (int k = log - 1; k >= 0; --k) if (up[k][u] != up[k][v]) u = up[k][u], v = up[k][v];
        return up[0][u];
    }
};

}  // namespace vnoi_extra
