---
title: "Đường đi - Chu trình Euler"
category: "Đồ thị chung"
source: "https://wiki.vnoi.info/algo/graph-theory/euler-cycle.md"
source_markdown: ../../Đồ thị chung/Đường đi - Chu trình Euler.md
code_blocks: 5
---

# Đường đi - Chu trình Euler

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Cài đặt mẫu

```cpp
// N - số đỉnh nhiều nhất
// M - số cạnh nhiều nhất

struct Edge {
    int target, id;

    Edge(int _target, int _id): target(_target), id(_id) {}
};

vector<Edge> adj[N]; // Danh sách kề lưu cạnh và chỉ số
bool used_edge[M]; // Mảng đánh dấu cạnh đã thăm

list<int> euler_walk(int u) {
    // Sử dụng cấu trúc danh sách liên kết để lưu kết quả
    list<int> ans;

    // Xuất phát từ đỉnh u
    ans.push_back(u);

    while (!adj[u].empty()) {
        // Chọn một cạnh bất kì chưa thăm
        int v = adj[u].back().target;
        int eid = adj[u].back().id;

        // Xoá cạnh vừa đi qua khỏi đồ thị
        // Lưu ý việc xoá cạnh có thể **ảnh hưởng** tới các
        // thao tác trên đồ thị về sau do việc xoá cạnh sẽ
        // **phá huỷ** hoàn toàn danh sách cạnh
        // Nên sao lưu danh sách cạnh ra biến khác nếu cần dùng lại
        adj[u].pop_back();

        // Bỏ qua nếu cạnh đã thăm
        if (used_edge[eid]) continue;

        // Đánh dấu cạnh đã đi qua
        used_edge[eid] = true;

        // Di chuyển sang đỉnh mới
        u = v;

        // Thêm cạnh vào đường đi hiện tại
        // Có nhiều cách lưu chu trình như lưu đỉnh, cạnh,
        // chỉ số cạnh, ...
        ans.push_back(u);
    }

    // Tìm cạnh chưa thăm từ một đỉnh trên chu trình hiện tại
    // Bắt đầu từ đỉnh thứ hai trong chu trình do ta biết
    // rằng đỉnh đầu tiên trong chu trình (u) đã không còn
    // cạnh ra
    for (auto it = ++ans.begin(); it != ans.end(); ++it) {
        // Gọi đệ quy tiếp tục tìm chu trình mới
        auto t = euler_walk(*it);

        // Nối chu trình tìm được vào chu trình hiện tại
        t.pop_back();
        ans.splice(it, t);
    }

    return ans;
}
```

## Template 2 - Cài đặt

```cpp
#include <bits/stdc++.h>

using namespace std;

const int N = 1e5 + 2, M = 2e5 + 2;

struct Edge {
    int target, id;

    Edge(int _target, int _id): target(_target), id(_id) {}
};

int n, m, in_deg[N];
vector<Edge> adj[N];
bool used_edge[M];

list<int> euler_walk(int u); // Hàm euler_walk như cài đặt mẫu

bool check() {
    if (adj[1].size() != in_deg[1] + 1 ||
        adj[n].size() != in_deg[n] - 1)
        return false;

    for (int i = 2; i < n; ++i)
        if (adj[i].size() != in_deg[i])
            return false;

    return true;
}

int main() {
    cin >> n >> m;
    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        adj[u].emplace_back(v, i);
        ++in_deg[v];
    }

    // Kiểm tra tồn tại đường đi Euler
    if (!check()) {
        cout << "IMPOSSIBLE";
        return 0;
    }

    // Thêm cạnh ảo vào đồ thị
    adj[n].emplace_back(1, m);

    // Tìm chu trình Euler
    list<int> ans = euler_walk(1);

    // Kiểm tra xem đã đi qua hết tất cả cạnh chưa vì trong trường hợp đồ
    // thị không liên thông ta không thể đi qua tất cả cạnh
    if (ans.size() < m + 1)
        cout << "IMPOSSIBLE";
    else {
        // Tìm cạnh ảo đã thêm
        for (auto u1 = ans.begin(), u2 = ++ans.begin(); u2 != ans.end(); ++u1, ++u2)
            if (*u1 == n && *u2 == 1) {
                // In các cạnh trên chu trình nhưng bỏ qua cạnh ảo
                for (auto i = u2; i != ans.end(); ++i)
                    cout << (*i) << " ";
                for (auto i = ++ans.begin(); i != u2; ++i)
                    cout << (*i) << " ";
                break;
            }
    }
  return 0;
}
```

## Template 3 - Cài đặt

```cpp
#include <bits/stdc++.h>

using namespace std;

const int N = 202;
const int M = 40002;

struct Edge {
    int target, id;

    Edge(int _target, int _id): target(_target), id(_id) {}
};

int n, m, w[M], deg[N], edge_id[N][N], S[M];
vector<Edge> adj[N];
bool used_edge[M];

list<int> euler_walk(int u); // Hàm euler_walk như cài đặt mẫu

int main() {
    cin >> n >> m;
    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v >> w[i];

        // Thêm cạnh vào đồ thị
        adj[u].emplace_back(v, i);
        adj[v].emplace_back(u, i);

        edge_id[u][v] = i;
        edge_id[v][u] = i;

        // Cập nhật bậc của đỉnh
        ++deg[u];
        ++deg[v];
    }

    // Nếu đồ thị có đỉnh bậc lẻ hiển nhiên không tồn tại đáp án
    for (int i = 1; i <= n; ++i)
        if (deg[i] % 2 != 0) {
            cout << -1;
            return 0;
        }

    // Tìm chu trình Euler
    list<int> cycle = euler_walk(1);
    int cycle_size = cycle.size();

    // Nếu các đỉnh có bậc lớn hơn 0 trong đồ thị không nằm cùng một TPLT
    // thì không tồn tại đáp án
    if (cycle_size < m + 1) {
        cout << -1;
        return 0;
    }

    // Tạo mảng S như đã đề cập
    fill(S, S + M, 0);
    int u = *cycle.begin();
    auto it = ++cycle.begin();
    for (int i = 1; it != cycle.end(); ++i, ++it) {
        int v = *it;
        S[i] = S[i - 1] + w[edge_id[u][v]];
        u = v;
    }

    // Tìm k sao cho S[k] -> min
    int k = 0;
    for (int i = 1; i < cycle_size; ++i)
        if (S[i] < S[k]) k = i;

    // Dịch chu trình sao cho bắt đầu ở u[k]
    list<int> ans;
    ans.clear();
    it = cycle.begin();
    for (int i = 0; i < k; ++i, ++it)
        ans.push_back(*it);
    ans.push_back(*it);
    ans.insert(ans.begin(), it, (--cycle.end()));

    for (int i : ans) cout << i << " ";

    return 0;
}
```

## Template 4 - Cài đặt

```cpp
#include <bits/stdc++.h>

using namespace std;

struct Edge {
    int target, weight;

    Edge(int _target, int _weight): target(_target), weight(_weight) {}
};

vector<vector<Edge>> build_graph(int n) {
    vector<vector<Edge>> g(1 << n);
    for (int u = 0; u < (1 << n); ++u) {
        // Lưu ý thêm cạnh có trọng số 1 trước để ưu tiên sử dụng cạnh
        // có trọng số 0 khi tìm chu trình
        g[u].emplace_back(((u << 1) + 1) & ((1 << n) - 1), 1);
        g[u].emplace_back((u << 1) & ((1 << n) - 1), 0);
    }
    return g;
}

list<Edge> euler_walk(int u, vector<vector<Edge>> &g) {
    list<Edge> ans;

    while (!g[u].empty()) {
        int v = g[u].back().target;
        ans.push_back(g[u].back());
        g[u].pop_back();
        u = v;
    }

    // Duyệt chu trình hiện tại từ cuối về đầu và
    // gọi đệ quy nếu cần thiết
    auto it = --ans.end();
    while (it != ans.begin())
    {
        auto tit = it;
        --tit;
        ans.splice(it, euler_walk(tit->target, g));
        it = tit;
    }

    return ans;
}

const int N = 23;

vector<int> ans[N];

int main() {
    int test;
    cin >> test;
    while (test--) {
        int n, k;
        cin >> n >> k;

        if (ans[n].empty()) {
            // Dựng đồ thị de Bruijn n - 1 chiều
            vector<vector<Edge>> g = build_graph(n - 1);

            // Tìm chu trình Euler trên đồ thị vừa dựng
            list<Edge> seq = euler_walk(0, g);

            // Sinh dãy de Bruijn n chiều từ chu trình Euler tìm được
            int cur = 0;
            ans[n].clear();
            for (auto it = seq.begin(); it != seq.end(); ++it) {
                cur = ((cur << 1) + it->weight) & max((1 << n) - 1, 1);
                ans[n].push_back(cur);
            }
        }

        cout << ans[n][k] << "\n";
    }
    return 0;
}
```

## Template 5 - Cài đặt mẫu

```cpp
#include <bits/stdc++.h>

using namespace std;

const int N = 1002;

struct Point {
    int x, y;

    Point(int _x, int _y): x(_x), y(_y) {}
};

struct Edge {
    Point source, target;
    int id;
    bool fake;

    Edge(int x, int y, int u, int v, int _id, bool _fake = false):
        source(x, y),
        target(u, v),
        id(_id),
        fake(_fake) {}
};

struct Graph {
    int edges;
    vector<vector<vector<Edge>>> graph;

    Graph() {
        edges = 0;
        graph.clear();
        graph.resize(N * 2);
        for (int i = 0; i < N * 2; ++i)
            graph[i].resize(N * 2);
    }

    vector<vector<Edge>>& operator[](int i) {
        return graph[i];
    }

    void addEdge(int x, int y, int u, int v, bool fake = false) {
        graph[x][y].emplace_back(x, y, u, v, edges, fake);
        graph[u][v].emplace_back(u, v, x, y, edges, fake);
        ++edges;
    }

    void addFakeEdges() {
        for (int i = 0; i < N * 2; ++i)
            for (int j = 0; j < N * 2; ++j) {
                if (graph[i][j].size() % 2 != 0) {
                    // Nối đỉnh bậc lẻ với đỉnh ảo
                    addEdge(i, j, 0, 0, true);
                }
            }
    }

    void addLine(int x1, int y1, int x2, int y2) {
        if (x1 > x2) swap(x1, x2);
        if (y1 > y2) swap(y1, y2);

        if (x1 == x2) { // nếu đoạn thẳng song song với trục Oy
            for (int i = y1; i < y2; ++i) {
                addEdge(N + x1, N + i, N + x2, N + i + 1);
            }
        } else { // nếu đoạn thẳng song song với trục Ox
            for (int i = x1; i < x2; ++i) {
                addEdge(N + i, N + y1, N + i + 1, N + y2);
            }
        }
    }
};

int n; // Số đoạn thẳng trong đề
vector<bool> avail;
Graph g = Graph();
vector<vector<Point>> ans;

ostream& operator<<(ostream& out, Point p) {
    out << (p.x - N) << " " << (p.y - N);
    return out;
}

// Hàm euler_walk như trên
list<Edge> euler_walk(Point u, Graph &g) {
    list<Edge> ans;

    while (!g[u.x][u.y].empty()) {
        Edge e = g[u.x][u.y].back();
        g[u.x][u.y].pop_back();
        if (!avail[e.id]) continue;
        avail[e.id] = false;
        ans.emplace_back(e);
        u = e.target;
    }

    auto it = --ans.end();
    while (it != ans.begin())
    {
        list<Edge>::iterator tit = it;
        --tit;
        ans.splice(it, euler_walk(it->source, g));
        it = tit;
    }

    return ans;
}

int main() {
    // Khởi tạo mảng đánh dấu cạnh đã đi qua hay chưa
    avail.clear();

    // Đọc đầu vào
    cin >> n;
    for (int i = 0; i < n; ++i) {
        int x, y, u, v;
        cin >> x >> y >> u >> v;
        g.addLine(x, y, u, v);
    }

    // Thêm cạnh ảo vào đồ thị
    g.addFakeEdges();

    avail.assign(g.edges, true);
    ans.clear();

    // Duyệt qua tất cả các TPLT trong đồ thị
    for (int i = 0; i < N * 2; ++i) {
        for (int j = 0; j < N * 2; ++j) {
            if (!g[i][j].empty()) {
                // Tìm chu trình Euler trên TPLT đang xét
                list<Edge> cycle = euler_walk(Point(i, j), g);

                // Chia chu trình tìm được thành các nét vẽ
                // riêng biệt dựa vào các cạnh ảo
                vector<Point> stroke;
                stroke.clear();
                for (list<Edge>::iterator it = cycle.begin(); it != cycle.end(); ++it) {
                    if (it->fake) {
                        if (!stroke.empty()) {
                            ans.push_back(stroke);
                            stroke.clear();
                        }
                    } else {
                        if (stroke.empty()) {
                            stroke.push_back(it->source);
                        }
                        stroke.push_back(it->target);
                    }
                }
                if (!stroke.empty()) ans.push_back(stroke);
            }
        }
    }

    cout << ans.size() << "\n";
    for (vector<Point> v : ans) {
        cout << v.size() << "\n";
        for (Point i : v) cout << i << "\n";
    }

    return 0;
}
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/algo/graph-theory/euler-cycle.md>)
- [Mở bản Markdown offline](<../../Đồ thị chung/Đường đi - Chu trình Euler.md>)

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
