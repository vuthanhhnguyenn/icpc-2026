---
title: "Bài toán 2-SAT"
category: "Đồ thị chung"
source: "https://wiki.vnoi.info/algo/graph-theory/2-SAT"
source_markdown: ../../Đồ thị chung/Bài toán 2-SAT.md
code_blocks: 3
---

# Bài toán 2-SAT

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Cài đặt

```cpp
#include <bits/stdc++.h>

using namespace std;

const int maxN = 500500;

int n, m;

// Lưu đồ thị G
vector<int> G[maxN << 1];

// Lấy giá trị phủ định của x
int NOT(int x) { 
    return x + (x <= n ? n : -n); // -x
}

// Thêm điều kiện u OR v
void add_clause(int u, int v) {
    G[NOT(u)].push_back(v); // -u -> v
    G[NOT(v)].push_back(u); // -v -> u
}

// Tìm thành phần liên thông mạnh
int id[maxN << 1];
int num[maxN << 1], low[maxN << 1];
int timeDFS = 0, scc = 0;
int st[maxN << 1]; 

void dfs(int u) {
    num[u] = low[u] = ++timeDFS;
    st[++st[0]] = u;
    for(const int& v : G[u]) {
        if(id[v] != 0) continue; 
        if(num[v] == 0) {
            dfs(v);
            low[u] = min(low[u], low[v]);
        } else low[u] = min(low[u], num[v]);
    }

    if(num[u] == low[u]) {
        for(++scc; true; ) {
            int v = st[st[0]--];
            id[v] = scc;
            if(v == u) break;
        }
    }
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    cin >> n >> m;
    for(int i = 1; i <= m; ++i) {
        int u, v; cin >> u >> v;
        add_clause(u, v);
    }

    // Thuật toán Tarjan
    for(int i = 1; i <= 2 * n; ++i) {
        if(!id[i]) dfs(i);
    }

    bool answer = 1;
    for(int i = 1; i <= n; ++i) {
        // Kiểm tra điều kiện tồn tại phương án
        if(id[i] == id[NOT(i)]) answer = 0;
    }
    if(!answer) { 
        cout << "IMPOSSIBLE"; // Thông báo bài toán vô nghiệm
        return 0;
    }
    // In tập giá trị a1, a2, ..., an
    for(int i = 1; i <= n; ++i) cout << (id[i] < id[NOT(i)]) << " ";
    return 0;
}
```

## Template 2 - Cài đặt

```cpp
#include <bits/stdc++.h>

using namespace std;

const int maxN = 100100;

int n, q;

vector<int> G[maxN << 1];

int NOT(int x) { 
    return x + (x <= n ? n : -n); 
}

void add_clause(int u, int v) {
    G[NOT(u)].push_back(v); 
    G[NOT(v)].push_back(u); 
}

int id[maxN << 1];
int num[maxN << 1], low[maxN << 1];
int timeDFS = 0, scc = 0;
int st[maxN << 1]; 

void dfs(int u) {
    num[u] = low[u] = ++timeDFS;
    st[++st[0]] = u;
    for(const int& v : G[u]) {
        if(id[v] != 0) continue; 
        if(num[v] == 0) {
            dfs(v);
            low[u] = min(low[u], low[v]);
        } else low[u] = min(low[u], num[v]);
    }

    if(num[u] == low[u]) {
        for(++scc; true; ) {
            int v = st[st[0]--];
            id[v] = scc;
            if(v == u) break;
        }
    }
}

int main() {
    cin.tie(0)->sync_with_stdio(0);
    if(ifstream("recruit.inp")) {
        freopen("recruit.inp", "r", stdin);
        freopen("recruit.out", "w", stdout);
    }

    cin >> n >> q;
    for(int i = 1; i <= q; ++i) {
        vector<int> val;
        for(int j = 0; j < 3; ++j) {
            int u, v; cin >> u >> v;
            if(v == 0) u = NOT(u);
            val.push_back(u);
        }
        add_clause(val[0], val[1]);
        add_clause(val[0], val[2]);
        add_clause(val[1], val[2]);
    }

    for(int i = 1; i <= 2 * n; ++i) {
        if(!id[i]) dfs(i);
    }

    bool answer = 1;
    for(int i = 1; i <= n; ++i) {
        if(id[i] == id[NOT(i)]) answer = 0;
    }
    if(!answer) { 
        cout << "-1";
        return 0;
    }
    for(int i = 1; i <= n; ++i) cout << (id[i] < id[NOT(i)]);
    return 0;
}
```

## Template 3 - Cài đặt

```cpp
#include <bits/stdc++.h>

using namespace std;

const int maxN = 16004;

int n, m;

vector<int> G[maxN << 1];

int NOT(int x) { 
    return x + (x <= n ? n : -n);
}

void add_clause(int u, int v) {
    G[NOT(u)].push_back(v);
    G[NOT(v)].push_back(u);
}

int id[maxN << 1];
int num[maxN << 1], low[maxN << 1];
int timeDFS = 0, scc = 0;
int st[maxN << 1]; 

void dfs(int u) {
    num[u] = low[u] = ++timeDFS;
    st[++st[0]] = u;
    for(const int& v : G[u]) {
        if(id[v] != 0) continue; 
        if(num[v] == 0) {
            dfs(v);
            low[u] = min(low[u], low[v]);
        } else low[u] = min(low[u], num[v]);
    }

    if(num[u] == low[u]) {
        for(++scc; true; ) {
            int v = st[st[0]--];
            id[v] = scc;
            if(v == u) break;
        }
    }
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    cin >> n >> m;
    n = n << 1;

    for(int i = 1; i <= m; ++i) {
        int u, v; cin >> u >> v;
        add_clause(NOT(u), NOT(v));
    }
    
    for(int i = 1; i <= n; i += 2) {
        add_clause(i, i + 1);
        add_clause(NOT(i), NOT(i + 1));
    }

    for(int i = 1; i <= 2 * n; ++i) {
        if(!id[i]) dfs(i);
    }

    bool answer = 1;
    for(int i = 1; i <= n; ++i) {
        if(id[i] == id[NOT(i)]) answer = 0;
    }
    if(!answer) { 
        cout << "0";
        return 0;
    }
    cout << "1\n";
    for(int i = 1; i <= n; ++i) 
        if(id[i] < id[NOT(i)]) cout << i << " ";
    return 0;
}
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/algo/graph-theory/2-SAT>)
- [Mở bản Markdown offline](<../../Đồ thị chung/Bài toán 2-SAT.md>)

Các tên bài toán hoặc bộ bài tập được nhắc trong nội dung:

- `SAT hay Boolean satisfiability problem là một bài toán kiểm tra tồn tại cách`
- `Bài Toán SAT là một bài toán thuộc lớp NP-complete. Hiện tại chưa có bất cứ`
- `thuật toán hiệu quả nào để giải quyết bài toán SAT.`
- `Bài toán 2-SAT là một nhánh nhỏ của bài toán SAT, với sự khác biệt nằm ở các`
- `Nhờ ràng buộc này, ta có thể giải quyết bài toán trong thời gian đa thức. Cụ`
- `thể hơn, ta sẽ đi vào bài toán 2-SAT:`

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
