---
title: "Luồng với chi phí cực tiểu"
category: "Đồ thị chung"
source: "https://wiki.vnoi.info/algo/graph-theory/min-cost-flow"
source_markdown: ../../Đồ thị chung/Luồng với chi phí cực tiểu.md
code_blocks: 2
---

# Luồng với chi phí cực tiểu

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Cài đặt

```cpp
struct MinCostFlow{
    struct Edge{
        int u, v; long long c, w; // c(uv) = c, a(uv) = w
        Edge(){}
        Edge(int _u, int _v, long long _c, long long _w) : u(_u), v(_v), c(_c), w(_w) {}
    };
    const long long INF = 1e18;
    vector<vector<int>> adj; // danh sách kề
    vector<Edge> edge; // danh sách cạnh
    vector<long long> pi; // giá trị pi(u) trong thuật toán Johnson
    vector<pair<int, int>> p;
    vector<bool> vst;
    vector<long long> d;
    int n; // số lượng đỉnh
    int s, t; // đỉnh nguồn - đỉnh thu
    bool negCost = 0; // đồ thị có tồn tại cạnh có chi phí âm

    MinCostFlow(){}
    MinCostFlow(int _n, int _s, int _t): 
        n(_n), s(_s), t(_t), adj(_n), vst(_n), pi(_n, 0), p(_n), d(_n) {
        // các đỉnh được đánh số từ 0 đến n - 1
        edge.clear();
    }

    void addEdge(int u, int v, long long c, long long w, long long bc = 0){
        // thêm cạnh
        adj[u].emplace_back(edge.size()); edge.emplace_back(Edge(u, v, c, w)); // cạnh xuôi
        adj[v].emplace_back(edge.size()); edge.emplace_back(Edge(v, u, bc, -w)); // cạnh ngược
        negCost |= (w < 0); // kiểm tra nếu chí phí âm
    }

    void edgeflow(int id, long long flow){
        // flow luồng đi qua cạnh có chỉ số id
        edge[id].c -= flow; // cạnh uv
        edge[id ^ 1].c += flow; // cạnh vu
    }

    void bellmanford(){
        // thực hiện tiền xử lí khi mạng tồn tại cạnh có chi phí âm
        if(!negCost) return;
        fill(pi.begin(), pi.end(), INF);
        pi[s] = 0;
        for(int i = 1; i < n; ++i){
            bool upd = 0;
            for(Edge &e: edge){
                if(pi[e.u] + e.w < pi[e.v]){
                    pi[e.v] = pi[e.u] + e.w;
                    upd = 1;
                }
            }
            if(!upd) break;
        }
    }

    pair<long long, long long> dijkstra(){
        // tìm đường tăng luồng
        fill(vst.begin(), vst.end(), 0);
        fill(d.begin(), d.end(), INF);
        d[s] = 0;
        priority_queue<pair<long long, int>> pq;
        pq.push({0, s});
        int u, v; long long w, tmp;
        while (!pq.empty()) {
            tie (tmp, u) = pq.top(); pq.pop(); 
            if(vst[u]) continue;
            vst[u] = 1;
            for(int id : adj[u]){
                v = edge[id].v; w = edge[id].w + pi[u] - pi[v];
                if(edge[id].c > 0 && d[u] + w < d[v]){
                    d[v] = d[u] + w;
                    p[v] = {u, id};
                    pq.push({-d[v], v});
                }   
            }
        }
        for(int i = 0; i < n; ++i) pi[i] = min(pi[i] + d[i], INF); // cập nhật giá trị

        if(!vst[t]) return {-1, -1}; // không tìm thấy đường tăng luồng
        // tìm thấy đường tăng luồng
        // tìm điểm nghẽn và chi phí
        long long flow = INF, cost = 0;
        int cur = t;
        while(cur != s){
            flow = min(flow, edge[p[cur].second].c);
            cost += edge[p[cur].second].w;
            cur = p[cur].first;
        }
        return {flow, cost}; 
    }

    pair<long long, long long> MinCostMaxFlow(){
        bellmanford(); // tiền xử lí
        long long flow = 0, cost = 0, bottleneck, c;
        while((tie(bottleneck, c) = dijkstra(), bottleneck) > 0){ // tìm thấy đường tăng luồng
            // tăng luồng
            flow += bottleneck; 
            cost += c * bottleneck;
            int cur = t;
            while(cur != s){
                edgeflow(p[cur].second, bottleneck);
                cur = p[cur].first;
            }
        }
        return {flow, cost}; // {luồng cực đại, chi phí cực tiểu}
    }
};
```

## Template 2 - Cài đặt

```cpp
long long sendKFlow(long long k){
    bellmanford();
    long long cost = 0, bottleneck, c;
    while(k > 0 && (tie(bottleneck, c) = dijkstra(), bottleneck) > 0){ // tìm thấy đường tăng luồng
        // tăng luồng
        bottleneck = min(bottleneck, k);
        k -= bottleneck;
        cost += c * bottleneck;
        int cur = t;
        while(cur != s){
            edgeflow(p[cur].second, bottleneck);
            cur = p[cur].first;
        }
    }
    if(k != 0) return INF; // không thể gửi K luồng trên mạng
    return cost; // chi phí cực tiểu
}
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/algo/graph-theory/min-cost-flow>)
- [Mở bản Markdown offline](<../../Đồ thị chung/Luồng với chi phí cực tiểu.md>)

Các tên bài toán hoặc bộ bài tập được nhắc trong nội dung:

- `Ta có bài toán sau: Cho một mạng $G = (V, E)$ có $n = |V|$ là số đỉnh và $m =`
- `Ta sẽ xây dựng thuật toán giải quyết bài toán này dựa theo phương pháp Ford`

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
