---
title: "Cặp ghép cực đại"
category: "Đồ thị chung"
source: "https://wiki.vnoi.info/algo/graph-theory/max-matching"
source_markdown: ../../Đồ thị chung/Cặp ghép cực đại.md
code_blocks: 3
---

# Cặp ghép cực đại

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Cài đặt

```cpp
const int N = 100100;

vector<int> G[N];
int seen[N], iteration = 0;
int matchL[N], matchR[N];

// Tìm kiếm đường tăng luồng bắt đầu từ u
bool kuhn(int u) {

    // Nếu "thời gian" lần cuối thăm đỉnh u bằng với "thời gian" hiện tại.
    // Ta nói u đã được thăm trước đó và không tìm kiếm lần nữa.
    // Ngược lại, lưu lại "thời gian" cuối cùng thăm đỉnh u bằng "thời gian" hiện tại.
    // và thực hiện tìm kiếm tại u.
    if(seen[u] == iteration) return 0;
    seen[u] = iteration;
    
    for(int v : G[u]) {
        // Kiểm tra đỉnh v có phải là đỉnh tự do
        // hoặc có cách nối khác từ đỉnh đang ghép với v
        if(matchR[v] == -1 || kuhn(matchR[v])) {
            // Ghi nhận cặp ghép (u, v) và thông báo có cách ghép từ đỉnh u
            matchL[u] = v; matchR[v] = u;
            return 1;
        }
    }

    // Thông báo không tìm được cách ghép từ đỉnh u
    return 0;
}

int matching(int M, int N, vector<pair<int, int>> E) {
    
    // Trạng thái ban đầu chưa có cặp ghép
    fill(matchL + 1, matchL + M + 1, -1);
    fill(matchR + 1, matchR + N + 1, -1);
    
    // Xây dựng danh sách kề
    for(int i = 0; i < (int) E.size(); ++i) { 
        int u = E[i].first, v = E[i].second;
        G[u].push_back(v);
    }
    
    for(int u = 1; u <= M; ++u) {
        // Khởi tạo nhanh mảng đánh dấu
        ++iteration;
        // Với mỗi đỉnh ta sẽ tìm cặp ghép từ đỉnh u
        kuhn(u);
    }
    
    // Tính số cặp ghép lớn nhất
    int ans = 0;
    for(int u = 1; u <= M; ++u) {
        if(matchL[u] != -1) { ++ans; }
    }
    return ans;
}
```

## Template 2 - Cải tiến thuật toán

```cpp
// Xây dựng danh sách kề
random_shuffle(E.begin(), E.end());
for(int i = 0; i < (int) E.size(); ++i) {
    int u = E[i].first, v = E[i].second;
    G[u].push_back(v);
}
```

## Template 3 - Cài đặt

```cpp
const int N = 100100;

vector<int> G[N];
int seen[N], iteration = 0;
int dist[N], matchL[N], matchR[N];

// Tìm kiếm đường tăng luồng bắt đầu từ u
bool dfs(int u) {

    // Nếu đỉnh u đã được thăm trước đó, ta sẽ không thăm lại nữa
    if(seen[u] == iteration) return 0;
    seen[u] = iteration;

    for(int v : G[u])
        // Kiểm tra đỉnh v có phải là đỉnh tự do hay không
        if(matchR[v] == -1) { 
            matchL[u] = v; matchR[v] = u; 
            return 1; 
        }

    for(int v : G[u]) 
        // Kiểm tra đỉnh đang được ghép với v có đi được từ đỉnh u không
        // và có cách nối khác từ đỉnh đang ghép với v không
        if(dist[matchR[v]] == dist[u] + 1 && dfs(matchR[v])) { 
            // Ghi nhận cặp ghép (u, v) và thông báo có cách ghép từ đỉnh u
            matchL[u] = v; matchR[v] = u; 
            return 1; 
        }

    return 0;
}

int matching(int M, int N, vector<pair<int, int>> E) {

    // Trạng thái ban đầu chưa có cặp ghép
    fill(matchL + 1, matchL + M + 1, -1);
    fill(matchR + 1, matchR + N + 1, -1);

    // Xây dựng danh sách kề
    for(int i = 0; i < (int) E.size(); ++i) { 
        int u = E[i].first, v = E[i].second;
        G[u].push_back(v);
    }

    int ans = 0;

    while(true) {
        // Xây dựng các đỉnh nguồn
        queue<int> q;
        for(int u = 1; u <= M; ++u) {
            if(matchL[u] == -1) {
                dist[u] = 0; q.push(u); 
            } else {
                dist[u] = -1;
            }
        }
        
        // Thuật toán loang (BFS)
        while(q.size()) {
            int u = q.front(); q.pop();
            for(int v : G[u]) {
                if(matchR[v] != -1 && dist[matchR[v]] == -1) {
                    dist[matchR[v]] = dist[u] + 1;
                    q.push(matchR[v]);
                }
            }
        }
        
        // Tìm đường tăng luồng
        int newMatches = 0;
        ++iteration;
        for(int u = 1; u <= M; ++u) {
            if(matchL[u] == -1) newMatches += dfs(u);
        }
        if(newMatches == 0) break;
        // Cập nhật số lượng cặp ghép mới vào số cặp ghép hiện tại
        ans += newMatches;
    }

    return ans;
}
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/algo/graph-theory/max-matching>)
- [Mở bản Markdown offline](<../../Đồ thị chung/Cặp ghép cực đại.md>)

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
