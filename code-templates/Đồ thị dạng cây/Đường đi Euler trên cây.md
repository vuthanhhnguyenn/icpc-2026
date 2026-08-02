---
title: "Đường đi Euler trên cây"
category: "Đồ thị dạng cây"
source: "https://wiki.vnoi.info/algo/graph-theory/euler-tour-on-tree.md"
source_markdown: ../../Đồ thị dạng cây/Đường đi Euler trên cây.md
code_blocks: 6
---

# Đường đi Euler trên cây

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Thuật toán ngây thơ

```cpp
const int N = 100000 + 5;

int val[N]; // val[u] là giá trị đỉnh u
int parent[N]; // parent[u] là đỉnh cha của đỉnh u
vector<int> adj[N]; // adj[u] là danh sách các đỉnh kề với đỉnh u

void change(int u, int x) { // thay đổi giá trị đỉnh u
    val[u] = x;
}
long long sum(int u) { // tổng các giá trị của cây con gốc u
    long long s = val[u];
    for (int v : adj[u]) {
        if (v != parent[u]) {
            s += sum(v);
        }
    }
    return s;
}
```

## Template 2 - Cài đặt

```cpp
#include<bits/stdc++.h>

using namespace std;

const int N = 100000 + 5;

int n, m = 0, root = 1;
int h[N], st[N], en[N], tour[N];
vector<int> adj[N];

// Trong các giá trị bên trên:
// h[u] là khoảng cách từ đỉnh gốc đến đỉnh u.
// st[u] là vị trí đầu tiên của đỉnh u trong mảng tour.
// en[u] là vị trí cuối cùng của đỉnh u trong mảng tour.

void input() {
    cin >> n;
    for (int i = 1; i < n; ++i) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
}

void add(int u) {
    tour[++m] = u;
    en[u] = m;
}

void dfs(int u, int parent_of_u) {
    h[u] = h[parent_of_u] + 1;
    add(u);
    st[u] = m;
    for (int v : adj[u]) {
        if (v != parent_of_u) {
            dfs(v, u);
        }
    }
    if (u != root) add(parent_of_u);
}

int main() {
    input();
    dfs(root, 0);
    return 0;
}
```

## Template 3 - Cập nhật, truy vấn đối với đỉnh và cây con

```cpp
void dfs(int u, int parent_of_u) {
    tour[++m] = u;
    st[u] = m;

    for (int v : adj[u]) {
        if (v != parent_of_u) {
            dfs(v, u);
        }
    }

    en[u] = m;
}
```

## Template 4 - Thuật toán

```cpp

const int N = 100000 + 5;

int bit[N]; // cây BIT
int st[N], en[N]; // các mảng lưu vị trí đầu tiên / sau cùng của đỉnh, lưu ý rằng mảng en đã có sự thay đổi ý nghĩa

// BIT
void add(int i, int x) {
    for (; i <= n; i += i & (-i)) bit[i] += x;
}
long long sumPrefix(int i) {
    long long ans = 0;
    for (; i > 0; i &= (i - 1)) ans += bit[i];
    return ans;
}

// Truy vấn
void change(int u, int v) {
    // thay đổi giá trị đỉnh u
    add(st[u], x);
}
long long sumSubtree(int u) {
    // tính tống đoạn st[u]..en[u]
    return sumPrefix(en[u]) - sumPrefix(st[u] - 1);
}
```

## Template 5 - Cập nhật đỉnh - truy vấn đường đi

```cpp
void dfs(int u, int parent_of_u) {
    tour[++m] = u;
    st[u] = m;

    for (int v : adj[u]) {
        if (v != parent_of_u) {
            dfs(v, u);
        }
    }

    tour[++m] = u;
    en[u] = m;
}
```

## Template 6 - Thuật toán

```cpp
#include <bits/stdc++.h>

using namespace std;

const int N = 200000 + 5;
const int K = 20;

int n, q, m = 0, h[N], st[N];
int R[2 * N][K];
//R[i][j] là giá trị u có st[u] thuộc đoạn i..i+(2^j)-1 sao cho h[u] là nhỏ nhất
vector<int> g[N];

void dfs(int u, int p) {
    h[u] = h[p] + 1;
    R[++m][0] = u;
    st[u] = m;
    for (int v : g[u]) {
    	if (v != p) {
    		dfs(v, u);
    		R[++m][0] = u;
    	}
    }
}

void solve() {
    cin >> n >> q;
    for (int i = 2; i <= n; ++i) {
    	int p; cin >> p;
    	g[p].push_back(i);
    }

    dfs(1, 0);

    for (int k = 0; (1 << (k + 1)) <= m; ++k) {
    	for (int i = 1; i + (1 << (k + 1)) - 1 <= m; ++i) {
    		R[i][k + 1] = (h[R[i][k]] < h[R[i + (1 << k)][k]] ? R[i][k] : R[i + (1 << k)][k]);
    	}
    }

    while (q--) {
    	int u, v;
    	cin >> u >> v;

    	int l = st[u], r = st[v];
    	if (l > r) swap(l, r);

    	int k = log2(r - l + 1);
    	cout << (h[R[l][k]] < h[R[r - (1 << k) + 1][k]] ? R[l][k] : R[r - (1 << k) + 1][k]) << "\n";
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    solve();

    return 0;
}
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/algo/graph-theory/euler-tour-on-tree.md>)
- [Mở bản Markdown offline](<../../Đồ thị dạng cây/Đường đi Euler trên cây.md>)

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
