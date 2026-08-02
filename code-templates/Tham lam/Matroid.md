---
title: "Matroid"
category: "Tham lam"
source: "https://wiki.vnoi.info/algo/math/matroid"
source_markdown: ../../Tham lam/Matroid.md
code_blocks: 1
---

# Matroid

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Cài đặt mẫu

```cpp
#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> par;
    DSU(int n) : par(n, -1) {}
    int comp(int u) { return par[u] < 0 ? u : par[u] = comp(par[u]); }
    bool connect(int u, int v) {
        if ((u = comp(u)) == (v = comp(v))) {
            return false;
        }
        if (par[u] > par[v]) {
            swap(u, v);
        }
        par[u] += par[v]; par[v] = u;
        return true;
    }
};

struct GraphMat {
    vector<pair<int, int>> edges;
    int n;
    DSU d;
    GraphMat(int n, vector<pair<int, int>> edges) : n(n), d(n), edges(edges) {}
    bool check(int x) {
        // kiểm tra nếu ta có thể thêm phần tử a vào tập S hiện tại
        auto [u, v] = edges[x];
        return d.comp(u) != d.comp(v);
    }
    void add(int x) {
        // thêm a vào tập S hiện tại
        auto [u, v] = edges[x];
        d.connect(u, v);
    }
    void clear() { d = DSU(n); }
};

template<class M>
vector<int> largestBasis(M mat, int n, vector<int> w) {
    vector<int> elem(n);
    iota(elem.begin(), elem.end(), 0);
    sort(elem.begin(), elem.end(), [&](int u, int v) { return w[u] > w[v]; });
    vector<int> S = {};
    for (int u : elem) {
        if (mat.check(u)) {
            S.push_back(u);
            mat.add(u);
        }
    }
    return S;
}

int main() {
    // tìm cây khung lớn nhất
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<pair<int, int>> edges;
    vector<int> w(m);
    for (int i = 0; i < m; i++) {
        int u, v; cin >> u >> v >> w[i]; u--; v--; // giả sử đồ thị cho đỉnh từ 1 tới n, ta biến thành từ 0 tới n - 1
        edges.push_back({u, v});
    }
    GraphMat mat(n, edges);
    vector<int> span = largestBasis(mat, m, w);
    for (auto x : span) {
        auto [u, v] = edges[x];
        cout << u + 1 << " " << v + 1 << "\n";
    }
}
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/algo/math/matroid>)
- [Mở bản Markdown offline](<../../Tham lam/Matroid.md>)

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
