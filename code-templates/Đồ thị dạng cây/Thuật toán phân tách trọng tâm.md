---
title: "Thuật toán phân tách trọng tâm"
category: "Đồ thị dạng cây"
source: "https://wiki.vnoi.info/algo/graph-theory/centroid-decomposition.md"
source_markdown: ../../Đồ thị dạng cây/Thuật toán phân tách trọng tâm.md
code_blocks: 4
---

# Thuật toán phân tách trọng tâm

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Tìm trọng tâm của cây

```cpp
int n;           // n là số đỉnh của cây ban đầu
int child[N];   // child[u] là số đỉnh thuộc cây con gốc u

void countChild(int u, int parent) {
    child[u] = 1; // cây con gốc u có ít nhất 1 đỉnh là đỉnh u
    for (int v : adj[u]) { // với mọi v kề u
        if (v != parent) { // nếu v là con của u
            countChild(v, u);
            child[u] += child[v];
        }
    }
}

int findCentroid(int u, int parent) {
    for (int v : adj[u]) {
        if (v != parent) {
            if (child[v] > n/2) { // tìm được v thỏa mãn
                return findCentroid(v, u);
            }
        }
    }
    return u; // không có giá trị v nào thỏa mãn, trả về u
}
```

## Template 2 - Cài đặt

```cpp
#include<bits/stdc++.h>

using namespace std;

const int N = 200005;

int n, k, child[N], del[N]; // del[u] để kiểm tra đỉnh u có bị xóa hay chưa
vector<int> adj[N];

void countChild(int u, int parent) {
    child[u] = 1;
    for (int v : adj[u]) if (v != parent && !del[v]) {
        countChild(v, u);
        child[u] += child[v];
    }
}

int centroid(int u, int parent, int n) {
    for (int v : adj[u])
        if (v != parent && child[v] > n/2 && !del[v])
            return centroid(v, u, n);
    return u;
}

void updateAns(int root, int n) {
    //hàm thực hiện bước 2
}

long long solve(int u) {
    countChild(u, 0);

    int n = child[u];
    int root = centroid(u, 0, n); // bước 1

    updateAns(root, n); // bước 2

    ans = 0;
    del[root] = 1;
    for (int v : adj[root]) if (!del[v])
            ans += solve(v); // bước 3

    return ans;
}

int main() {
    cin >> n >> k;
    for (int i = 1; i < n; ++i) {
        int u, v; cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    cout << solve(1);

    return 0;
}
```

## Template 3 - Cài đặt

```cpp
#include <bits/stdc++.h>

#define For(i, a, b) for (int i=a;i<=b;++i)

using namespace std;

const int N = 200005;
const long long base = 35711;
const long long mod  = 1e9 + 7;

int n, Len, maxDep, child[N], valid[N];
char a[N];

vector<pair<int, long long>> b;
long long pw[N];
vector<int> adj[N];
unordered_map<long long, bool> f[N];

void countChild(int u, int p)
{
    child[u] = 1;
    for (int v : adj[u]) if (v != p && valid[v])
    {
        countChild(v, u);
        child[u] += child[v];
    }
}

bool dfs(int u, int p, int h, long long hshdown, long long hshup)
{
    if (h > Len) return false;

    if (p)
        hshdown = (hshdown * base + a[u]) % mod;
    hshup = (hshup + 1LL * a[u] * pw[h - 1]) % mod;

    long long x =  (hshup * pw[Len - h] - hshdown + mod) % mod;
    if (!p) f[h][x] = true;

    if (f[Len - h + 1].find(x) != f[Len - h + 1].end() )
        return true;

    for (int v : adj[u]) if (v != p && valid[v])
    {
        if (!p) b.clear();

        if (dfs(v, u, h + 1, hshdown, hshup))
            return true;

        if (!p)
            for (pair<int, long long> x : b) f[x.first][x.second] = true;
    }

    maxDep = max(maxDep, h);
    b.push_back({h, x});

    return false;
}

bool CD(int u, int n)
{
    countChild(u, 0);

    int flag = 1, half = n / 2;
    while (flag)
    {
        flag = 0;
        for (int v : adj[u])
            if (valid[v] && child[v] < child[u] && child[v] > half)
            {
                u = v;
                flag = 1;
                break;
            }
    }

    countChild(u, 0);

    if (dfs(u, 0, 1, 0, 0)) return true;

    For(i, 1, maxDep) f[i].clear();
    maxDep = 0;

    valid[u] = false;
    for (int v : adj[u]) if (valid[v])
        if (CD(v, child[v])) return true;
    return false;
}

bool check(int len)
{
    Len = len;
    For(i, 1, n) valid[i] = 1, f[i].clear();
    return CD(1, n);
}

void solve()
{
    cin >> n;
    For(i, 1, n) cin >> a[i];
    For(i, 1, n - 1)
    {
        int u, v; cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    pw[0] = 1;
    For(i, 1, n) pw[i] = pw[i - 1] * base % mod;

    int l = 0, r = (n - 1) / 2;
    while (l < r)
    {
        int g = (l + r + 1) / 2;
        if (check(g * 2 + 1)) l = g; else r = g - 1;
    }

    int ans = r * 2 + 1;

    l = 0, r = n / 2;
    while (l < r)
    {
        int g = (l + r + 1) / 2;
        if (check(g * 2)) l = g; else r = g - 1;
    }

    cout << max(ans, r * 2);
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);cout.tie(NULL);

    solve();

    return 0;
}
```

## Template 4 - Cài đặt

```cpp
#include <bits/stdc++.h>

using namespace std;

const int N = 2 * 1e5 + 5;
const int oo = 1e9 + 7;

int n, del[N], par[N], child[N];
vector<int> adj[N];
multiset<int> s[N];
map<int, int> d[N];

int countChild(int u, int p) {
    child[u] = 1;
    for (int v : adj[u]) {
        if (v == p || del[v]) continue;
        child[u] += countChild(v, u);
    }
    return child[u];
}

int centroid(int u, int p, int m) {
    for (int v : adj[u]) {
        if (v == p || del[v]) continue;
        if (child[v] > m / 2)
            return centroid(v, u, m);
    }
    return u;
}

void calcDist(int u, int p, int root) {
    for (int v : adj[u]) {
        if (v == p || del[v]) continue;
        d[v][root] = d[u][root] + 1;
        calcDist(v, u, root);
    }
}

int cd(int u = 1) {
    int m = countChild(u, 0);
    u = centroid(u, 0, m);
    calcDist(u, 0, u);
    del[u] = 1;
    for (int v : adj[u]) {
        if (del[v]) continue;
        int x = cd(v);
        par[x] = u;
    }
    return u;
}

void solve()
{
    int n; cin >> n;
    for (int i = 1; i < n; ++i) {
        int u, v; cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    int root = cd();

    int q; cin >> q;
    vector<int> col(n + 5, 1);
    while (q--) {
        int t, u; cin >> t >> u;
        if (t == 0) {
            int p = u;
            col[u] ^= 1;
            if (col[u]) {
                while (p) {
                    s[p].erase(s[p].lower_bound(d[u][p]));
                    p = par[p];
                }
            }
            else {
                while (p) {
                    s[p].insert(d[u][p]);
                    p = par[p];
                }
            }
        }
        else {
            int ans = oo, p = u;
            while (p) {
                if (s[p].size()) {
                    ans = min(ans, d[u][p] + *s[p].begin());
                }
                p = par[p];
            }
            if (ans >= oo) cout << "-1\n";
            else cout << ans << "\n";
        }
    }
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);cout.tie(NULL);

    solve();

    return 0;
}
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/algo/graph-theory/centroid-decomposition.md>)
- [Mở bản Markdown offline](<../../Đồ thị dạng cây/Thuật toán phân tách trọng tâm.md>)

Các tên bài toán hoặc bộ bài tập được nhắc trong nội dung:

- `Ta sẽ cùng giải quyết một bài toán điển hình như sau: Cho một cây có $n$ đỉnh,`

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
