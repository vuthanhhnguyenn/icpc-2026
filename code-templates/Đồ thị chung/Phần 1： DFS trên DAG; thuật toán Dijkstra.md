---
title: "Phần 1: DFS trên DAG; thuật toán Dijkstra"
category: "Đồ thị chung"
source: "https://wiki.vnoi.info/algo/graph-theory/shortest-path"
source_markdown: ../../Đồ thị chung/Phần 1： DFS trên DAG; thuật toán Dijkstra.md
code_blocks: 4
---

# Phần 1: DFS trên DAG; thuật toán Dijkstra

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Cài đặt

```cpp
int n, m, s;
vector<vector<pair <int, int> > > adj;
vector <int> topo, trace, topoId;
vector <long long> d;
vector <bool> visit;

void dfs(int u) {
    visit[u] = 1;
    for (auto p : adj[u]) {
        auto v = p.first;
        if (!visit[v]) {
            dfs(v);
        }
    }
    topo.push_back(u);
}

long long spDAG() {
    for (int u = 0; u < n; u++) {
        if (!visit[u]) {
            dfs(u);
        }
    }
    reverse(topo.begin(), topo.end());
    for (int i = 0; i < n; i++) {
        topoId[topo[i]] = i;
    }

    fill(d.begin(), d.end(), INF);
    d[s] = 0;
    for (int i = topoId[s]; i < n; i++) {
        int u = topo[i];
        for (auto p : adj[u]) {
            int v = p.first;
            int w = p.second;
            if (d[v] > d[u] + w) {
                d[v] = d[u] + w;
                trace[v] = u;
            }
        }
    }
    return *min_element(d.begin(), d.end());
}

vector<int> path() {
    vector<int> ret;
    if (d[t] != INF) {
        return ret;
    }
    int u = t;
    while (u != s) {
        ret.push_back(u);
        u = trace[u];
    }
    ret.push_back(u);
    reverse(ret.begin(), ret.end());
    return ret;
}
```

## Template 2 - Độ phức tạp thuật toán

```cpp
const long long INF = 2000000000000000000LL;
struct Edge{
    int v;
    long long w;
};
void dijkstra(int n, int S, vector<vector<Edge>> E, 
              vector<long long> &D, vector<int> &trace) {
    D.resize(n, INF);
    trace.resize(n, -1);

    vector<bool> P(n, 0);
    D[S] = 0;

    for (int i = 0; i < n; i++) {
        int uBest; // tìm đỉnh u chưa dùng, có khoảng cách nhỏ nhất
        long long Max = INF;
        for (int u = 0; u < n; u++) {
            if(D[u] < Max && P[u] == false) {
                uBest = u;
                Max = D[u];
            }
        }

        // cải tiến các đường đi qua u
        int u = uBest;
        P[u] = true;
        for(auto x : E[u]) {
            int v = x.v;
            long long w = x.w;
            if(D[v] > D[u] + w) {
                D[v] = D[u] + w;
                trace[v] = u;
            }
        }
    }
}
```

## Template 3 - Cải tiến đối với đồ thị thưa

```cpp
const long long INF = 2000000000000000000LL;
struct Edge{// kiểu dữ liệu tự tạo để lưu thông số của một cạnh.
    int v;
    long long w;
};
struct Node{// kiểu dữ liệu để lưu đỉnh u và độ dài của đường đi ngắn nhất từ s đến u.
    int u;
    long long Dist_u;
};
struct cmp{
    // Vì priority_queue mặc định để giá trị lớn nhất lên đầu
    // Nên b sẽ đặt lên trước a trong priority_queue chỉ khi a < b
    // Trong trường hợp này, ta cần a.Dist_u > b.Dist_U
    bool operator() (Node a, Node b) {
        return a.Dist_u > b.Dist_u;
    }
};
void dijkstraSparse(int n, int s, vector<vector<Edge>> &E, vector<long long> &D, vector<int> &trace) {
    D.resize(n, INF);
    trace.resize(n, -1);
    vector<bool> P(n, 0);

    D[s] = 0;
    priority_queue<Node, vector<Node>, cmp> h; // hàng đợi ưu tiên, sắp xếp theo dist[u] nhỏ nhất trước
    h.push({s, D[s]});

    while(!h.empty()) {
        Node x = h.top();
        h.pop();

        int u = x.u;
        if(P[u] == true) // Đỉnh u đã được chọn trước đó, bỏ qua
            continue;

        P[u] = true; // Đánh dấu đỉnh u đã được chọn
        for(auto e : E[u]) {
            int v = e.v;
            long long w = e.w;

            if(D[v] > D[u] + w) {
                D[v] = D[u] + w;
                h.push({v, D[v]});
                trace[v] = u;
            }
        }
    }
}
```

## Template 4 - Tìm lại đường đi ngắn nhất

```cpp
vector<int> trace_path(vector<int> &trace, int S, int u) {
    if (u != S && trace[u] == -1) return vector<int>(0); // không có đường đi

    vector<int> path;
    while (u != -1) { // truy vết ngược từ u về S
        path.push_back(u);
        u = trace[u];
    }
    reverse(path.begin(), path.end()); // cần reverse vì đường đi lúc này là từ u về S

    return path;
}
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/algo/graph-theory/shortest-path>)
- [Mở bản Markdown offline](<../../Đồ thị chung/Phần 1： DFS trên DAG; thuật toán Dijkstra.md>)

Các tên bài toán hoặc bộ bài tập được nhắc trong nội dung:

- `CSES - Longest Flight Route`
- `CSES - Game Routes`
- `Codeforces - Dijsktra? (truy vết đường đi)`
- `CSES - Flight Discount`
- `Codeforces - Reducing Delivery Cost`
- `Các bài theo tag trên VNOJ`

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
