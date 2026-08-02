---
title: "Disjoint Set Union (DSU)"
category: "Đồ thị chung"
source: "https://wiki.vnoi.info/algo/data-structures/disjoint-set-union"
source_markdown: ../../Đồ thị chung/Disjoint Set Union (DSU).md
code_blocks: 15
---

# Disjoint Set Union (DSU)

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Cài đặt "ngây thơ"

```cpp
void make_set(int v) {
    parent[v] = v; // Tạo ra cây mới có gốc là đỉnh v
}

int find_set(int v) {
    if (v == parent[v]) return v; // Trả về đỉnh v nếu như đỉnh v là gốc của cây
    return find_set(parent[v]); // Đệ quy lên cha của đỉnh v
}

void union_sets(int a, int b) {
    a = find_set(a); // Tìm gốc của cây có chứa đỉnh a
    b = find_set(b); // Tìm gốc của cây có chứa đỉnh b
    if (a != b) parent[b] = a; // Gộp hai cây nếu như hai phần tử ở hai cây khác nhau
}
```

## Template 2 - Tối ưu 1 - Gộp theo kích cỡ / độ cao

```cpp
void make_set(int v) {
    parent[v] = v;
    sz[v] = 1; // Ban đầu tập hợp chứa v có kích cỡ là 1
}

void union_sets(int a, int b) {
    a = find_set(a);
    b = find_set(b);
    if (a != b) {
        if (sz[a] < sz[b]) swap(a, b); // Đặt biến a là gốc của cây có kích cỡ lớn hơn
        parent[b] = a;
        sz[a] += sz[b]; // Cập nhật kích cỡ của cây mới gộp lại
    }
}
```

## Template 3 - Tối ưu 1 - Gộp theo kích cỡ / độ cao

```cpp
void make_set(int v) {
    parent[v] = v;
    rank[v] = 0; // Gốc của cây có độ cao là 0
}

void union_sets(int a, int b) {
    a = find_set(a);
    b = find_set(b);
    if (a != b) {
        if (rank[a] < rank[b]) swap(a, b); // Đặt biến a là gốc của cây có độ cao lớn hơn
        parent[b] = a;
        if (rank[a] == rank[b]) rank[a]++; // Nếu như hai cây có cùng một độ cao, độ cao của cây mới sau khi gộp sẽ tăng 1
    }
}
```

## Template 4 - Tối ưu 2 - Nén đường đi

```cpp
int find_set(int v) {
    if (v == parent[v]) return v; // Trả về đỉnh v nếu như đỉnh v là gốc của cây
    int p = find_set(parent[v]); // Đệ quy lên cha của đỉnh v
    parent[v] = p; // Nén đoạn từ v lên gốc của cây
    return p;
}
```

## Template 5 - Tối ưu 2 - Nén đường đi

```cpp
int find_set(int v) {
    return v == parent[v] ? v : parent[v] = find_set(parent[v]);
}
```

## Template 6 - Một cách cài đặt khác

```cpp
void make_set(int v) {
    lab[v] = -1;
}

int find_set(int v) {
    return lab[v] < 0 ? v : lab[v] = find_set(lab[v]);
}

void union_sets(int a, int b) {
    a = find_set(a);
    b = find_set(b);

    if (a != b) {
        if (lab[a] > lab[b]) swap(a, b);
        lab[a] += lab[b];
        lab[b] = a;
    }
}
```

## Template 7 - Lưu thêm thông tin khác cho mỗi tập hợp

```cpp
void make_set(int v) {
    parent[v] = v;
    sz[v] = 1;
    mn[v] = value[v];
    sum[v] = value[v];
    // value[v] là giá trị của phần tử thứ v
}

int find_set(int v) {
    return v == parent[v] ? v : parent[v] = find_set(parent[v]);
}

void union_sets(int a, int b) {
    a = find_set(a);
    b = find_set(b);
    if (a != b) {
        if (sz[a] < sz[b]) swap(a, b);
        parent[b] = a;
        sz[a] += sz[b];
        sum[a] += sum[b];
        mn[a] = min(mn[a], mn[b]);
    }
}
```

## Template 8 - Lưu thêm thông tin khác cho mỗi tập hợp

```cpp
int find_sum(int v) { // Trả về tổng của các phần tử trong tập hợp chứa v
    v = find_set(v);
    return sum[v];
}

int find_min(int v) { // Trả về giá trị bé nhất của các phần tử trong tập hợp chứa v
    v = find_set(v);
    return mn[v];
}
```

## Template 9 - Code mẫu

```cpp
void make_set(int v) {
    parent[v] = v;
    sz[v] = 1;
    mx[v] = v;
}

int find_set(int v) {
    return v == parent[v] ? v : parent[v] = find_set(parent[v]);
}

void union_sets(int a, int b) {
    a = find_set(a);
    b = find_set(b);
    if (a != b) {
        if (sz[a] < sz[b]) swap(a, b);
        parent[b] = a;
        sz[a] += sz[b];
        mx[a] = max(mx[a], mx[b]);
    }
}

void leave(int v) { // Người thứ v rời khỏi hàng
    union_sets(v, v + 1);
}

int find_next(int p) { // Trả vè thứ tự của người gần nhất về bên phải
                       // vị trí p mà chưa rời khỏi hàng
    p = find_set(p);
    return mx[p];
}
```

## Template 10 - Code mẫu

```cpp
#include <bits/stdc++.h>

#define int long long

using namespace std;

const int N = 1e5 + 5;
int n, ans;
int a[N], p[N], res[N];
bool flag[N];

struct DSU{
    vector<int> parent, sz, sum;

    DSU(int n) : parent(n), sz(n), sum(n) {};

    void make_set(int v) {
        parent[v] = v;
        sz[v] = 1;
        sum[v] = a[v];
    }

    int find_set(int v) {
        return v == parent[v] ? v : parent[v] = find_set(parent[v]);
    }

    void join_sets(int a, int b) {
        a = find_set(a);
        b = find_set(b);
        if (a != b) {
            if (sz[a] < sz[b]) swap(a,b);
            parent[b] = a;
            sz[a] += sz[b];
            sum[a] += sum[b];
        }
    }
};

signed main() {

    ios_base::sync_with_stdio(false); cin.tie(NULL);

    cin >> n;

    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 1; i <= n; i++) cin >> p[i];

    DSU g(n + 5);
    for (int i = 1; i <= n; i++) g.make_set(i);
    for (int i = n; i >= 1; i--) {
        flag[p[i]] = true;

        if (p[i] > 1 && flag[p[i] - 1]) g.join_sets(p[i], p[i] - 1);
        if (p[i] < n && flag[p[i] + 1]) g.join_sets(p[i], p[i] + 1);

        ans = max(ans, g.sum[g.find_set(p[i])]);
        res[i - 1] = ans;
    }

    for (int i = 1; i <= n; i++) cout << res[i] << "\n";

}
```

## Template 11 - Lời giải

```cpp
pair<int, int> find_set(int v) {
    if (v == parent[v]) return {v, 0};
    pair<int, int> val = find_set(parent[v]);
    parent[v] = val.first;
    dist[v] = (dist[v] + val.second) % 2;
        // độ dài từ đỉnh đến cha mới
        // = độ dài đến đỉnh cha cũ
        // + độ dài từ cha cũ tới cha mới (gốc của cây)
    return {parent[a], dist[a]};
}
```

## Template 12 - Lời giải

```cpp
void union_sets(int a, int b) {
    pair<int, int> valA = find_set(a),
                   valB = find_set(b);
    a = valA.first; b = valB.first;

    if (a == b) {
        if (valA.second != valB.second) {
            // Đồ thị không còn là đồ thị hai phía do có
            // cạnh nối giữa hai đỉnh thuộc hai phía khác nhau.
        }
    }

    else {
        if (sz[a] < sz[b]) swap(a, b);
        parent[b] = a;
        sz[a] += sz[b];
        dist[b] = (valA.second + valB.second + 1) % 2;
            // Độ dài từ đỉnh b tới gốc cây
            // = Độ dài từ đỉnh a tới gốc cây ban đầu chứa a
            // + Dộ dài từ đỉnh b tới gốc cây ban đầu chứa b
            // + 1 (Khoảng cách giữa hai đỉnh a và b)
    }
}
```

## Template 13 - Code mẫu

```cpp
#include <bits/stdc++.h>

using namespace std;

const int N = 1e5 + 5;
int n, q;
int a[N];

struct DSU{
    vector<map<int, int>> color;
    vector<int> parent, sz;

    DSU(int n) : color(n), parent(n), sz(n) {};

    void make_set(int v) {
        color[v][a[v]] = 1;
        parent[v] = v;
        sz[v] = 1;
    }

    int find_set(int v) {
        if (v == parent[v]) return v;
        int p = find_set(parent[v]);
        parent[v] = p;
        return p;
    }

    void union_sets(int a, int b) {
        a = find_set(a);
        b = find_set(b);
        if (a != b) {
            if (sz[a] < sz[b]) swap(a, b);
            parent[b] = a;
            sz[a] += sz[b];

            for (auto p : color[b]) color[a][p.first] += p.second;
            color[b].clear();
        }
    }

    int query(int v, int c) {
        v = find_set(v);
        return color[v].find(c) != color[v].end() ? color[v][c] : 0;
    }
};

signed main() {

    ios_base::sync_with_stdio(false); cin.tie(NULL);

    cin >> n >> q;
    for (int i = 1; i <= n; i++) cin >> a[i];

    DSU g(n + 5);
    for (int i = 1; i <= n; i++) g.make_set(i);
    while (q--) {
        int op, x, y;
        cin >> op >> x >> y;
        if (op == 1) g.union_sets(x, y);
        else cout << g.query(x, y) << "\n";
    }
}
```

## Template 14 - Lời giải

```cpp
int sz[N];
int cnt[N];

void pre_dfs(int u, int p) { // Một hàm dfs chạy trước
                             // để tính được độ lớn của từng cây con
    sz[u] = 1;
    for (auto v : g[u]) if (v != p) {
        pre_dfs(v, u);
        sz[u] += sz[v];
    }
}

void update(int u, int p, int delta) {
    cnt[color[u]] += delta;
    for (auto v : g[u]) if (v != p) update(v, u, delta);
}

void dfs(int u, int p) {
    int bigChild = -1;
    for (auto v : g[u]) if (v != p) {
        if (bigChild == -1 || sz[v] > sz[bigChild]) bigChild = v;
    } // Tìm cây con lớn nhất trong
      // các con trực tiếp của đỉnh u

    for (auto v : g[u]) if (v != p && v != bigChild) {
        dfs(v, u);
        update(v, u, -1);
    }
    if (bigChild != -1) dfs(bigChild, u);

    for (auto v : g[u]) if (v != p && v != bigChild) update(v, u, 1);
    cnt[color[u]]++;

    // Trả lời các truy vấn tại đỉnh u, với cnt[c]
    // là số lượng đỉnh có màu c trong cây con gốc u
}
```

## Template 15 - Code mẫu

```cpp
#include <bits/stdc++.h>

using namespace std;

const int N = 5e5 + 5;
int n, q, color[N];
int sz[N];
int cnt[N];
int res[N]; // res[i] là đáp án của truy vấn thứ i
vector<pair<int, int>> queries[N];
        // cặp (a, b) trong queries[v] có nghĩa là ở đỉnh v
        // có truy vấn hỏi có bao nhiêu đỉnh trong cây con có màu a
        // và số thứ tự của truy vấn là b
vector<int> g[N];

void pre_dfs(int u, int p) {
    sz[u] = 1;
    for (auto v : g[u]) if (v != p) {
        pre_dfs(v, u);
        sz[u] += sz[v];
    }
}

void update(int u, int p, int delta) {
    cnt[color[u]] += delta;
    for (auto v : g[u]) if (v != p) update(v, u, delta);
}

void dfs(int u, int p) {
    int bigChild = -1;
    for (auto v : g[u]) if (v != p) {
        if (bigChild == -1 || sz[v] > sz[bigChild]) bigChild = v;
    }

    for (auto v : g[u]) if (v != p && v != bigChild) {
        dfs(v, u);
        update(v, u, -1);
    }
    if (bigChild != -1) dfs(bigChild, u);

    for (auto v : g[u]) if (v != p && v != bigChild) update(v, u, 1);
    cnt[color[u]]++;

    for (auto p : queries[u]) res[p.second] = cnt[p.first];
}

signed main() {

    ios_base::sync_with_stdio(false); cin.tie(NULL);

    cin >> n >> q;

    for (int i = 1; i <= n; i++) cin >> color[i];

    for (int i = 1; i < n; i++) {
        int a, b;
        cin >> a >> b;
        g[a].push_back(b);
        g[b].push_back(a);
    }

    for (int i = 1; i <= q; i++) {
        int v, c;
        cin >> v >> c;
        queries[v].push_back({c, i});
    }

    pre_dfs(1, 0);
    dfs(1, 0);

    for (int i = 1; i <= q; i++) cout << res[i] << "\n";

}
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/algo/data-structures/disjoint-set-union>)
- [Mở bản Markdown offline](<../../Đồ thị chung/Disjoint Set Union (DSU).md>)

Các tên bài toán hoặc bộ bài tập được nhắc trong nội dung:

- `Codeforces 722C - Destroying Array`
- `VNOJ - colquery`

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
