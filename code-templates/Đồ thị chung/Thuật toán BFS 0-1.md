---
title: "Thuật toán BFS 0-1"
category: "Đồ thị chung"
source: "https://wiki.vnoi.info/algo/graph-theory/bfs-01"
source_markdown: ../../Đồ thị chung/Thuật toán BFS 0-1.md
code_blocks: 3
---

# Thuật toán BFS 0-1

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Cài đặt

```cpp
const int INF = 1e9;
const int MAXN = 2e6+5;

int n; // Số đỉnh của đồ thị
int D[MAXN], vis[MAXN];
vector<pair<int, int>> g[MAXN];  // first là đầu mút của cạnh, second là trọng số của cạnh 
deque<int> dq;

void BFS_01(int s){
    for(int i = 1; i <= n; i++){
        D[i] = INF;              // Khởi tạo
        vis[i] = 0;
    }
    D[s] = 0;
    dq.push_front(s);
    while(!dq.empty()){
        int u = dq.front();
        dq.pop_front();
        if(vis[u])continue;
        vis[u] = 1;             // Đánh dấu
        for(auto v: g[u]){                              
            if(D[v.first] > D[u] + v.second){              //
                D[v.first] = D[u] + v.second;              // Duyệt và sử lý các cạnh của u
                if(v.second == 1)dq.push_back(v.first);    //
                else dq.push_front(v.first);
            }
        }
    }
}
```

## Template 2 - Bài toán 1

```cpp
#include<bits/stdc++.h>
using namespace std;

const int MAXN = 2e3+5;
const int INF = 1e9+5;

int n, m, r, c, x, y;

char board[MAXN][MAXN];
int d[MAXN][MAXN];
int vis[MAXN][MAXN];

const pair<int, int> mv[4] = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};

bool in_bound(int a, int b){
    return 1 <= a && a <= n && 1 <= b && b <= m && board[a][b] == '.';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    cin >> n >> m >> r >> c >> x >> y;
    for(int i = 1; i <= n; i++){
        for(int j = 1; j <= m; j++){
            cin >> board[i][j];
            d[i][j] = INF;
        }
    }
    d[r][c] = 0;

    deque<pair<int, int>> dq;
    dq.push_back({r, c});
    while(!dq.empty()){
        pair<int, int> u = dq.front();
        dq.pop_front();
        if(vis[u.first][u.second])continue;
        vis[u.first][u.second] = 1;
        for(pair<int, int> v: mv){
            int nwx = v.first + u.first, nwy = v.second + u.second;
            int w;
            if(v == make_pair(0, -1))w = 1;
            else w = 0;
            if(in_bound(nwx, nwy) && d[nwx][nwy] > d[u.first][u.second] + w){
                d[nwx][nwy] = d[u.first][u.second] + w;
                if(w == 0)dq.push_front({nwx, nwy});
                else dq.push_back({nwx, nwy});
            }
        }
    }

    int ans = 0;
    for(int i = 1; i <= n; i++){
        for(int j = 1; j <= m; j++){
            int l = d[i][j], r = l + j - c;
            if(l <= x && r <= y)ans++;
        }
    }
    cout << ans;
}
```

## Template 3 - Bài toán 2

```cpp
#include<bits/stdc++.h>
using namespace std;

const int MAXN = 1e3+5;
const int INF = 1e9+5;

vector<pair<int, int>> g[MAXN*MAXN*2];
int d[MAXN*MAXN*2], vis[MAXN*MAXN*2];

int encode(int type, int i, int j) {    // mã hóa ô (i, j) của đồ thị type thành 1 số
    return (type-1)*MAXN*MAXN + i*MAXN + j;
}

void add_edge(int a, int b, int w) {
    g[a].push_back({b, w});
    g[b].push_back({a, w});
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n, m;
    cin >> n >> m;
    for(int i = 1; i <= n; i++){
        for(int j = 1; j <= m; j++){
            char x;
            cin >> x;
            d[encode(1, i, j)] = INF;
            d[encode(2, i, j)] = INF;
            if(x == '#')add_edge(encode(1, i, j), encode(2, i, j), 1);
            if(j > 1)add_edge(encode(1, i, j-1), encode(1, i, j), 0);
            if(i > 1)add_edge(encode(2, i-1, j), encode(2, i, j), 0);
        }
    }
    
    deque<int> dq;
    d[encode(1, 1, 1)] = 0;
    dq.push_front(encode(1, 1, 1));
    while(!dq.empty()){
        auto u = dq.front();
        if(u == encode(1, n, m)){
            cout << d[u];
            return 0;
        }
        dq.pop_front();
        if(vis[u])continue;;
        vis[u] = 1;
        for(pair<int, int> v: g[u]){
            if(d[v.first] > d[u] + v.second){
                d[v.first] = d[u] + v.second;
                if(!v.second)dq.push_front(v.first);
                else dq.push_back(v.first);
            }
        }
    }
    cout << "-1";
}
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/algo/graph-theory/bfs-01>)
- [Mở bản Markdown offline](<../../Đồ thị chung/Thuật toán BFS 0-1.md>)

Các tên bài toán hoặc bộ bài tập được nhắc trong nội dung:

- `Link nộp: Codeforces - Labyrinth`
- `Link nộp: Codeforces - Chamber of Secrets`
- `Đáp án của bài toán là đường đi ngắn nhất từ ô $(1, 1)$ trong đồ thị $1$ đến ô`
- `Codeforces - Three States`
- `Codeforces - Spiral Maximum`

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
