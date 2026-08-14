# Competitive Programming C++17 Template Handbook

> Quy ước chung:
> - Dùng C++17.
> - Đồ thị mặc định đánh số đỉnh `0..n-1` trừ khi bài yêu cầu khác.
> - Với tổng/chi phí lớn dùng `long long`.
> - Các template tối ưu nâng cao (CHT, Divide & Conquer DP, Knuth, Alien Trick...) chỉ đúng khi bài thỏa điều kiện ghi ở đầu mục.
> - Khi copy vào contest, chỉ lấy đúng module cần dùng.

```cpp
#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using ull = unsigned long long;
using pii = pair<int,int>;
using pll = pair<ll,ll>;

const ll INF64 = (1LL << 62);
const int INF = 1e9;
```

---

# 1. Cơ bản & Kỹ thuật mảng

## 1.1 Binary Search

**Time:** `O(log N)`  
**Space:** `O(1)`

```cpp
// Tìm vị trí đầu tiên i sao cho a[i] >= x.
// Trả về a.size() nếu không có.
int lower_bound_manual(const vector<int>& a, int x) {
    int l = 0, r = (int)a.size(); // đoạn tìm kiếm [l, r)
    while (l < r) {
        int mid = l + (r - l) / 2;
        if (a[mid] >= x) r = mid; // đáp án nằm bên trái, có thể là mid
        else l = mid + 1;
    }
    return l;
}

// Binary search trên đáp án: tìm giá trị nhỏ nhất x trong [lo, hi]
// sao cho ok(x) = true. Yêu cầu ok có tính đơn điệu: F...F T...T.
template<class F>
long long first_true(long long lo, long long hi, F ok) {
    while (lo < hi) {
        long long mid = lo + (hi - lo) / 2;
        if (ok(mid)) hi = mid;
        else lo = mid + 1;
    }
    return lo;
}
```

**Usage**
```cpp
int pos = lower_bound_manual(a, 10);
ll ans = first_true(0, 1e18, [&](ll x){ return feasible(x); });
```

## 1.2 Ternary Search

**Time:** `O(log(range / eps))` cho số thực  
**Space:** `O(1)`

```cpp
// Tìm x làm nhỏ nhất hàm unimodal f trên [l, r].
// Hàm phải giảm rồi tăng (1 cực tiểu).
template<class F>
double ternary_search_min(double l, double r, F f) {
    for (int it = 0; it < 200; ++it) { // đủ chính xác cho double
        double m1 = l + (r - l) / 3.0;
        double m2 = r - (r - l) / 3.0;
        if (f(m1) < f(m2)) r = m2;
        else l = m1;
    }
    return (l + r) / 2.0;
}
```

**Usage**
```cpp
double x = ternary_search_min(-1e6, 1e6, [&](double x){ return f(x); });
double best = f(x);
```

## 1.3 Two Pointers

**Time:** `O(N)` nếu mỗi con trỏ chỉ tăng  
**Space:** `O(1)` ngoài input

```cpp
// Ví dụ: dãy không âm, tìm đoạn dài nhất có tổng <= S.
int longest_sum_leq(const vector<int>& a, long long S) {
    int n = a.size(), l = 0, ans = 0;
    long long sum = 0;
    for (int r = 0; r < n; ++r) {
        sum += a[r];
        while (l <= r && sum > S) {
            sum -= a[l++];
        }
        ans = max(ans, r - l + 1);
    }
    return ans;
}
```

**Usage**
```cpp
int ans = longest_sum_leq(a, S);
```

## 1.4 Sliding Window

**Time:** `O(N)`  
**Space:** `O(K)` trong ví dụ deque

```cpp
// Maximum của mọi cửa sổ độ dài k.
// dq lưu index, giá trị a[dq] giảm dần.
vector<int> sliding_window_max(const vector<int>& a, int k) {
    deque<int> dq;
    vector<int> ans;

    for (int i = 0; i < (int)a.size(); ++i) {
        while (!dq.empty() && dq.front() <= i - k) dq.pop_front();
        while (!dq.empty() && a[dq.back()] <= a[i]) dq.pop_back();
        dq.push_back(i);

        if (i >= k - 1) ans.push_back(a[dq.front()]);
    }
    return ans;
}
```

**Usage**
```cpp
auto mx = sliding_window_max(a, k);
```

## 1.5 Prefix Sum

**Build:** `O(N)`  
**Range query:** `O(1)`  
**Space:** `O(N)`

```cpp
struct PrefixSum {
    vector<long long> pref; // pref[i] = tổng a[0..i-1]

    PrefixSum(const vector<int>& a) {
        pref.assign(a.size() + 1, 0);
        for (int i = 0; i < (int)a.size(); ++i)
            pref[i + 1] = pref[i] + a[i];
    }

    // Tổng đoạn [l, r], 0-indexed.
    long long query(int l, int r) const {
        return pref[r + 1] - pref[l];
    }
};
```

**Usage**
```cpp
PrefixSum ps(a);
cout << ps.query(l, r);
```

## 1.6 Difference Array

**Build updates:** `O(Q)`  
**Reconstruct:** `O(N)`  
**Space:** `O(N)`

```cpp
struct DifferenceArray {
    int n;
    vector<long long> diff;

    DifferenceArray(int n) : n(n), diff(n + 1, 0) {}

    // Cộng val vào tất cả phần tử trong [l, r].
    void range_add(int l, int r, long long val) {
        diff[l] += val;
        if (r + 1 < n) diff[r + 1] -= val;
    }

    vector<long long> build() const {
        vector<long long> a(n);
        long long cur = 0;
        for (int i = 0; i < n; ++i) {
            cur += diff[i];
            a[i] = cur;
        }
        return a;
    }
};
```

**Usage**
```cpp
DifferenceArray df(n);
df.range_add(l, r, x);
auto a = df.build();
```

## 1.7 Bit Manipulation

**Time:** thường `O(1)` mỗi thao tác  
**Space:** `O(1)`

```cpp
// Với mask kiểu unsigned long long.
bool get_bit(unsigned long long mask, int b) {
    return (mask >> b) & 1ULL;
}

void set_bit(unsigned long long& mask, int b) {
    mask |= (1ULL << b);
}

void clear_bit(unsigned long long& mask, int b) {
    mask &= ~(1ULL << b);
}

void toggle_bit(unsigned long long& mask, int b) {
    mask ^= (1ULL << b);
}

int popcount(unsigned long long mask) {
    return __builtin_popcountll(mask);
}

// Duyệt tất cả submask của mask, gồm mask...0.
// Cẩn thận break tại 0 để tránh vòng lặp vô hạn.
void enumerate_submasks(int mask) {
    for (int sub = mask;; sub = (sub - 1) & mask) {
        // process(sub);
        if (sub == 0) break;
    }
}
```

**Usage**
```cpp
ull mask = 0; set_bit(mask, 3);
for (int sub = mask;; sub = (sub - 1) & mask) { /*...*/ if (!sub) break; }
```

## 1.8 Backtracking

**Time:** thường `O(branch^depth)`  
**Space:** `O(depth)`

```cpp
// Ví dụ sinh mọi hoán vị của 0..n-1.
struct PermutationBacktracking {
    int n;
    vector<int> cur;
    vector<char> used;

    PermutationBacktracking(int n) : n(n), used(n, false) {}

    void dfs() {
        if ((int)cur.size() == n) {
            // process(cur);
            return;
        }

        for (int x = 0; x < n; ++x) {
            if (used[x]) continue;

            used[x] = true;
            cur.push_back(x);

            dfs(); // KEY: đi sâu

            cur.pop_back();   // KEY: undo trạng thái
            used[x] = false;  // KEY: undo trạng thái
        }
    }
};
```

**Usage**
```cpp
PermutationBacktracking bt(n);
bt.dfs();
```

## 1.9 Meet-in-the-Middle

**Time:** `O(2^(N/2) log 2^(N/2))`  
**Space:** `O(2^(N/2))`

```cpp
// Ví dụ: tìm subset sum lớn nhất <= S, phù hợp n khoảng <= 40.
long long max_subset_sum_leq(const vector<long long>& a, long long S) {
    int n = a.size();
    int m = n / 2;

    vector<long long> L, R;

    for (int mask = 0; mask < (1 << m); ++mask) {
        long long sum = 0;
        for (int i = 0; i < m; ++i)
            if (mask >> i & 1) sum += a[i];
        L.push_back(sum);
    }

    int rsz = n - m;
    for (int mask = 0; mask < (1 << rsz); ++mask) {
        long long sum = 0;
        for (int i = 0; i < rsz; ++i)
            if (mask >> i & 1) sum += a[m + i];
        R.push_back(sum);
    }

    sort(R.begin(), R.end());

    long long ans = LLONG_MIN;
    for (long long x : L) {
        if (x > S) continue;
        auto it = upper_bound(R.begin(), R.end(), S - x);
        if (it != R.begin()) {
            --it;
            ans = max(ans, x + *it);
        }
    }
    return ans;
}
```

**Usage**
```cpp
ll ans = max_subset_sum_leq(a, S);
```

---

# 2. Đồ thị & Cây

## 2.1 DFS

**Time:** `O(V + E)`  
**Space:** `O(V)` + recursion stack

```cpp
void dfs(int u, const vector<vector<int>>& g, vector<char>& vis) {
    vis[u] = true;
    for (int v : g[u]) {
        if (!vis[v]) dfs(v, g, vis);
    }
}
```

**Usage**
```cpp
vector<char> vis(n);
dfs(0, g, vis);
```

## 2.2 BFS

**Time:** `O(V + E)`  
**Space:** `O(V)`

```cpp
// Khoảng cách ngắn nhất trên đồ thị không trọng số.
vector<int> bfs(int s, const vector<vector<int>>& g) {
    int n = g.size();
    vector<int> dist(n, -1);
    queue<int> q;

    dist[s] = 0;
    q.push(s);

    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v : g[u]) {
            if (dist[v] != -1) continue;
            dist[v] = dist[u] + 1;
            q.push(v);
        }
    }
    return dist;
}
```

**Usage**
```cpp
auto dist = bfs(s, g);
```

## 2.3 DSU / Union-Find

**Amortized Time:** gần `O(1)` mỗi `find/unite`, chính xác `O(alpha(N))`  
**Space:** `O(N)`

```cpp
struct DSU {
    vector<int> p, sz;

    DSU(int n) : p(n), sz(n, 1) {
        iota(p.begin(), p.end(), 0);
    }

    int find(int x) {
        return p[x] == x ? x : p[x] = find(p[x]); // path compression
    }

    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return false;

        if (sz[a] < sz[b]) swap(a, b); // union by size
        p[b] = a;
        sz[a] += sz[b];
        return true;
    }

    bool same(int a, int b) {
        return find(a) == find(b);
    }
};
```

**Usage**
```cpp
DSU dsu(n);
dsu.unite(u, v);
```

## 2.4 Dijkstra

**Time:** `O((V+E) log V)`  
**Space:** `O(V + E)`  
**Điều kiện:** trọng số cạnh `>= 0`.

```cpp
vector<long long> dijkstra(
    int s,
    const vector<vector<pair<int,int>>>& g
) {
    int n = g.size();
    vector<long long> dist(n, INF64);

    using State = pair<long long,int>; // {distance, vertex}
    priority_queue<State, vector<State>, greater<State>> pq;

    dist[s] = 0;
    pq.push({0, s});

    while (!pq.empty()) {
        auto [du, u] = pq.top();
        pq.pop();

        if (du != dist[u]) continue; // bỏ state cũ

        for (auto [v, w] : g[u]) {
            if (dist[v] > du + w) {
                dist[v] = du + w;
                pq.push({dist[v], v});
            }
        }
    }
    return dist;
}
```

**Usage**
```cpp
auto dist = dijkstra(s, g);
```

## 2.5 Bellman-Ford

**Time:** `O(VE)`  
**Space:** `O(V)`  
**Hỗ trợ:** cạnh âm, phát hiện chu trình âm reachable từ `s`.

```cpp
struct BFEdge {
    int u, v;
    long long w;
};

pair<vector<long long>, bool> bellman_ford(
    int n, int s, const vector<BFEdge>& edges
) {
    vector<long long> dist(n, INF64);
    dist[s] = 0;

    for (int i = 0; i < n - 1; ++i) {
        bool changed = false;
        for (auto [u, v, w] : edges) {
            if (dist[u] == INF64) continue;
            if (dist[v] > dist[u] + w) {
                dist[v] = dist[u] + w;
                changed = true;
            }
        }
        if (!changed) break;
    }

    bool hasNegativeCycle = false;
    for (auto [u, v, w] : edges) {
        if (dist[u] != INF64 && dist[v] > dist[u] + w) {
            hasNegativeCycle = true;
            break;
        }
    }

    return {dist, hasNegativeCycle};
}
```

**Usage**
```cpp
auto [dist, negCycle] = bellman_ford(n, s, edges);
```

## 2.6 SPFA

**Average:** thường nhanh trên dữ liệu nhẹ  
**Worst-case:** `O(VE)`  
**Space:** `O(V + E)`  
**Lưu ý:** contest hiện đại thường ưu tiên Bellman-Ford/Dijkstra nếu có thể.

```cpp
pair<vector<long long>, bool> spfa(
    int s,
    const vector<vector<pair<int,int>>>& g
) {
    int n = g.size();
    vector<long long> dist(n, INF64);
    vector<int> relaxCnt(n, 0);
    vector<char> inq(n, false);
    queue<int> q;

    dist[s] = 0;
    q.push(s);
    inq[s] = true;

    while (!q.empty()) {
        int u = q.front(); q.pop();
        inq[u] = false;

        for (auto [v, w] : g[u]) {
            if (dist[u] != INF64 && dist[v] > dist[u] + w) {
                dist[v] = dist[u] + w;

                if (!inq[v]) {
                    q.push(v);
                    inq[v] = true;

                    // Nếu một đỉnh được đưa vào queue >= n lần,
                    // tồn tại negative cycle reachable từ s.
                    if (++relaxCnt[v] >= n)
                        return {dist, true};
                }
            }
        }
    }

    return {dist, false};
}
```

**Usage**
```cpp
auto [dist, negCycle] = spfa(s, g);
```

## 2.7 Floyd-Warshall

**Time:** `O(V^3)`  
**Space:** `O(V^2)`

```cpp
void floyd_warshall(vector<vector<long long>>& d) {
    int n = d.size();

    for (int k = 0; k < n; ++k)
        for (int i = 0; i < n; ++i) {
            if (d[i][k] == INF64) continue;
            for (int j = 0; j < n; ++j) {
                if (d[k][j] == INF64) continue;
                d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
            }
        }
}
```

**Usage**
```cpp
vector<vector<ll>> d(n, vector<ll>(n, INF64));
for (int i = 0; i < n; ++i) d[i][i] = 0;
floyd_warshall(d);
```

## 2.8 Kruskal MST

**Time:** `O(E log E)`  
**Space:** `O(V + E)`

```cpp
struct KEdge {
    int u, v;
    long long w;
};

pair<long long, vector<KEdge>> kruskal(int n, vector<KEdge> edges) {
    sort(edges.begin(), edges.end(),
         [](const KEdge& a, const KEdge& b) {
             return a.w < b.w;
         });

    DSU dsu(n);
    long long total = 0;
    vector<KEdge> mst;

    for (auto e : edges) {
        if (dsu.unite(e.u, e.v)) {
            total += e.w;
            mst.push_back(e);
        }
    }

    if ((int)mst.size() != n - 1)
        return {INF64, {}}; // đồ thị không liên thông

    return {total, mst};
}
```

**Usage**
```cpp
auto [cost, mst] = kruskal(n, edges);
```

## 2.9 Prim MST

**Time:** `O(E log V)`  
**Space:** `O(V + E)`

```cpp
long long prim(const vector<vector<pair<int,int>>>& g, int start = 0) {
    int n = g.size();
    vector<char> used(n, false);

    using State = pair<long long,int>; // {edgeWeight, vertex}
    priority_queue<State, vector<State>, greater<State>> pq;

    pq.push({0, start});
    long long total = 0;
    int taken = 0;

    while (!pq.empty()) {
        auto [w, u] = pq.top(); pq.pop();
        if (used[u]) continue;

        used[u] = true;
        total += w;
        ++taken;

        for (auto [v, cost] : g[u])
            if (!used[v]) pq.push({cost, v});
    }

    return taken == n ? total : INF64;
}
```

**Usage**
```cpp
ll mstCost = prim(g);
```

## 2.10 Tarjan SCC

**Time:** `O(V + E)`  
**Space:** `O(V + E)`

```cpp
struct TarjanSCC {
    int n, timer = 0, sccCnt = 0;
    vector<vector<int>> g;
    vector<int> disc, low, comp, st;
    vector<char> inStack;

    TarjanSCC(int n)
        : n(n), g(n), disc(n, -1), low(n), comp(n, -1), inStack(n, false) {}

    void addEdge(int u, int v) {
        g[u].push_back(v);
    }

    void dfs(int u) {
        disc[u] = low[u] = timer++;
        st.push_back(u);
        inStack[u] = true;

        for (int v : g[u]) {
            if (disc[v] == -1) {
                dfs(v);
                low[u] = min(low[u], low[v]);
            } else if (inStack[v]) {
                low[u] = min(low[u], disc[v]);
            }
        }

        // u là root của một SCC
        if (low[u] == disc[u]) {
            while (true) {
                int v = st.back();
                st.pop_back();
                inStack[v] = false;
                comp[v] = sccCnt;
                if (v == u) break;
            }
            ++sccCnt;
        }
    }

    vector<int> run() {
        for (int u = 0; u < n; ++u)
            if (disc[u] == -1) dfs(u);
        return comp; // comp[u] = id SCC chứa u
    }
};
```

**Usage**
```cpp
TarjanSCC tj(n);
tj.addEdge(u, v);
auto comp = tj.run();
```

## 2.11 Kosaraju SCC

**Time:** `O(V + E)`  
**Space:** `O(V + E)`

```cpp
struct KosarajuSCC {
    int n;
    vector<vector<int>> g, rg;
    vector<char> vis;
    vector<int> order, comp;

    KosarajuSCC(int n)
        : n(n), g(n), rg(n), vis(n, false), comp(n, -1) {}

    void addEdge(int u, int v) {
        g[u].push_back(v);
        rg[v].push_back(u);
    }

    void dfs1(int u) {
        vis[u] = true;
        for (int v : g[u]) if (!vis[v]) dfs1(v);
        order.push_back(u);
    }

    void dfs2(int u, int id) {
        comp[u] = id;
        for (int v : rg[u]) if (comp[v] == -1) dfs2(v, id);
    }

    vector<int> run() {
        for (int u = 0; u < n; ++u)
            if (!vis[u]) dfs1(u);

        reverse(order.begin(), order.end());

        int id = 0;
        for (int u : order)
            if (comp[u] == -1) dfs2(u, id++);

        return comp;
    }
};
```

**Usage**
```cpp
KosarajuSCC ks(n);
ks.addEdge(u, v);
auto comp = ks.run();
```

## 2.12 Topological Sort (Kahn)

**Time:** `O(V + E)`  
**Space:** `O(V)`

```cpp
// Trả về {} nếu đồ thị có chu trình.
vector<int> topo_sort(const vector<vector<int>>& g) {
    int n = g.size();
    vector<int> indeg(n, 0);

    for (int u = 0; u < n; ++u)
        for (int v : g[u])
            ++indeg[v]; // KEY: tăng indegree của đỉnh đích v

    queue<int> q;
    for (int i = 0; i < n; ++i)
        if (indeg[i] == 0) q.push(i);

    vector<int> order;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        order.push_back(u);

        for (int v : g[u])
            if (--indeg[v] == 0)
                q.push(v);
    }

    if ((int)order.size() != n) return {};
    return order;
}
```

**Usage**
```cpp
auto order = topo_sort(g);
if (order.empty()) cout << "cycle";
```

## 2.13 Eulerian Path - Directed Graph

**Time:** `O(E)`  
**Space:** `O(V + E)`  
**Điều kiện:** phải kiểm tra degree/connectivity tùy bài.

```cpp
// Hierholzer cho đồ thị có hướng.
// g[u] chứa danh sách đỉnh v của từng cạnh u -> v.
// Hàm trả đường đi có E+1 đỉnh nếu dùng được tất cả cạnh.
vector<int> euler_path_directed(vector<vector<int>> g, int start) {
    int n = g.size();
    vector<int> ptr(n, 0), st, path;
    st.push_back(start);

    while (!st.empty()) {
        int u = st.back();

        if (ptr[u] < (int)g[u].size()) {
            int v = g[u][ptr[u]++];
            st.push_back(v);
        } else {
            path.push_back(u);
            st.pop_back();
        }
    }

    reverse(path.begin(), path.end());
    return path;
}
```

**Usage**
```cpp
auto path = euler_path_directed(g, start);
```

## 2.14 LCA - Binary Lifting

**Build:** `O(N log N)`  
**Query:** `O(log N)`  
**Space:** `O(N log N)`

```cpp
struct LCA {
    int n, LOG;
    vector<vector<int>> g, up;
    vector<int> depth;

    LCA(int n) : n(n), g(n), depth(n) {
        LOG = 1;
        while ((1 << LOG) <= n) ++LOG;
        up.assign(LOG, vector<int>(n));
    }

    void addEdge(int u, int v) {
        g[u].push_back(v);
        g[v].push_back(u);
    }

    void dfs(int u, int p) {
        up[0][u] = p;

        for (int j = 1; j < LOG; ++j)
            up[j][u] = up[j - 1][ up[j - 1][u] ];

        for (int v : g[u]) {
            if (v == p) continue;
            depth[v] = depth[u] + 1;
            dfs(v, u);
        }
    }

    void build(int root = 0) {
        depth[root] = 0;
        dfs(root, root);
    }

    int kthAncestor(int u, int k) const {
        for (int j = 0; j < LOG; ++j)
            if (k >> j & 1)
                u = up[j][u];
        return u;
    }

    int query(int a, int b) const {
        if (depth[a] < depth[b]) swap(a, b);

        a = kthAncestor(a, depth[a] - depth[b]);
        if (a == b) return a;

        for (int j = LOG - 1; j >= 0; --j) {
            if (up[j][a] != up[j][b]) {
                a = up[j][a];
                b = up[j][b];
            }
        }
        return up[0][a];
    }
};
```

**Usage**
```cpp
LCA lca(n);
lca.addEdge(u, v);
lca.build(0);
int p = lca.query(a, b);
```

## 2.15 Heavy-Light Decomposition (HLD)

**Build:** `O(N)`  
**Path query/update với Segment Tree:** `O(log^2 N)`  
**Space:** `O(N)` ngoài segment tree

```cpp
// HLD skeleton: biến path trên cây thành O(log N) đoạn liên tục trên base array.
// SegmentTree phía dưới cần có query(l,r) và update(...) phù hợp bài.
struct HLD {
    int n, timer = 0;
    vector<vector<int>> g;
    vector<int> parent, depth, heavy, head, pos, sz;

    HLD(int n)
        : n(n), g(n), parent(n), depth(n), heavy(n, -1),
          head(n), pos(n), sz(n) {}

    void addEdge(int u, int v) {
        g[u].push_back(v);
        g[v].push_back(u);
    }

    int dfs(int u, int p) {
        parent[u] = p;
        sz[u] = 1;
        int bestSize = 0;

        for (int v : g[u]) {
            if (v == p) continue;
            depth[v] = depth[u] + 1;
            int sub = dfs(v, u);
            sz[u] += sub;

            if (sub > bestSize) {
                bestSize = sub;
                heavy[u] = v;
            }
        }
        return sz[u];
    }

    void decompose(int u, int h) {
        head[u] = h;
        pos[u] = timer++;

        if (heavy[u] != -1)
            decompose(heavy[u], h);

        for (int v : g[u]) {
            if (v == parent[u] || v == heavy[u]) continue;
            decompose(v, v);
        }
    }

    void build(int root = 0) {
        depth[root] = 0;
        dfs(root, root);
        decompose(root, root);
    }

    // Ví dụ query path tổng; Seg phải có query(l, r).
    template<class Seg>
    long long queryPath(int a, int b, Seg& seg) {
        long long ans = 0;

        while (head[a] != head[b]) {
            if (depth[head[a]] < depth[head[b]]) swap(a, b);
            ans += seg.query(pos[head[a]], pos[a]);
            a = parent[head[a]];
        }

        if (depth[a] > depth[b]) swap(a, b);
        ans += seg.query(pos[a], pos[b]);
        return ans;
    }
};
```

**Usage**
```cpp
HLD hld(n); hld.addEdge(u, v); hld.build(0);
ll ans = hld.queryPath(a, b, seg);
```

## 2.16 Centroid Decomposition

**Build:** `O(N log N)`  
**Space:** `O(N)`

```cpp
struct CentroidDecomposition {
    int n;
    vector<vector<int>> g;
    vector<int> sub, centroidParent;
    vector<char> dead;

    CentroidDecomposition(int n)
        : n(n), g(n), sub(n), centroidParent(n, -1), dead(n, false) {}

    void addEdge(int u, int v) {
        g[u].push_back(v);
        g[v].push_back(u);
    }

    int calcSize(int u, int p) {
        sub[u] = 1;
        for (int v : g[u])
            if (v != p && !dead[v])
                sub[u] += calcSize(v, u);
        return sub[u];
    }

    int findCentroid(int u, int p, int total) {
        for (int v : g[u]) {
            if (v == p || dead[v]) continue;
            if (sub[v] > total / 2)
                return findCentroid(v, u, total);
        }
        return u;
    }

    int build(int entry, int p = -1) {
        int total = calcSize(entry, -1);
        int c = findCentroid(entry, -1, total);

        centroidParent[c] = p;
        dead[c] = true;

        for (int v : g[c])
            if (!dead[v])
                build(v, c);

        return c;
    }
};
```

**Usage**
```cpp
CentroidDecomposition cd(n);
cd.addEdge(u, v);
int root = cd.build(0);
```

## 2.17 Bipartite Matching - Kuhn

**Time:** `O(VE)`; thường `O(L * E)`  
**Space:** `O(V + E)`

```cpp
// Left side: 0..nL-1, Right side: 0..nR-1.
struct KuhnMatching {
    int nL, nR;
    vector<vector<int>> g;
    vector<int> matchR;
    vector<char> vis;

    KuhnMatching(int nL, int nR)
        : nL(nL), nR(nR), g(nL), matchR(nR, -1), vis(nL) {}

    void addEdge(int uLeft, int vRight) {
        g[uLeft].push_back(vRight);
    }

    bool dfs(int u) {
        if (vis[u]) return false;
        vis[u] = true;

        for (int v : g[u]) {
            if (matchR[v] == -1 || dfs(matchR[v])) {
                matchR[v] = u;
                return true;
            }
        }
        return false;
    }

    int maxMatching() {
        int ans = 0;
        for (int u = 0; u < nL; ++u) {
            fill(vis.begin(), vis.end(), false);
            ans += dfs(u);
        }
        return ans;
    }
};
```

**Usage**
```cpp
KuhnMatching bm(nL, nR);
bm.addEdge(u, v);
int matching = bm.maxMatching();
```

## 2.18 Max Flow - Dinic

**Time:** `O(V^2 E)` general; nhanh trong thực tế.  
**Space:** `O(V + E)`

```cpp
struct Dinic {
    struct Edge {
        int to, rev;
        long long cap;
    };

    int n;
    vector<vector<Edge>> g;
    vector<int> level, it;

    Dinic(int n) : n(n), g(n), level(n), it(n) {}

    void addEdge(int u, int v, long long cap) {
        Edge a{v, (int)g[v].size(), cap};
        Edge b{u, (int)g[u].size(), 0}; // reverse edge
        g[u].push_back(a);
        g[v].push_back(b);
    }

    bool bfs(int s, int t) {
        fill(level.begin(), level.end(), -1);
        queue<int> q;
        level[s] = 0;
        q.push(s);

        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (const Edge& e : g[u]) {
                if (e.cap > 0 && level[e.to] == -1) {
                    level[e.to] = level[u] + 1;
                    q.push(e.to);
                }
            }
        }
        return level[t] != -1;
    }

    long long dfs(int u, int t, long long pushed) {
        if (u == t || pushed == 0) return pushed;

        for (int& i = it[u]; i < (int)g[u].size(); ++i) {
            Edge& e = g[u][i];

            if (e.cap <= 0 || level[e.to] != level[u] + 1)
                continue;

            long long f = dfs(e.to, t, min(pushed, e.cap));
            if (f == 0) continue;

            e.cap -= f;
            g[e.to][e.rev].cap += f;
            return f;
        }
        return 0;
    }

    long long maxFlow(int s, int t) {
        long long flow = 0;

        while (bfs(s, t)) {
            fill(it.begin(), it.end(), 0);

            while (long long f = dfs(s, t, INF64))
                flow += f;
        }
        return flow;
    }
};
```

**Usage**
```cpp
Dinic mf(n);
mf.addEdge(u, v, cap);
ll flow = mf.maxFlow(s, t);
```

## 2.19 Min Cost Max Flow - Potentials + Dijkstra

**Time:** `O(VE + F * E log V)` với Bellman-Ford khởi tạo potential và `F` lần augment  
**Space:** `O(V + E)`  
**Hỗ trợ:** cạnh có cost âm, miễn không có negative-cost cycle khả dụng gây cost không bị chặn.

```cpp
struct MinCostMaxFlow {
    struct Edge {
        int to, rev;
        long long cap, cost;
    };

    int n;
    vector<vector<Edge>> g;

    MinCostMaxFlow(int n) : n(n), g(n) {}

    void addEdge(int u, int v, long long cap, long long cost) {
        Edge a{v, (int)g[v].size(), cap, cost};
        Edge b{u, (int)g[u].size(), 0, -cost};
        g[u].push_back(a);
        g[v].push_back(b);
    }

    // Bellman-Ford một lần để potential hợp lệ cả khi có cost âm.
    vector<long long> initialPotential(int s) {
        vector<long long> d(n, INF64);
        d[s] = 0;

        for (int it = 0; it < n - 1; ++it) {
            bool changed = false;

            for (int u = 0; u < n; ++u) {
                if (d[u] == INF64) continue;

                for (const Edge& e : g[u]) {
                    if (e.cap <= 0) continue;

                    if (d[e.to] > d[u] + e.cost) {
                        d[e.to] = d[u] + e.cost;
                        changed = true;
                    }
                }
            }

            if (!changed) break;
        }

        vector<long long> pot(n, 0);
        for (int v = 0; v < n; ++v)
            if (d[v] != INF64)
                pot[v] = d[v];

        return pot;
    }

    // Trả {flow, minCost}; flowLimit mặc định lấy max flow.
    pair<long long,long long> minCostFlow(
        int s, int t, long long flowLimit = INF64
    ) {
        long long flow = 0, totalCost = 0;
        vector<long long> pot = initialPotential(s);

        while (flow < flowLimit) {
            vector<long long> dist(n, INF64);
            vector<int> pv(n, -1), pe(n, -1);

            using State = pair<long long,int>;
            priority_queue<State, vector<State>, greater<State>> pq;

            dist[s] = 0;
            pq.push({0, s});

            while (!pq.empty()) {
                auto [du, u] = pq.top();
                pq.pop();

                if (du != dist[u]) continue;

                for (int i = 0; i < (int)g[u].size(); ++i) {
                    const Edge& e = g[u][i];
                    if (e.cap <= 0) continue;

                    // Reduced cost >= 0 khi potential hợp lệ.
                    long long reduced = e.cost + pot[u] - pot[e.to];

                    if (dist[e.to] > du + reduced) {
                        dist[e.to] = du + reduced;
                        pv[e.to] = u;
                        pe[e.to] = i;
                        pq.push({dist[e.to], e.to});
                    }
                }
            }

            if (dist[t] == INF64) break; // không augment thêm được

            // Cập nhật potential bằng shortest reduced distance.
            for (int v = 0; v < n; ++v)
                if (dist[v] != INF64)
                    pot[v] += dist[v];

            long long add = flowLimit - flow;

            for (int v = t; v != s; v = pv[v])
                add = min(add, g[pv[v]][pe[v]].cap);

            for (int v = t; v != s; v = pv[v]) {
                Edge& e = g[pv[v]][pe[v]];
                e.cap -= add;
                g[v][e.rev].cap += add;
            }

            flow += add;

            // Sau update, pot[t] - pot[s] = shortest path cost thật.
            totalCost += add * (pot[t] - pot[s]);
        }

        return {flow, totalCost};
    }
};
```

**Usage**
```cpp
MinCostMaxFlow mcmf(n);
mcmf.addEdge(u, v, cap, cost);
auto [flow, minCost] = mcmf.minCostFlow(s, t);
```

---

# 3. Cấu trúc dữ liệu

## 3.1 Segment Tree + Lazy Propagation

**Build:** `O(N)`  
**Range add / Range sum query:** `O(log N)`  
**Space:** `O(N)`

```cpp
struct SegmentTree {
    int n;
    vector<long long> tree; // tổng của segment
    vector<long long> lazy; // giá trị cộng còn treo

    SegmentTree(int n) : n(n), tree(4 * n), lazy(4 * n) {}

    void build(int id, int l, int r, const vector<long long>& a) {
        if (l == r) {
            tree[id] = a[l];
            return;
        }

        int mid = (l + r) / 2;
        build(id * 2, l, mid, a);
        build(id * 2 + 1, mid + 1, r, a);
        tree[id] = tree[id * 2] + tree[id * 2 + 1];
    }

    void build(const vector<long long>& a) {
        build(1, 0, n - 1, a);
    }

    void apply(int id, int l, int r, long long val) {
        tree[id] += val * (r - l + 1);
        lazy[id] += val;
    }

    void push(int id, int l, int r) {
        if (lazy[id] == 0 || l == r) return;

        int mid = (l + r) / 2;
        apply(id * 2, l, mid, lazy[id]);
        apply(id * 2 + 1, mid + 1, r, lazy[id]);
        lazy[id] = 0;
    }

    // Cộng val vào [ql, qr].
    void update(int id, int l, int r, int ql, int qr, long long val) {
        if (qr < l || r < ql) return;

        if (ql <= l && r <= qr) {
            apply(id, l, r, val);
            return;
        }

        push(id, l, r);
        int mid = (l + r) / 2;
        update(id * 2, l, mid, ql, qr, val);
        update(id * 2 + 1, mid + 1, r, ql, qr, val);
        tree[id] = tree[id * 2] + tree[id * 2 + 1];
    }

    void update(int l, int r, long long val) {
        update(1, 0, n - 1, l, r, val);
    }

    // Tổng [ql, qr].
    long long query(int id, int l, int r, int ql, int qr) {
        if (qr < l || r < ql) return 0;

        if (ql <= l && r <= qr)
            return tree[id];

        push(id, l, r);
        int mid = (l + r) / 2;
        return query(id * 2, l, mid, ql, qr)
             + query(id * 2 + 1, mid + 1, r, ql, qr);
    }

    long long query(int l, int r) {
        return query(1, 0, n - 1, l, r);
    }
};
```

**Usage**
```cpp
SegmentTree seg(n); seg.build(a);
seg.update(l, r, x); cout << seg.query(l, r);
```

## 3.2 Fenwick Tree / BIT

**Update:** `O(log N)`  
**Prefix/range sum:** `O(log N)`  
**Space:** `O(N)`

```cpp
struct Fenwick {
    int n;
    vector<long long> bit;

    Fenwick(int n) : n(n), bit(n + 1, 0) {}

    // Cộng delta vào a[idx], idx 0-based.
    void add(int idx, long long delta) {
        for (++idx; idx <= n; idx += idx & -idx)
            bit[idx] += delta;
    }

    // Tổng a[0..idx].
    long long sumPrefix(int idx) const {
        long long ans = 0;
        for (++idx; idx > 0; idx -= idx & -idx)
            ans += bit[idx];
        return ans;
    }

    // Tổng a[l..r].
    long long sumRange(int l, int r) const {
        if (l > r) return 0;
        return sumPrefix(r) - (l ? sumPrefix(l - 1) : 0);
    }
};
```

**Usage**
```cpp
Fenwick fw(n);
fw.add(i, delta); cout << fw.sumRange(l, r);
```

## 3.3 Sparse Table - RMQ Minimum

**Build:** `O(N log N)`  
**Query:** `O(1)`  
**Space:** `O(N log N)`  
**Điều kiện:** operation phải idempotent như `min/max/gcd`.

```cpp
struct SparseTable {
    int n, LOG;
    vector<int> lg;
    vector<vector<int>> st;

    SparseTable(const vector<int>& a) {
        n = a.size();

        lg.assign(n + 1, 0);
        for (int i = 2; i <= n; ++i)
            lg[i] = lg[i / 2] + 1;

        LOG = lg[n] + 1;
        st.assign(LOG, vector<int>(n));
        st[0] = a;

        for (int k = 1; k < LOG; ++k) {
            for (int i = 0; i + (1 << k) <= n; ++i) {
                st[k][i] = min(
                    st[k - 1][i],
                    st[k - 1][i + (1 << (k - 1))]
                );
            }
        }
    }

    int query(int l, int r) const {
        int k = lg[r - l + 1];
        return min(st[k][l], st[k][r - (1 << k) + 1]);
    }
};
```

**Usage**
```cpp
SparseTable st(a);
int mn = st.query(l, r);
```

## 3.4 Square Root Decomposition

**Build:** `O(N)`  
**Point update:** `O(1)`  
**Range sum:** `O(sqrt N)`  
**Space:** `O(N)`

```cpp
struct SqrtDecomposition {
    int n, B, numBlocks;
    vector<long long> a, blockSum;

    SqrtDecomposition(const vector<long long>& init) : a(init) {
        n = a.size();
        B = max(1, (int)sqrt(n));
        numBlocks = (n + B - 1) / B;
        blockSum.assign(numBlocks, 0);

        for (int i = 0; i < n; ++i)
            blockSum[i / B] += a[i];
    }

    // Gán a[idx] = val.
    void setValue(int idx, long long val) {
        blockSum[idx / B] += val - a[idx];
        a[idx] = val;
    }

    long long query(int l, int r) const {
        long long ans = 0;

        while (l <= r && l % B != 0)
            ans += a[l++];

        while (l + B - 1 <= r) {
            ans += blockSum[l / B];
            l += B;
        }

        while (l <= r)
            ans += a[l++];

        return ans;
    }
};
```

**Usage**
```cpp
SqrtDecomposition sq(a);
sq.setValue(i, x); cout << sq.query(l, r);
```

## 3.5 Mo's Algorithm - Distinct Values

**Time:** khoảng `O((N + Q) sqrt N)` thao tác add/remove  
**Space:** `O(N + Q)`

```cpp
struct MoQuery {
    int l, r, id;
};

vector<int> mo_distinct(vector<int> a, vector<MoQuery> queries) {
    int n = a.size();
    int B = max(1, (int)sqrt(n));

    // Coordinate compression để freq dùng vector.
    vector<int> vals = a;
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());

    for (int& x : a)
        x = lower_bound(vals.begin(), vals.end(), x) - vals.begin();

    sort(queries.begin(), queries.end(), [&](const MoQuery& A, const MoQuery& Bq) {
        int blockA = A.l / B;
        int blockB = Bq.l / B;

        if (blockA != blockB) return blockA < blockB;

        // Odd-even optimization giảm chuyển động con trỏ.
        if (blockA & 1) return A.r > Bq.r;
        return A.r < Bq.r;
    });

    vector<int> freq(vals.size(), 0);
    vector<int> ans(queries.size());

    int curL = 0, curR = -1;
    int distinct = 0;

    auto add = [&](int idx) {
        if (freq[a[idx]]++ == 0) ++distinct;
    };

    auto remove = [&](int idx) {
        if (--freq[a[idx]] == 0) --distinct;
    };

    for (auto q : queries) {
        while (curL > q.l) add(--curL);
        while (curR < q.r) add(++curR);
        while (curL < q.l) remove(curL++);
        while (curR > q.r) remove(curR--);

        ans[q.id] = distinct;
    }

    return ans;
}
```

**Usage**
```cpp
vector<MoQuery> qs = {{l, r, 0}};
auto ans = mo_distinct(a, qs);
```

## 3.6 Treap - Ordered Set

**Expected Time:** `O(log N)` mỗi insert/erase/find/k-th  
**Space:** `O(N)`  
**Lưu ý:** template này lưu **key duy nhất** như `std::set`.

```cpp
struct Treap {
    struct Node {
        int key, priority, sz;
        Node *l, *r;

        Node(int key, int priority)
            : key(key), priority(priority), sz(1), l(nullptr), r(nullptr) {}
    };

    mt19937 rng{(uint32_t)chrono::steady_clock::now().time_since_epoch().count()};
    Node* root = nullptr;

    int size(Node* t) const {
        return t ? t->sz : 0;
    }

    void pull(Node* t) {
        if (t) t->sz = 1 + size(t->l) + size(t->r);
    }

    // Split: a chứa key <= x, b chứa key > x.
    void split(Node* t, int x, Node*& a, Node*& b) {
        if (!t) {
            a = b = nullptr;
            return;
        }

        if (t->key <= x) {
            a = t;
            split(t->r, x, a->r, b);
            pull(a);
        } else {
            b = t;
            split(t->l, x, a, b->l);
            pull(b);
        }
    }

    Node* merge(Node* a, Node* b) {
        if (!a) return b;
        if (!b) return a;

        if (a->priority > b->priority) {
            a->r = merge(a->r, b);
            pull(a);
            return a;
        } else {
            b->l = merge(a, b->l);
            pull(b);
            return b;
        }
    }

    bool contains(Node* t, int key) const {
        while (t) {
            if (key == t->key) return true;
            t = key < t->key ? t->l : t->r;
        }
        return false;
    }

    bool contains(int key) const {
        return contains(root, key);
    }

    void insert(int key) {
        if (contains(key)) return;

        Node *a, *b;
        split(root, key, a, b);

        Node* node = new Node(key, (int)rng());
        root = merge(merge(a, node), b);
    }

    Node* erase(Node* t, int key) {
        if (!t) return nullptr;

        if (key == t->key) {
            Node* res = merge(t->l, t->r);
            delete t;
            return res;
        }

        if (key < t->key) t->l = erase(t->l, key);
        else t->r = erase(t->r, key);

        pull(t);
        return t;
    }

    void erase(int key) {
        root = erase(root, key);
    }

    // k = 1..size(root). Trả k-th smallest.
    int kth(Node* t, int k) const {
        int leftSize = size(t->l);

        if (k == leftSize + 1) return t->key;
        if (k <= leftSize) return kth(t->l, k);
        return kth(t->r, k - leftSize - 1);
    }

    int kth(int k) const {
        return kth(root, k);
    }
};
```

**Usage**
```cpp
Treap tr; tr.insert(10); tr.insert(3);
cout << tr.kth(1); tr.erase(10);
```

## 3.7 Splay Tree - Multiset

**Amortized Time:** `O(log N)` cho insert/erase/rank/k-th  
**Space:** `O(N)`

```cpp
struct SplayMultiset {
    struct Node {
        int ch[2] = {0, 0}; // left/right child index
        int fa = 0;         // parent index
        int key = 0;
        int cnt = 0;        // số lần key xuất hiện
        int sz = 0;         // tổng số phần tử trong subtree, tính cả duplicate
    };

    vector<Node> t = vector<Node>(1); // node 0 = null
    int root = 0;

    int size(int x) const {
        return x ? t[x].sz : 0;
    }

    void pull(int x) {
        if (!x) return;
        t[x].sz = size(t[x].ch[0]) + size(t[x].ch[1]) + t[x].cnt;
    }

    int newNode(int key, int fa) {
        Node nd;
        nd.key = key;
        nd.fa = fa;
        nd.cnt = nd.sz = 1;
        t.push_back(nd);
        return (int)t.size() - 1;
    }

    void rotate(int x) {
        int y = t[x].fa;
        int z = t[y].fa;
        int dx = (t[y].ch[1] == x);
        int b = t[x].ch[dx ^ 1];

        if (z)
            t[z].ch[t[z].ch[1] == y] = x;
        else
            root = x;

        t[x].fa = z;

        t[x].ch[dx ^ 1] = y;
        t[y].fa = x;

        t[y].ch[dx] = b;
        if (b) t[b].fa = y;

        pull(y);
        pull(x);
    }

    void splay(int x, int goal = 0) {
        while (t[x].fa != goal) {
            int y = t[x].fa;
            int z = t[y].fa;

            if (z != goal) {
                bool zigzig = ((t[z].ch[1] == y) == (t[y].ch[1] == x));
                if (zigzig) rotate(y);
                else rotate(x);
            }
            rotate(x);
        }

        if (goal == 0) root = x;
    }

    void insert(int key) {
        if (!root) {
            root = newNode(key, 0);
            return;
        }

        int u = root, p = 0;

        while (u) {
            p = u;

            if (t[u].key == key) {
                ++t[u].cnt;
                pull(u);
                splay(u);
                return;
            }

            u = t[u].ch[key > t[u].key];
        }

        int x = newNode(key, p);
        t[p].ch[key > t[p].key] = x;
        splay(x);
    }

    // Tìm key; nếu thấy thì đưa node đó lên root.
    int findNode(int key) {
        int u = root, last = 0;

        while (u) {
            last = u;
            if (t[u].key == key) {
                splay(u);
                return u;
            }
            u = t[u].ch[key > t[u].key];
        }

        if (last) splay(last);
        return 0;
    }

    // Số phần tử < key.
    int countLess(int key) {
        int u = root, ans = 0, last = 0;

        while (u) {
            last = u;

            if (key <= t[u].key) {
                u = t[u].ch[0];
            } else {
                ans += size(t[u].ch[0]) + t[u].cnt;
                u = t[u].ch[1];
            }
        }

        if (last) splay(last);
        return ans;
    }

    // k = 1..size(root).
    int kth(int k) {
        int u = root;

        while (u) {
            int leftSize = size(t[u].ch[0]);

            if (k <= leftSize) {
                u = t[u].ch[0];
            } else if (k <= leftSize + t[u].cnt) {
                splay(u);
                return t[u].key;
            } else {
                k -= leftSize + t[u].cnt;
                u = t[u].ch[1];
            }
        }

        throw out_of_range("k is invalid");
    }

    // Xóa đúng 1 occurrence của key.
    void eraseOne(int key) {
        int x = findNode(key);
        if (!x || t[root].key != key) return;

        if (t[root].cnt > 1) {
            --t[root].cnt;
            pull(root);
            return;
        }

        int L = t[root].ch[0];
        int R = t[root].ch[1];

        if (!L) {
            root = R;
            if (root) t[root].fa = 0;
            return;
        }

        t[L].fa = 0;
        root = L;

        // Đưa max của cây trái lên root rồi nối cây phải.
        int u = L;
        while (t[u].ch[1]) u = t[u].ch[1];
        splay(u);

        t[root].ch[1] = R;
        if (R) t[R].fa = root;
        pull(root);
    }
};
```

**Usage**
```cpp
SplayMultiset sp; sp.insert(5); sp.insert(5);
cout << sp.countLess(10); sp.eraseOne(5);
```

---

# 4. Xử lý xâu (String)

## 4.1 Trie

**Insert/Search:** `O(|S|)`  
**Space:** `O(tổng độ dài các chuỗi)`  
**Alphabet:** `a..z`.

```cpp
struct Trie {
    struct Node {
        int next[26];
        int endCount; // số chuỗi kết thúc tại node

        Node() : endCount(0) {
            fill(next, next + 26, -1);
        }
    };

    vector<Node> t;

    Trie() {
        t.emplace_back(); // root = 0
    }

    void insert(const string& s) {
        int u = 0;

        for (char ch : s) {
            int c = ch - 'a';

            if (t[u].next[c] == -1) {
                t[u].next[c] = t.size();
                t.emplace_back();
            }

            u = t[u].next[c];
        }

        ++t[u].endCount;
    }

    bool contains(const string& s) const {
        int u = 0;

        for (char ch : s) {
            int c = ch - 'a';
            if (t[u].next[c] == -1) return false;
            u = t[u].next[c];
        }

        return t[u].endCount > 0;
    }
};
```

**Usage**
```cpp
Trie trie; trie.insert("abc");
cout << trie.contains("abc");
```

## 4.2 Suffix Array

**Time:** `O(N log N)`  
**Space:** `O(N)`  
**Output:** `sa[i]` = vị trí bắt đầu của suffix nhỏ thứ `i`.

```cpp
vector<int> build_suffix_array(string s) {
    // '\0' nhỏ hơn các ký tự thông thường trong input contest.
    s.push_back(char(0));
    int n = s.size();

    vector<int> p(n), c(n);

    // Sort theo ký tự đầu tiên.
    {
        vector<pair<unsigned char,int>> a(n);
        for (int i = 0; i < n; ++i)
            a[i] = {(unsigned char)s[i], i};

        sort(a.begin(), a.end());

        for (int i = 0; i < n; ++i)
            p[i] = a[i].second;

        c[p[0]] = 0;
        for (int i = 1; i < n; ++i)
            c[p[i]] = c[p[i - 1]] + (a[i].first != a[i - 1].first);
    }

    vector<int> cnt(n), pNew(n), cNew(n);

    for (int h = 0; (1 << h) < n; ++h) {
        int len = 1 << h;

        // Dịch suffix sang trái len, rồi counting-sort theo class c.
        for (int i = 0; i < n; ++i) {
            pNew[i] = p[i] - len;
            if (pNew[i] < 0) pNew[i] += n;
        }

        fill(cnt.begin(), cnt.end(), 0);
        for (int x : pNew) ++cnt[c[x]];
        for (int i = 1; i < n; ++i) cnt[i] += cnt[i - 1];

        for (int i = n - 1; i >= 0; --i)
            p[--cnt[c[pNew[i]]]] = pNew[i];

        cNew[p[0]] = 0;

        for (int i = 1; i < n; ++i) {
            pair<int,int> cur = {
                c[p[i]],
                c[(p[i] + len) % n]
            };

            pair<int,int> prev = {
                c[p[i - 1]],
                c[(p[i - 1] + len) % n]
            };

            cNew[p[i]] = cNew[p[i - 1]] + (cur != prev);
        }

        c.swap(cNew);
    }

    // Bỏ suffix chỉ gồm sentinel '\0'.
    p.erase(p.begin());
    return p;
}
```

**Usage**
```cpp
auto sa = build_suffix_array(s);
cout << sa[0];
```

## 4.3 Suffix Automaton (SAM)

**Build:** `O(N * alphabet-transition-cost)`; với `map` thường `O(N log alphabet)`  
**Space:** `O(N)` states  
**Ứng dụng:** substring, distinct substrings, longest common substring...

```cpp
struct SuffixAutomaton {
    struct State {
        int len = 0;       // độ dài lớn nhất của substring thuộc state
        int link = -1;     // suffix link
        map<char,int> next;
    };

    vector<State> st;
    int last;

    SuffixAutomaton() {
        st.reserve(2);
        st.push_back(State()); // state 0 = root
        last = 0;
    }

    void extend(char ch) {
        int cur = st.size();
        st.push_back(State());
        st[cur].len = st[last].len + 1;

        int p = last;

        while (p != -1 && !st[p].next.count(ch)) {
            st[p].next[ch] = cur;
            p = st[p].link;
        }

        if (p == -1) {
            st[cur].link = 0;
        } else {
            int q = st[p].next[ch];

            if (st[p].len + 1 == st[q].len) {
                st[cur].link = q;
            } else {
                int clone = st.size();
                st.push_back(st[q]);

                st[clone].len = st[p].len + 1;

                while (p != -1 && st[p].next[ch] == q) {
                    st[p].next[ch] = clone;
                    p = st[p].link;
                }

                st[q].link = st[cur].link = clone;
            }
        }

        last = cur;
    }

    void build(const string& s) {
        st.reserve(2 * s.size());
        for (char ch : s) extend(ch);
    }

    bool contains(const string& pattern) const {
        int u = 0;

        for (char ch : pattern) {
            auto it = st[u].next.find(ch);
            if (it == st[u].next.end()) return false;
            u = it->second;
        }

        return true;
    }

    // Số substring khác nhau.
    long long countDistinctSubstrings() const {
        long long ans = 0;

        for (int v = 1; v < (int)st.size(); ++v)
            ans += st[v].len - st[st[v].link].len;

        return ans;
    }
};
```

**Usage**
```cpp
SuffixAutomaton sam; sam.build(s);
cout << sam.contains("abc");
```

## 4.4 Aho-Corasick

**Build:** `O(tổng độ dài pattern * alphabet)`  
**Search:** `O(|text| + số state * alphabet)` sau build  
**Space:** `O(tổng độ dài pattern * alphabet)`  
**Alphabet:** `a..z`.

```cpp
struct AhoCorasick {
    static const int ALPHA = 26;

    struct Node {
        int next[ALPHA];
        int link = 0;

        Node() {
            fill(next, next + ALPHA, -1);
        }
    };

    vector<Node> t;
    vector<int> bfsOrder;
    vector<int> terminal; // terminal[idPattern] = node kết thúc pattern

    AhoCorasick() {
        t.emplace_back();
    }

    int addPattern(const string& s) {
        int u = 0;

        for (char ch : s) {
            int c = ch - 'a';

            if (t[u].next[c] == -1) {
                t[u].next[c] = t.size();
                t.emplace_back();
            }

            u = t[u].next[c];
        }

        terminal.push_back(u);
        return terminal.size() - 1; // pattern id
    }

    void build() {
        queue<int> q;

        for (int c = 0; c < ALPHA; ++c) {
            int v = t[0].next[c];

            if (v == -1) {
                t[0].next[c] = 0;
            } else {
                t[v].link = 0;
                q.push(v);
            }
        }

        bfsOrder.clear();

        while (!q.empty()) {
            int u = q.front(); q.pop();
            bfsOrder.push_back(u);

            for (int c = 0; c < ALPHA; ++c) {
                int v = t[u].next[c];

                if (v == -1) {
                    t[u].next[c] = t[t[u].link].next[c];
                } else {
                    t[v].link = t[t[u].link].next[c];
                    q.push(v);
                }
            }
        }
    }

    // Trả số lần xuất hiện của từng pattern trong text.
    vector<long long> countOccurrences(const string& text) const {
        vector<long long> cnt(t.size(), 0);
        int u = 0;

        for (char ch : text) {
            int c = ch - 'a';
            u = t[u].next[c];
            ++cnt[u];
        }

        // Propagate occurrence từ state xuống suffix-link ancestor.
        for (int i = (int)bfsOrder.size() - 1; i >= 0; --i) {
            int v = bfsOrder[i];
            cnt[t[v].link] += cnt[v];
        }

        vector<long long> ans(terminal.size());

        for (int id = 0; id < (int)terminal.size(); ++id)
            ans[id] = cnt[terminal[id]];

        return ans;
    }
};
```

**Usage**
```cpp
AhoCorasick ac; int id = ac.addPattern("aba"); ac.build();
auto cnt = ac.countOccurrences(text);
```

## 4.5 KMP

**Prefix function:** `O(N)`  
**Pattern search:** `O(N + M)`  
**Space:** `O(M)`

```cpp
vector<int> prefix_function(const string& s) {
    int n = s.size();
    vector<int> pi(n);

    for (int i = 1; i < n; ++i) {
        int j = pi[i - 1];

        while (j > 0 && s[i] != s[j])
            j = pi[j - 1];

        if (s[i] == s[j]) ++j;
        pi[i] = j;
    }

    return pi;
}

// Trả mọi vị trí bắt đầu (0-based) của pattern trong text.
vector<int> kmp_search(const string& text, const string& pattern) {
    vector<int> pi = prefix_function(pattern);
    vector<int> pos;

    int j = 0;

    for (int i = 0; i < (int)text.size(); ++i) {
        while (j > 0 && text[i] != pattern[j])
            j = pi[j - 1];

        if (text[i] == pattern[j]) ++j;

        if (j == (int)pattern.size()) {
            pos.push_back(i - (int)pattern.size() + 1);
            j = pi[j - 1];
        }
    }

    return pos;
}
```

**Usage**
```cpp
auto positions = kmp_search(text, pattern);
```

## 4.6 Z-Algorithm

**Time:** `O(N)`  
**Space:** `O(N)`  
**Output:** `z[i]` = LCP của `s` và `s[i..]`.

```cpp
vector<int> z_function(const string& s) {
    int n = s.size();
    vector<int> z(n);

    for (int i = 1, l = 0, r = 0; i < n; ++i) {
        if (i <= r)
            z[i] = min(r - i + 1, z[i - l]);

        while (i + z[i] < n && s[z[i]] == s[i + z[i]])
            ++z[i];

        if (i + z[i] - 1 > r) {
            l = i;
            r = i + z[i] - 1;
        }
    }

    if (n) z[0] = n;
    return z;
}
```

**Usage**
```cpp
auto z = z_function(pattern + "#" + text);
```

## 4.7 Double String Hashing

**Build:** `O(N)`  
**Substring hash:** `O(1)`  
**Space:** `O(N)`  
**Lưu ý:** hashing có xác suất collision; double hash làm xác suất rất nhỏ.

```cpp
struct DoubleHash {
    static const long long MOD1 = 1000000007LL;
    static const long long MOD2 = 1000000009LL;
    static const long long BASE = 911382323LL;

    int n;
    vector<long long> h1, h2, p1, p2;

    DoubleHash(const string& s) {
        n = s.size();

        h1.assign(n + 1, 0);
        h2.assign(n + 1, 0);
        p1.assign(n + 1, 1);
        p2.assign(n + 1, 1);

        for (int i = 0; i < n; ++i) {
            long long x = (unsigned char)s[i] + 1;

            h1[i + 1] = (h1[i] * BASE + x) % MOD1;
            h2[i + 1] = (h2[i] * BASE + x) % MOD2;

            p1[i + 1] = p1[i] * BASE % MOD1;
            p2[i + 1] = p2[i] * BASE % MOD2;
        }
    }

    // Hash substring s[l..r], 0-based.
    pair<long long,long long> get(int l, int r) const {
        int len = r - l + 1;

        long long x1 = (h1[r + 1] - h1[l] * p1[len]) % MOD1;
        long long x2 = (h2[r + 1] - h2[l] * p2[len]) % MOD2;

        if (x1 < 0) x1 += MOD1;
        if (x2 < 0) x2 += MOD2;

        return {x1, x2};
    }
};
```

**Usage**
```cpp
DoubleHash hs(s);
bool equal = hs.get(l1, r1) == hs.get(l2, r2);
```

---

# 5. Quy hoạch động (DP)

## 5.1 LIS - Longest Increasing Subsequence

**Time:** `O(N log N)`  
**Space:** `O(N)`  
**Output:** độ dài LIS tăng nghiêm ngặt.

```cpp
int LIS_length(const vector<int>& a) {
    vector<int> tail;
    // tail[len-1] = giá trị kết thúc nhỏ nhất của LIS có độ dài len.

    for (int x : a) {
        auto it = lower_bound(tail.begin(), tail.end(), x);

        if (it == tail.end())
            tail.push_back(x);
        else
            *it = x;
    }

    return tail.size();
}
```

**Usage**
```cpp
cout << LIS_length(a);
```

> Nếu cần non-decreasing subsequence, đổi `lower_bound` thành `upper_bound`.

## 5.2 LCS - Longest Common Subsequence

**Time:** `O(NM)`  
**Space:** `O(M)`

```cpp
int LCS_length(const string& a, const string& b) {
    int n = a.size(), m = b.size();

    vector<int> prev(m + 1, 0), cur(m + 1, 0);

    for (int i = 1; i <= n; ++i) {
        fill(cur.begin(), cur.end(), 0);

        for (int j = 1; j <= m; ++j) {
            if (a[i - 1] == b[j - 1])
                cur[j] = prev[j - 1] + 1;
            else
                cur[j] = max(prev[j], cur[j - 1]);
        }

        swap(prev, cur);
    }

    return prev[m];
}
```

**Usage**
```cpp
cout << LCS_length(a, b);
```

## 5.3 0/1 Knapsack

**Time:** `O(NW)`  
**Space:** `O(W)`  
**Input:** `weight[i]`, `value[i]`, capacity `W`.  
**Output:** giá trị lớn nhất với tổng weight `<= W`.

```cpp
long long knapsack01(
    const vector<int>& weight,
    const vector<long long>& value,
    int W
) {
    vector<long long> dp(W + 1, 0);

    for (int i = 0; i < (int)weight.size(); ++i) {
        // KEY: duyệt giảm để mỗi item chỉ dùng 1 lần.
        for (int w = W; w >= weight[i]; --w) {
            dp[w] = max(
                dp[w],
                dp[w - weight[i]] + value[i]
            );
        }
    }

    return *max_element(dp.begin(), dp.end());
}
```

**Usage**
```cpp
ll best = knapsack01(weight, value, W);
```

## 5.4 DP on Tree - Maximum Independent Set

**Time:** `O(N)`  
**Space:** `O(N)`  
**Ý nghĩa:** chọn tập đỉnh không có hai đỉnh kề nhau, tối đa tổng weight.

```cpp
struct TreeIndependentSet {
    int n;
    vector<vector<int>> g;
    vector<long long> w;
    vector<array<long long,2>> dp;

    TreeIndependentSet(int n)
        : n(n), g(n), w(n), dp(n) {}

    void addEdge(int u, int v) {
        g[u].push_back(v);
        g[v].push_back(u);
    }

    void dfs(int u, int p) {
        dp[u][0] = 0;    // không chọn u
        dp[u][1] = w[u]; // chọn u

        for (int v : g[u]) {
            if (v == p) continue;

            dfs(v, u);

            // Không chọn u -> v chọn hoặc không đều được.
            dp[u][0] += max(dp[v][0], dp[v][1]);

            // Chọn u -> bắt buộc không chọn v.
            dp[u][1] += dp[v][0];
        }
    }

    long long solve(int root = 0) {
        dfs(root, -1);
        return max(dp[root][0], dp[root][1]);
    }
};
```

**Usage**
```cpp
TreeIndependentSet td(n); td.w = weight;
td.addEdge(u, v); cout << td.solve(0);
```

## 5.5 DP Bitmask - Traveling Salesman

**Time:** `O(2^N * N^2)`  
**Space:** `O(2^N * N)`  
**Phù hợp:** `N` khoảng `<= 20`.

```cpp
long long tsp(const vector<vector<long long>>& cost) {
    int n = cost.size();
    int FULL = 1 << n;

    // dp[mask][u] = min cost bắt đầu từ 0,
    // thăm đúng các đỉnh trong mask và đang đứng tại u.
    vector<vector<long long>> dp(
        FULL,
        vector<long long>(n, INF64)
    );

    dp[1][0] = 0; // mask chỉ có đỉnh 0

    for (int mask = 0; mask < FULL; ++mask) {
        for (int u = 0; u < n; ++u) {
            if (!(mask >> u & 1)) continue;
            if (dp[mask][u] == INF64) continue;

            for (int v = 0; v < n; ++v) {
                if (mask >> v & 1) continue;

                int nmask = mask | (1 << v);

                dp[nmask][v] = min(
                    dp[nmask][v],
                    dp[mask][u] + cost[u][v]
                );
            }
        }
    }

    long long ans = INF64;

    for (int u = 0; u < n; ++u)
        ans = min(ans, dp[FULL - 1][u] + cost[u][0]);

    return ans;
}
```

**Usage**
```cpp
cout << tsp(cost);
```

## 5.6 Digit DP

**Time:** `O(numDigits * targetSum * 10)` cho ví dụ này  
**Space:** `O(numDigits * targetSum)`  
**Ví dụ:** đếm số `x` trong `[0, X]` có tổng chữ số bằng `targetSum`.

```cpp
struct DigitDP {
    vector<int> digit;
    long long memo[20][200];
    bool seen[20][200];

    long long dfs(int pos, int sum, bool tight) {
        if (sum < 0) return 0;

        if (pos == (int)digit.size())
            return sum == 0;

        // Chỉ memo khi tight = false vì suffix khi đó độc lập với X.
        if (!tight && seen[pos][sum])
            return memo[pos][sum];

        int limit = tight ? digit[pos] : 9;
        long long ans = 0;

        for (int d = 0; d <= limit; ++d) {
            ans += dfs(
                pos + 1,
                sum - d,
                tight && (d == limit)
            );
        }

        if (!tight) {
            seen[pos][sum] = true;
            memo[pos][sum] = ans;
        }

        return ans;
    }

    long long countUpTo(long long X, int targetSum) {
        if (X < 0) return 0;

        string s = to_string(X);
        digit.clear();

        for (char ch : s)
            digit.push_back(ch - '0');

        memset(seen, 0, sizeof(seen));
        return dfs(0, targetSum, true);
    }

    long long countRange(long long L, long long R, int targetSum) {
        return countUpTo(R, targetSum)
             - countUpTo(L - 1, targetSum);
    }
};
```

**Usage**
```cpp
DigitDP dd;
cout << dd.countRange(L, R, targetSum);
```

**Key khi sửa state**
```cpp
// Thường state sẽ là:
// dfs(pos, state..., tight, started)
//
// tight   : prefix hiện tại còn bằng prefix của X hay không.
// started : đã gặp chữ số khác 0 hay chưa, nếu leading zero quan trọng.
```

## 5.7 SOS DP - Sum Over Subsets

**Time:** `O(N * 2^N)`  
**Space:** `O(2^N)`  
**Output:** sau transform, `f[mask] = sum(original[sub])` với mọi `sub ⊆ mask`.

```cpp
void sos_dp(vector<long long>& f, int nBits) {
    int N = 1 << nBits;

    for (int bit = 0; bit < nBits; ++bit) {
        for (int mask = 0; mask < N; ++mask) {
            if (mask >> bit & 1) {
                f[mask] += f[mask ^ (1 << bit)];
            }
        }
    }
}
```

**Usage**
```cpp
vector<ll> f(1 << n);
sos_dp(f, n);
```

## 5.8 Divide and Conquer DP Optimization

**Một layer:** thường `O(N log N)` lần gọi `cost` thay vì `O(N^2)`  
**Tổng K layer:** thường `O(KN log N)`  
**Space:** `O(N)` với rolling array.

**Điều kiện quan trọng**
```text
dp[k][mid] = min_{i <= mid} (prev[i-1] + cost(i, mid))
và vị trí tối ưu opt[k][mid] phải không giảm theo mid.
```

```cpp
struct DivideConquerDP {
    int n;
    vector<long long> prev, cur;

    // Thay hàm này bằng cost của bài.
    function<long long(int,int)> cost;

    DivideConquerDP(
        int n,
        function<long long(int,int)> cost
    ) : n(n), prev(n + 1, INF64), cur(n + 1, INF64), cost(cost) {}

    // Tính cur[mid] cho mid trong [L,R].
    // optL..optR là vùng candidate i.
    void compute(int L, int R, int optL, int optR) {
        if (L > R) return;

        int mid = (L + R) / 2;

        pair<long long,int> best = {INF64, -1};

        int upper = min(mid, optR);

        for (int i = optL; i <= upper; ++i) {
            if (prev[i - 1] == INF64) continue;

            long long cand = prev[i - 1] + cost(i, mid);

            if (cand < best.first)
                best = {cand, i};
        }

        cur[mid] = best.first;
        int opt = best.second;

        compute(L, mid - 1, optL, opt);
        compute(mid + 1, R, opt, optR);
    }

    // Ví dụ chia 1..n thành groups nhóm.
    long long solve(int groups) {
        // Base: 0 phần tử dùng 0 nhóm.
        fill(prev.begin(), prev.end(), INF64);
        prev[0] = 0;

        for (int k = 1; k <= groups; ++k) {
            fill(cur.begin(), cur.end(), INF64);

            // Ít nhất k phần tử nếu mỗi group không rỗng.
            compute(k, n, k, n);

            swap(prev, cur);
        }

        return prev[n];
    }
};
```

**Usage**
```cpp
DivideConquerDP solver(n, [&](int l, int r){ return cost(l, r); });
ll ans = solver.solve(K);
```

## 5.9 Convex Hull Trick - Dynamic Line Container

**Insert:** amortized `O(log N)`  
**Query:** `O(log N)`  
**Space:** `O(N)`  
**Output:** maximum của `m*x + b`. Muốn minimum thì đổi dấu `m,b` khi add và đổi dấu kết quả.

```cpp
// Dynamic CHT / LineContainer, hỗ trợ slope thêm theo thứ tự bất kỳ.
// Dùng integer x, y.
struct Line {
    mutable long long m, b, p;

    bool operator<(const Line& o) const {
        return m < o.m;
    }

    bool operator<(long long x) const {
        return p < x;
    }
};

struct LineContainer : multiset<Line, less<>> {
    static const long long INF = LLONG_MAX;

    // floor(a / b), kể cả khi âm.
    long long divFloor(long long a, long long b) {
        long long q = a / b;
        long long r = a % b;

        if (r != 0 && ((r > 0) != (b > 0)))
            --q;

        return q;
    }

    // Tính giao điểm cuối cùng mà line x còn tốt hơn line y.
    bool intersect(iterator x, iterator y) {
        if (y == end()) {
            x->p = INF;
            return false;
        }

        if (x->m == y->m)
            x->p = (x->b > y->b ? INF : -INF);
        else
            x->p = divFloor(y->b - x->b, x->m - y->m);

        return x->p >= y->p;
    }

    void add(long long m, long long b) {
        auto z = insert({m, b, 0});
        auto y = z++;
        auto x = y;

        while (intersect(y, z))
            z = erase(z);

        if (x != begin() && intersect(--x, y))
            intersect(x, y = erase(y));

        while ((y = x) != begin()
               && (--x)->p >= y->p)
            intersect(x, erase(y));
    }

    long long query(long long x) {
        assert(!empty());
        auto l = *lower_bound(x);
        return l.m * x + l.b;
    }
};
```

**Usage**
```cpp
LineContainer cht;
cht.add(m, b); ll best = cht.query(x); // maximum
```

## 5.10 Knuth Optimization

**Time:** `O(N^2)` thay vì `O(N^3)`  
**Space:** `O(N^2)`

**Dạng DP**
```text
dp[l][r] = min_{l <= k < r}
           dp[l][k] + dp[k+1][r] + cost(l,r)
```

**Điều kiện**
```text
opt[l][r-1] <= opt[l][r] <= opt[l+1][r]
và cost thỏa các điều kiện quadrangle/monotonicity tương ứng.
```

```cpp
long long knuth_optimization(
    int n,
    function<long long(int,int)> cost
) {
    vector<vector<long long>> dp(
        n,
        vector<long long>(n, 0)
    );

    vector<vector<int>> opt(
        n,
        vector<int>(n, 0)
    );

    for (int i = 0; i < n; ++i)
        opt[i][i] = i;

    for (int len = 2; len <= n; ++len) {
        for (int l = 0; l + len - 1 < n; ++l) {
            int r = l + len - 1;

            dp[l][r] = INF64;

            int from = opt[l][r - 1];
            int to = min(r - 1, opt[l + 1][r]);

            for (int k = from; k <= to; ++k) {
                long long cand =
                    dp[l][k] +
                    dp[k + 1][r] +
                    cost(l, r);

                if (cand < dp[l][r]) {
                    dp[l][r] = cand;
                    opt[l][r] = k;
                }
            }
        }
    }

    return dp[0][n - 1];
}
```

**Usage**
```cpp
ll ans = knuth_optimization(n, [&](int l, int r){ return cost(l, r); });
```

## 5.11 Alien Trick / WQS Binary Search

**Time:** `O(log C * Tsolve)`  
**Space:** phụ thuộc DP trong `solve(lambda)`.

**Khi dùng**
```text
Cần tối ưu với "đúng K lần/chọn K nhóm", nhưng bài bỏ constraint K thì DP dễ hơn.
Ta cộng penalty lambda cho mỗi nhóm, sau đó binary search lambda.
Số nhóm tối ưu phải đơn điệu theo lambda.
```

Template dưới đây minh họa partition:
```text
dp[i] = min_{0 <= j < i}
        dp[j] + cost(j+1, i) + lambda
```

```cpp
struct AlienTrick {
    int n;

    // cost(l,r): cost của một group [l,r], 1-indexed.
    function<long long(int,int)> cost;

    AlienTrick(int n, function<long long(int,int)> cost)
        : n(n), cost(cost) {}

    struct State {
        long long val; // cost đã cộng penalty
        int groups;    // số group dùng

        // Min val; nếu hòa, ưu tiên ít group hơn để giữ monotonic.
        bool operator<(const State& other) const {
            if (val != other.val) return val < other.val;
            return groups < other.groups;
        }
    };

    State solvePenalty(long long lambda) {
        vector<State> dp(
            n + 1,
            State{INF64, INT_MAX}
        );

        dp[0] = {0, 0};

        for (int i = 1; i <= n; ++i) {
            for (int j = 0; j < i; ++j) {
                if (dp[j].val == INF64) continue;

                State cand{
                    dp[j].val + cost(j + 1, i) + lambda,
                    dp[j].groups + 1
                };

                if (cand < dp[i])
                    dp[i] = cand;
            }
        }

        return dp[n];
    }

    // Tìm min original cost với đúng K group.
    // [loPenalty, hiPenalty] phải bao vùng đáp án lambda.
    long long solveExactK(
        int K,
        long long loPenalty,
        long long hiPenalty
    ) {
        long long lo = loPenalty, hi = hiPenalty;

        // lambda tăng -> dùng ít group hơn.
        while (lo < hi) {
            long long mid = lo + (hi - lo) / 2;
            State cur = solvePenalty(mid);

            if (cur.groups <= K)
                hi = mid;
            else
                lo = mid + 1;
        }

        State res = solvePenalty(lo);

        // WQS dual recovery.
        return res.val - lo * K;
    }
};
```

**Usage**
```cpp
AlienTrick at(n, [&](int l, int r){ return cost(l, r); });
ll ans = at.solveExactK(K, -1000000000000LL, 1000000000000LL); // chỉnh range theo đề
```

> **KEY:** Alien Trick không phải optimization dùng được tự động cho mọi DP. Công thức phục hồi `res.val - lambda*K` cần bài có cấu trúc WQS/convex phù hợp.

---

# 6. Toán học & Số học

## 6.1 Sieve of Eratosthenes

**Time:** `O(N log log N)`  
**Space:** `O(N)`

```cpp
vector<int> sieve(int n) {
    vector<char> isPrime(n + 1, true);
    vector<int> primes;

    if (n >= 0) isPrime[0] = false;
    if (n >= 1) isPrime[1] = false;

    for (int i = 2; i <= n; ++i) {
        if (!isPrime[i]) continue;

        primes.push_back(i);

        if (1LL * i * i <= n) {
            for (long long j = 1LL * i * i; j <= n; j += i)
                isPrime[j] = false;
        }
    }

    return primes;
}
```

**Usage**
```cpp
auto primes = sieve(N);
```

## 6.2 Extended GCD

**Time:** `O(log min(a,b))`  
**Space:** `O(log min(a,b))` recursion

```cpp
// Trả gcd(a,b), đồng thời tìm x,y:
// a*x + b*y = gcd(a,b).
long long extgcd(
    long long a,
    long long b,
    long long& x,
    long long& y
) {
    if (b == 0) {
        x = (a >= 0 ? 1 : -1);
        y = 0;
        return llabs(a);
    }

    long long x1, y1;
    long long g = extgcd(b, a % b, x1, y1);

    x = y1;
    y = x1 - (a / b) * y1;

    return g;
}
```

**Usage**
```cpp
ll x, y;
ll g = extgcd(a, b, x, y);
```

## 6.3 Modular Inverse - Extended GCD

**Time:** `O(log MOD)`  
**Space:** `O(log MOD)`  
**Điều kiện:** inverse tồn tại khi `gcd(a, mod) = 1`.

```cpp
long long mod_inverse(long long a, long long mod) {
    long long x, y;
    long long g = extgcd(a, mod, x, y);

    if (g != 1)
        return -1; // không tồn tại inverse

    x %= mod;
    if (x < 0) x += mod;

    return x;
}
```

**Usage**
```cpp
ll inv = mod_inverse(a, MOD);
```

## 6.4 Euler's Totient Function

**Time:** `O(sqrt N)` cho một `n`  
**Space:** `O(1)`  
**Output:** `phi(n)` = số integer `1 <= x <= n` và `gcd(x,n)=1`.

```cpp
long long phi(long long n) {
    long long result = n;

    for (long long p = 2; p * p <= n; ++p) {
        if (n % p != 0) continue;

        while (n % p == 0)
            n /= p;

        result -= result / p;
    }

    if (n > 1)
        result -= result / n;

    return result;
}
```

**Usage**
```cpp
cout << phi(n);
```

## 6.5 Fermat's Little Theorem + Fast Power

**Time:** `O(log exponent)`  
**Space:** `O(1)`  
**Điều kiện inverse Fermat:** `MOD` là số nguyên tố và `a % MOD != 0`.

```cpp
long long mod_pow(long long a, long long e, long long mod) {
    long long res = 1 % mod;
    a %= mod;

    while (e > 0) {
        if (e & 1)
            res = (__int128)res * a % mod;

        a = (__int128)a * a % mod;
        e >>= 1;
    }

    return res;
}

long long inverse_fermat(long long a, long long primeMod) {
    return mod_pow(a, primeMod - 2, primeMod);
}
```

**Usage**
```cpp
ll inv = inverse_fermat(a, MOD); // MOD prime
```

## 6.6 Combinatorics - nCr modulo Prime

**Precompute:** `O(N)`  
**Query:** `O(1)`  
**Space:** `O(N)`  
**Điều kiện:** `MOD` prime và `N < MOD`.

```cpp
struct Combinatorics {
    long long MOD;
    vector<long long> fact, invFact;

    Combinatorics(int N, long long MOD) : MOD(MOD) {
        fact.resize(N + 1);
        invFact.resize(N + 1);

        fact[0] = 1;

        for (int i = 1; i <= N; ++i)
            fact[i] = fact[i - 1] * i % MOD;

        invFact[N] = mod_pow(fact[N], MOD - 2, MOD);

        for (int i = N; i >= 1; --i)
            invFact[i - 1] = invFact[i] * i % MOD;
    }

    long long C(int n, int r) const {
        if (r < 0 || r > n) return 0;

        return fact[n]
             * invFact[r] % MOD
             * invFact[n - r] % MOD;
    }
};
```

**Usage**
```cpp
Combinatorics comb(MAXN, MOD);
cout << comb.C(n, r);
```

## 6.7 Matrix Exponentiation

**Time:** `O(K^3 log exponent)` với matrix `K x K`  
**Space:** `O(K^2)`

```cpp
struct Matrix {
    int n;
    long long MOD;
    vector<vector<long long>> a;

    Matrix(int n, long long MOD, bool identity = false)
        : n(n), MOD(MOD), a(n, vector<long long>(n, 0)) {

        if (identity)
            for (int i = 0; i < n; ++i)
                a[i][i] = 1;
    }

    Matrix operator*(const Matrix& other) const {
        Matrix res(n, MOD);

        for (int i = 0; i < n; ++i) {
            for (int k = 0; k < n; ++k) {
                if (a[i][k] == 0) continue;

                for (int j = 0; j < n; ++j) {
                    res.a[i][j] = (
                        res.a[i][j] +
                        (__int128)a[i][k] * other.a[k][j]
                    ) % MOD;
                }
            }
        }

        return res;
    }
};

Matrix matrix_pow(Matrix base, long long exp) {
    Matrix res(base.n, base.MOD, true);

    while (exp > 0) {
        if (exp & 1)
            res = res * base;

        base = base * base;
        exp >>= 1;
    }

    return res;
}
```

**Usage**
```cpp
Matrix A(k, MOD);
Matrix B = matrix_pow(A, exponent);
```

## 6.8 FFT - Polynomial Multiplication

**Time:** `O(N log N)`  
**Space:** `O(N)`  
**Lưu ý:** dùng floating point; hệ số rất lớn có thể cần split coefficient hoặc NTT.

```cpp
using cd = complex<double>;
const double PI = acos(-1.0);

void fft(vector<cd>& a, bool invert) {
    int n = a.size();

    // Bit-reversal permutation.
    for (int i = 1, j = 0; i < n; ++i) {
        int bit = n >> 1;

        for (; j & bit; bit >>= 1)
            j ^= bit;

        j ^= bit;

        if (i < j)
            swap(a[i], a[j]);
    }

    for (int len = 2; len <= n; len <<= 1) {
        double angle = 2 * PI / len * (invert ? -1 : 1);
        cd wlen(cos(angle), sin(angle));

        for (int i = 0; i < n; i += len) {
            cd w(1);

            for (int j = 0; j < len / 2; ++j) {
                cd u = a[i + j];
                cd v = a[i + j + len / 2] * w;

                a[i + j] = u + v;
                a[i + j + len / 2] = u - v;

                w *= wlen;
            }
        }
    }

    if (invert) {
        for (cd& x : a)
            x /= n;
    }
}

vector<long long> multiply_fft(
    const vector<long long>& A,
    const vector<long long>& B
) {
    vector<cd> fa(A.begin(), A.end());
    vector<cd> fb(B.begin(), B.end());

    int n = 1;

    while (n < (int)A.size() + (int)B.size())
        n <<= 1;

    fa.resize(n);
    fb.resize(n);

    fft(fa, false);
    fft(fb, false);

    for (int i = 0; i < n; ++i)
        fa[i] *= fb[i];

    fft(fa, true);

    vector<long long> res(A.size() + B.size() - 1);

    for (int i = 0; i < (int)res.size(); ++i)
        res[i] = llround(fa[i].real());

    return res;
}
```

**Usage**
```cpp
auto C = multiply_fft(A, B);
```

## 6.9 NTT

**Time:** `O(N log N)`  
**Space:** `O(N)`  
**Modulus:** `998244353 = 119 * 2^23 + 1`  
**Primitive root:** `3`.

```cpp
const int NTT_MOD = 998244353;
const int NTT_ROOT = 3;

int ntt_pow(int a, int e) {
    long long res = 1;

    while (e > 0) {
        if (e & 1)
            res = res * a % NTT_MOD;

        a = (long long)a * a % NTT_MOD;
        e >>= 1;
    }

    return res;
}

void ntt(vector<int>& a, bool invert) {
    int n = a.size();

    for (int i = 1, j = 0; i < n; ++i) {
        int bit = n >> 1;

        for (; j & bit; bit >>= 1)
            j ^= bit;

        j ^= bit;

        if (i < j)
            swap(a[i], a[j]);
    }

    for (int len = 2; len <= n; len <<= 1) {
        int wlen = ntt_pow(
            NTT_ROOT,
            (NTT_MOD - 1) / len
        );

        if (invert)
            wlen = ntt_pow(wlen, NTT_MOD - 2);

        for (int i = 0; i < n; i += len) {
            long long w = 1;

            for (int j = 0; j < len / 2; ++j) {
                int u = a[i + j];
                int v = (int)(a[i + j + len / 2] * w % NTT_MOD);

                a[i + j] = u + v;
                if (a[i + j] >= NTT_MOD)
                    a[i + j] -= NTT_MOD;

                a[i + j + len / 2] = u - v;
                if (a[i + j + len / 2] < 0)
                    a[i + j + len / 2] += NTT_MOD;

                w = w * wlen % NTT_MOD;
            }
        }
    }

    if (invert) {
        int invN = ntt_pow(n, NTT_MOD - 2);

        for (int& x : a)
            x = (long long)x * invN % NTT_MOD;
    }
}

vector<int> multiply_ntt(vector<int> A, vector<int> B) {
    int need = A.size() + B.size() - 1;
    int n = 1;

    while (n < need)
        n <<= 1;

    A.resize(n);
    B.resize(n);

    ntt(A, false);
    ntt(B, false);

    for (int i = 0; i < n; ++i)
        A[i] = (long long)A[i] * B[i] % NTT_MOD;

    ntt(A, true);
    A.resize(need);

    return A;
}
```

**Usage**
```cpp
auto C = multiply_ntt(A, B);
```

---

# 7. Hình học tính toán

## 7.1 Convex Hull - Monotonic Chain

**Time:** `O(N log N)`  
**Space:** `O(N)`  
**Output:** các đỉnh hull theo thứ tự ngược/thuận chiều kim đồng hồ, không lặp điểm đầu.

```cpp
struct Point {
    long long x, y;

    bool operator<(const Point& other) const {
        if (x != other.x) return x < other.x;
        return y < other.y;
    }

    bool operator==(const Point& other) const {
        return x == other.x && y == other.y;
    }
};

// cross(OA, OB).
__int128 cross(const Point& O, const Point& A, const Point& B) {
    return (__int128)(A.x - O.x) * (B.y - O.y)
         - (__int128)(A.y - O.y) * (B.x - O.x);
}

vector<Point> convex_hull(vector<Point> p) {
    sort(p.begin(), p.end());
    p.erase(unique(p.begin(), p.end()), p.end());

    int n = p.size();

    if (n <= 1)
        return p;

    vector<Point> lower, upper;

    for (const Point& pt : p) {
        // <= 0: bỏ cả điểm collinear nằm giữa, chỉ giữ extreme point.
        while (lower.size() >= 2 &&
               cross(lower[lower.size() - 2], lower.back(), pt) <= 0) {
            lower.pop_back();
        }

        lower.push_back(pt);
    }

    for (int i = n - 1; i >= 0; --i) {
        const Point& pt = p[i];

        while (upper.size() >= 2 &&
               cross(upper[upper.size() - 2], upper.back(), pt) <= 0) {
            upper.pop_back();
        }

        upper.push_back(pt);
    }

    lower.pop_back();
    upper.pop_back();

    lower.insert(lower.end(), upper.begin(), upper.end());
    return lower;
}
```

**Usage**
```cpp
auto hull = convex_hull(points);
```

> Nếu muốn **giữ tất cả điểm collinear trên biên**, cần đổi điều kiện pop và xử lý trường hợp toàn bộ điểm thẳng hàng.

## 7.2 Sweep Line - Đếm giao điểm đoạn ngang/dọc

**Time:** `O(N log N)`  
**Space:** `O(N)`  
**Bài mẫu tổng quát:** đếm giao điểm giữa horizontal segments và vertical segments, kể cả giao tại endpoint.

```cpp
struct HorizontalSegment {
    long long x1, x2, y;
};

struct VerticalSegment {
    long long x, y1, y2;
};

struct SweepEvent {
    long long x;
    int type;
    // type:
    // 0 = ADD horizontal
    // 1 = QUERY vertical
    // 2 = REMOVE horizontal
    //
    // KEY: cùng x phải ADD -> QUERY -> REMOVE
    // để endpoint intersection được tính.

    long long y1, y2;
};

long long count_axis_aligned_intersections(
    vector<HorizontalSegment> H,
    vector<VerticalSegment> V
) {
    vector<SweepEvent> events;
    vector<long long> ys;

    for (auto& h : H) {
        if (h.x1 > h.x2) swap(h.x1, h.x2);

        events.push_back({h.x1, 0, h.y, h.y});
        events.push_back({h.x2, 2, h.y, h.y});
        ys.push_back(h.y);
    }

    for (auto& v : V) {
        if (v.y1 > v.y2) swap(v.y1, v.y2);

        events.push_back({v.x, 1, v.y1, v.y2});
        ys.push_back(v.y1);
        ys.push_back(v.y2);
    }

    sort(ys.begin(), ys.end());
    ys.erase(unique(ys.begin(), ys.end()), ys.end());

    sort(events.begin(), events.end(),
         [](const SweepEvent& a, const SweepEvent& b) {
             if (a.x != b.x) return a.x < b.x;
             return a.type < b.type;
         });

    Fenwick fw(ys.size());
    long long ans = 0;

    auto indexOf = [&](long long y) {
        return (int)(
            lower_bound(ys.begin(), ys.end(), y) - ys.begin()
        );
    };

    for (auto e : events) {
        if (e.type == 0) {
            // Horizontal bắt đầu active.
            fw.add(indexOf(e.y1), +1);
        }
        else if (e.type == 2) {
            // Horizontal hết active.
            fw.add(indexOf(e.y1), -1);
        }
        else {
            // Đếm active horizontal có y trong [y1,y2].
            int l = lower_bound(
                ys.begin(), ys.end(), e.y1
            ) - ys.begin();

            int r = upper_bound(
                ys.begin(), ys.end(), e.y2
            ) - ys.begin() - 1;

            if (l <= r)
                ans += fw.sumRange(l, r);
        }
    }

    return ans;
}
```

**Usage**
```cpp
ll intersections = count_axis_aligned_intersections(H, V);
```

---


# 8. Số nguyên lớn (Big Integer bằng `string`)

## 8.1 Cộng / Trừ / Nhân / Chia / Modulo số nguyên lớn

**Time Complexity**
- Cộng / trừ hai số có `n, m` chữ số: `O(max(n,m))`.
- Nhân kiểu schoolbook: `O(n*m)`.
- Chia Big Integer bằng Big Integer bằng long division: xấp xỉ `O(n*m)`; mỗi chữ số thương chỉ thử `0..9`.
- Lấy `% mod` với `mod` là `long long`: `O(n)`.

**Space Complexity**
- Cộng / trừ: `O(max(n,m))`.
- Nhân / chia: `O(n+m)` ngoài chuỗi kết quả.

**Quy ước quan trọng**
- Hỗ trợ số có dấu, ví dụ `"-12345678901234567890"`.
- `divide(A,B)` và `remainder(A,B)` có semantics giống C++: thương **truncate về 0**, remainder cùng dấu với `A`.
- `modPositive(A,M)` là modulo toán học, luôn trả kết quả trong `[0, |M|-1]`.
- Với phép **chia dưới modulo**, không được làm `(A / B) % MOD`. Phải tính `A * B^{-1} mod MOD`, và nghịch đảo chỉ tồn tại khi `gcd(B, MOD)=1`.

```cpp

// ============================================================
// 8.1 Big Integer bằng string: +, -, *, /, %, modulo
// ============================================================
// Không dùng boost::multiprecision; phù hợp khi đề bắt tự xử lý số rất lớn.
//
// Với A có n chữ số, B có m chữ số:
// - add/sub: O(max(n,m)) time, O(max(n,m)) space.
// - multiply: O(n*m) time, O(n+m) space (schoolbook multiplication).
// - divide: O(n*m) time về thực tế với mỗi chữ số quotient thử 0..9
//           (binary search 0..9 chỉ là hằng số nhỏ), O(n+m) space.
// - mod với long long: O(n) time, O(1) auxiliary space.
//
// Quy ước:
// - Các hàm add/sub/mul/divide/remainder hỗ trợ dấu '+'/'-'.
// - divide/remainder dùng quy tắc giống C++: thương truncate về 0,
//   remainder cùng dấu với số bị chia.
// - modPositive(a, m) trả modulo toán học trong [0, |m|-1].
namespace BigIntString {

struct Num {
    int sign;      // +1 hoặc -1
    string mag;    // trị tuyệt đối, không có leading zero; "0" nếu bằng 0
};

// Xóa leading zero của số KHÔNG dấu.
inline string stripZeros(string s) {
    size_t p = s.find_first_not_of('0');
    return (p == string::npos ? "0" : s.substr(p));
}

// Chuẩn hóa chuỗi có dấu thành {sign, magnitude}.
inline Num parse(const string& s) {
    if (s.empty()) return {+1, "0"};

    int sign = +1;
    size_t pos = 0;

    if (s[0] == '+' || s[0] == '-') {
        sign = (s[0] == '-' ? -1 : +1);
        pos = 1;
    }

    string mag = stripZeros(s.substr(pos));
    if (mag == "0") sign = +1; // tránh biểu diễn "-0"

    return {sign, mag};
}

// Ghép sign + magnitude về string chuẩn.
inline string format(int sign, string mag) {
    mag = stripZeros(mag);
    if (mag == "0") return "0";
    return (sign < 0 ? "-" + mag : mag);
}

// So sánh |a| và |b|, a/b đều KHÔNG dấu và đã/hoặc chưa chuẩn hóa.
// Return: -1 nếu |a|<|b|, 0 nếu bằng, +1 nếu lớn hơn.
inline int cmpAbs(string a, string b) {
    a = stripZeros(a);
    b = stripZeros(b);

    if (a.size() != b.size())
        return (a.size() < b.size() ? -1 : +1);
    if (a == b) return 0;
    return (a < b ? -1 : +1);
}

// |a| + |b|, a/b KHÔNG dấu.
inline string addAbs(string a, string b) {
    reverse(a.begin(), a.end());
    reverse(b.begin(), b.end());

    string res;
    int carry = 0;
    int n = max(a.size(), b.size());

    for (int i = 0; i < n || carry; ++i) {
        int x = (i < (int)a.size() ? a[i] - '0' : 0);
        int y = (i < (int)b.size() ? b[i] - '0' : 0);
        int sum = x + y + carry;

        res.push_back(char('0' + sum % 10));
        carry = sum / 10;
    }

    reverse(res.begin(), res.end());
    return stripZeros(res);
}

// |a| - |b|, YÊU CẦU |a| >= |b|, a/b KHÔNG dấu.
inline string subAbs(string a, string b) {
    reverse(a.begin(), a.end());
    reverse(b.begin(), b.end());

    string res;
    int borrow = 0;

    for (int i = 0; i < (int)a.size(); ++i) {
        int x = (a[i] - '0') - borrow;
        int y = (i < (int)b.size() ? b[i] - '0' : 0);

        if (x < y) {
            x += 10;
            borrow = 1;
        } else {
            borrow = 0;
        }

        res.push_back(char('0' + (x - y)));
    }

    while (res.size() > 1 && res.back() == '0') res.pop_back();
    reverse(res.begin(), res.end());
    return stripZeros(res);
}

// Cộng 2 số nguyên lớn có dấu.
inline string add(const string& A, const string& B) {
    Num a = parse(A), b = parse(B);

    if (a.sign == b.sign)
        return format(a.sign, addAbs(a.mag, b.mag));

    int cmp = cmpAbs(a.mag, b.mag);
    if (cmp == 0) return "0";
    if (cmp > 0) return format(a.sign, subAbs(a.mag, b.mag));
    return format(b.sign, subAbs(b.mag, a.mag));
}

// Đổi dấu số nguyên lớn.
inline string negate(const string& A) {
    Num a = parse(A);
    return format(-a.sign, a.mag);
}

// A - B.
inline string sub(const string& A, const string& B) {
    return add(A, negate(B));
}

// Nhân magnitude a với 1 chữ số digit trong [0,9].
// KEY: dùng trong long division.
inline string mulAbsDigit(const string& a, int digit) {
    if (digit == 0 || stripZeros(a) == "0") return "0";

    string res;
    int carry = 0;

    for (int i = (int)a.size() - 1; i >= 0; --i) {
        int cur = (a[i] - '0') * digit + carry;
        res.push_back(char('0' + cur % 10));
        carry = cur / 10;
    }

    while (carry) {
        res.push_back(char('0' + carry % 10));
        carry /= 10;
    }

    reverse(res.begin(), res.end());
    return stripZeros(res);
}

// Nhân 2 số nguyên lớn bằng schoolbook multiplication.
inline string mul(const string& A, const string& B) {
    Num a = parse(A), b = parse(B);
    if (a.mag == "0" || b.mag == "0") return "0";

    int n = a.mag.size(), m = b.mag.size();
    vector<int> d(n + m, 0); // d[i] giữ digit/carry trung gian

    for (int i = n - 1; i >= 0; --i) {
        for (int j = m - 1; j >= 0; --j) {
            d[i + j + 1] += (a.mag[i] - '0') * (b.mag[j] - '0');
        }
    }

    // KEY: d[k] có thể > 9, normalize carry từ phải sang trái.
    for (int k = n + m - 1; k > 0; --k) {
        d[k - 1] += d[k] / 10;
        d[k] %= 10;
    }

    string res;
    int i = 0;
    while (i < n + m - 1 && d[i] == 0) ++i;
    for (; i < n + m; ++i) res.push_back(char('0' + d[i]));

    return format(a.sign * b.sign, res);
}

// Chia 2 magnitude dương/0: trả {quotient, remainder}.
// YÊU CẦU b != 0, a/b KHÔNG dấu.
inline pair<string,string> divmodAbs(string a, string b) {
    a = stripZeros(a);
    b = stripZeros(b);
    if (b == "0") throw domain_error("BigIntString: division by zero");

    if (cmpAbs(a, b) < 0) return {"0", a};

    string q;
    string cur = "0"; // phần dư hiện tại khi long division

    for (char digitChar : a) {
        // cur = cur * 10 + digitChar
        if (cur == "0") cur = string(1, digitChar);
        else cur.push_back(digitChar);
        cur = stripZeros(cur);

        // Tìm chữ số quotient lớn nhất x in [0,9] sao cho b*x <= cur.
        int lo = 0, hi = 9, best = 0;
        while (lo <= hi) {
            int mid = (lo + hi) / 2;
            string prod = mulAbsDigit(b, mid);

            if (cmpAbs(prod, cur) <= 0) {
                best = mid;
                lo = mid + 1;
            } else {
                hi = mid - 1;
            }
        }

        q.push_back(char('0' + best));
        if (best != 0)
            cur = subAbs(cur, mulAbsDigit(b, best));
    }

    return {stripZeros(q), stripZeros(cur)};
}

// Chia nguyên có dấu giống C++: quotient truncate về 0.
// Trả {quotient, remainder}; remainder cùng dấu với A.
inline pair<string,string> divmod(const string& A, const string& B) {
    Num a = parse(A), b = parse(B);
    if (b.mag == "0") throw domain_error("BigIntString: division by zero");

    auto [qMag, rMag] = divmodAbs(a.mag, b.mag);
    string q = format(a.sign * b.sign, qMag);
    string r = format(a.sign, rMag);
    return {q, r};
}

// A / B (chia nguyên, truncate về 0).
inline string divide(const string& A, const string& B) {
    return divmod(A, B).first;
}

// A % B theo semantics C++: remainder có thể âm nếu A âm.
inline string remainder(const string& A, const string& B) {
    return divmod(A, B).second;
}

// Modulo toán học: kết quả luôn thuộc [0, |M|-1].
// M có thể là Big Integer dạng string.
inline string modPositive(const string& A, const string& M) {
    Num m = parse(M);
    if (m.mag == "0") throw domain_error("BigIntString: modulo by zero");

    string r = remainder(A, m.mag);
    if (!r.empty() && r[0] == '-') r = add(r, m.mag);
    return stripZeros(r);
}

// -------------------------
// Modulo với mod kiểu long long
// -------------------------

// A % mod, nhưng trả kết quả chuẩn trong [0, mod-1].
// Dùng khi A có hàng nghìn/hàng triệu chữ số nhưng mod vừa long long.
inline long long modLL(const string& A, long long mod) {
    if (mod <= 0) throw invalid_argument("BigIntString: mod must be > 0");

    Num a = parse(A);
    long long r = 0;

    for (char c : a.mag) {
        // __int128 tránh overflow tại r*10 khi mod gần 1e18.
        r = (long long)(((__int128)r * 10 + (c - '0')) % mod);
    }

    if (a.sign < 0 && r != 0) r = mod - r;
    return r;
}

inline long long addMod(const string& A, const string& B, long long mod) {
    long long a = modLL(A, mod), b = modLL(B, mod);
    return (long long)(((__int128)a + b) % mod);
}

inline long long subMod(const string& A, const string& B, long long mod) {
    long long a = modLL(A, mod), b = modLL(B, mod);
    return (long long)((((__int128)a - b) % mod + mod) % mod);
}

inline long long mulMod(const string& A, const string& B, long long mod) {
    long long a = modLL(A, mod), b = modLL(B, mod);
    return (long long)((__int128)a * b % mod);
}

// Extended GCD dùng __int128 để giảm nguy cơ overflow hệ số trung gian.
inline tuple<__int128,__int128,__int128> extGcd128(__int128 a, __int128 b) {
    if (b == 0) return {a, 1, 0};
    auto [g, x1, y1] = extGcd128(b, a % b);
    return {g, y1, x1 - (a / b) * y1};
}

// Nghịch đảo a^{-1} mod m. Chỉ tồn tại khi gcd(a,m)=1.
inline long long invModLL(long long a, long long mod) {
    a %= mod;
    if (a < 0) a += mod;

    auto [g, x, y] = extGcd128(a, mod);
    if (g != 1) throw domain_error("BigIntString: modular inverse does not exist");

    x %= mod;
    if (x < 0) x += mod;
    return (long long)x;
}

// A / B (mod mod) = A * inverse(B) (mod mod).
// KEY: KHÔNG phải chia nguyên rồi mới lấy mod.
// Điều kiện: gcd(B, mod) = 1.
inline long long divMod(const string& A, const string& B, long long mod) {
    long long a = modLL(A, mod);
    long long b = modLL(B, mod);
    long long invB = invModLL(b, mod);
    return (long long)((__int128)a * invB % mod);
}

} // namespace BigIntString
```

**Usage**
```cpp
using namespace BigIntString;

string a = "123456789012345678901234567890";
string b = "98765432109876543210";

cout << add(a, b) << '\n';        // a + b
cout << sub(a, b) << '\n';        // a - b
cout << mul(a, b) << '\n';        // a * b
cout << divide(a, b) << '\n';     // a / b (chia nguyên)
cout << remainder(a, b) << '\n';  // a % b theo semantics C++

const long long MOD = 1'000'000'007LL;
cout << modLL(a, MOD) << '\n';           // a % MOD, không cần convert a sang integer
cout << mulMod(a, b, MOD) << '\n';       // (a*b) % MOD
cout << divMod(a, b, MOD) << '\n';       // a * inverse(b) % MOD, nếu gcd(b,MOD)=1
```

### Mẹo chọn hàm trong phòng thi

| Bài yêu cầu | Hàm nên dùng |
|---|---|
| `A + B` với A/B cực lớn | `add(A,B)` |
| `A - B` | `sub(A,B)` |
| `A * B` | `mul(A,B)` |
| `A / B` chia nguyên | `divide(A,B)` |
| `A % B`, cả A/B đều cực lớn | `remainder(A,B)` hoặc `modPositive(A,B)` |
| `A % 1e9+7` khi A là string | `modLL(A, MOD)` |
| `(A+B) % MOD` | `addMod(A,B,MOD)` |
| `(A-B) % MOD` | `subMod(A,B,MOD)` |
| `(A*B) % MOD` | `mulMod(A,B,MOD)` |
| `(A/B) % MOD` | `divMod(A,B,MOD)` nếu `gcd(B,MOD)=1` |

**KEY:** Nếu đề cho `A` có tới `10^5` hoặc `10^6` chữ số nhưng chỉ cần `A % MOD`, **không bao giờ thực hiện Big Integer division**. Chỉ duyệt từng chữ số bằng `modLL()` là `O(|A|)`.

---

# Checklist dùng template trong contest

1. Kiểm tra **index 0-based hay 1-based** trước khi paste.
2. Kiểm tra kiểu số: tổng/chi phí/coordinate lớn -> dùng `long long`; tích rất lớn -> cân nhắc `__int128`.
3. Dijkstra chỉ dùng khi trọng số không âm.
4. Floyd-Warshall cần kiểm tra `INF` trước khi cộng.
5. Topological Sort: indegree phải tăng ở **đỉnh đích**.
6. Segment Tree lazy: luôn `push()` trước khi đi xuống child.
7. 0/1 Knapsack duyệt capacity **giảm**; unbounded knapsack thường duyệt **tăng**.
8. Digit DP: `tight` mới phải là `tight && (digitChosen == limit)` khi `limit` chính là digit của X trong trạng thái tight.
9. CHT / D&C DP / Knuth / Alien Trick: kiểm tra **điều kiện toán học** trước khi dùng.
10. Euler Path: Hierholzer chỉ tạo đường từ cạnh; vẫn phải kiểm tra degree và connectivity theo đề.
11. Max Flow/MCMF: capacity và cost lớn -> dùng `long long`.
12. Geometry: tích tọa độ có nguy cơ overflow -> dùng `__int128` cho cross product.
13. Big Integer: nếu chỉ cần `A % MOD`, dùng `modLL()` `O(|A|)`; chia modulo phải dùng nghịch đảo, không dùng chia nguyên.
