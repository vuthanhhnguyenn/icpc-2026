---
title: "Tổng quan về lý thuyết đồ thị"
category: "Đồ thị chung"
source: "https://wiki.vnoi.info/algo/graph-theory/graph"
source_markdown: ../../Đồ thị chung/Tổng quan về lý thuyết đồ thị.md
code_blocks: 4
---

# Tổng quan về lý thuyết đồ thị

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Ma trận kề (Adjacency matrix)

```c++
const int N = 1010; 
int n, m;
int adj[N][N];
int main() {
    cin >> n >> m;
    for(int i = 0; i < m; ++i){
        int a, b; cin >> a >> b;
        adj[a][b] = 1; // Nếu đồ thị có trọng số thì đổi 1 thành w
        adj[b][a] = 1; // Nếu đồ thị có hướng thì không cần viết dòng này
    }
    return 0;
}
```

## Template 2 - Danh sách kề (Adjacency list)

```c++
const int N = 1e5 + 10; 
int n, m;
vector<int> adj[N];
int main() {
    cin >> n >> m;
    for(int i = 0; i < m; ++i){
        int a, b; cin >> a >> b;
        adj[a].push_back(b); 
        adj[b].push_back(a); // Nếu đồ thị có hướng thì không cần viết dòng này
    }
    return 0;
}
```

## Template 3 - Danh sách kề (Adjacency list)

```c++
vector<pair<int, int>> adj[N];
adj[1].push_back({2, 3}); // lưu cạnh (1, 2) có trọng số 3
```

## Template 4 - Danh sách cạnh (Edge list)

```c++
struct Edge{
    int a, b, w; // w được dùng cho đồ thị có trọng số
    Edge(int u, int v, int weight): a(u), b(v), w(weight){}
    bool operator<(const Edge &e) const{
        return w < e.w; // Sắp xếp theo trọng số các cạnh
    }
};

int main() {
    int n, m; cin >> n >> m;
    vector<Edge> edges;
    for(int i = 0; i < m; ++i){
        int a, b, w; cin >> a >> b >> w;
        edges.push_back(Edge(a, b, w));
    }
    return 0;
}
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/algo/graph-theory/graph>)
- [Mở bản Markdown offline](<../../Đồ thị chung/Tổng quan về lý thuyết đồ thị.md>)

Các tên bài toán hoặc bộ bài tập được nhắc trong nội dung:

- `Bài toán 2-SAT được phát biểu như sau:`
- `Bài toán này có thể được giải bằng cách xét duyệt trâu, hoặc giải quyết một`

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
