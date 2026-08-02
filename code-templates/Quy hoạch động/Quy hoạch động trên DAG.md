---
title: "Quy hoạch động trên DAG"
category: "Quy hoạch động"
source: "https://wiki.vnoi.info/vnoi-magazine/2023/shortest-path-dag"
source_markdown: ../../Quy hoạch động/Quy hoạch động trên DAG.md
code_blocks: 3
---

# Quy hoạch động trên DAG

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Thuật toán

```cpp
#include <iostream>
#include <algorithm>
#include <vector>

using namespace std;
const int N = 1e5 + 5;

// adj[u]: Lưu các đỉnh v mà có cung u->v, nếu có nhiều cung u->v thì lưu đỉnh v nhiều lần

int n, m;
vector < int > adj[N];
int nTopo, v[N];
bool vis[N];
int f[N];

void dfs(int u) {
  vis[u] = true;

  for (auto i: adj[u])
    if (!vis[i])
      dfs(i);

  v[++nTopo] = u;
}

int main() {
  cin >> n >> m;
  for (int i = 1; i <= m; ++i) {
    int u, v;
    cin >> u >> v;
    adj[u].emplace_back(v);
  }

  /* Sắp xếp topo */
  for (int i = 1; i <= n; ++i)
    if (!vis[i])
      dfs(i);

  // Sau khi dfs xong, ta được thứ tự trong v là thứ tự ngược topo
  reverse(v + 1, v + nTopo + 1);
  
  f[1] = 1;

  /* Qui hoạch động trên DAG */
  for (int i = 1; i <= n; ++i)
    for (auto j: adj[v[i]])
      f[j] += f[v[i]];

  // In đáp án
  for (int i = 1; i <= n; ++i)
    cout << f[i] << " ";
}
```

## Template 2 - Thuật toán

```cpp
#include <iostream>
#include <cstdio>
#include <vector>
#include <queue>

using namespace std;
using ll = long long;

constexpr int N = 2e5 + 5;
constexpr int M = 5e5;
constexpr ll mod = 998244353;
constexpr ll Inf = 1e17;

struct Edge {
  int u, v, w;
}
s1[M], s2[N];

int n, k, m;
int deg_1[N], deg_2[N];
ll d[N];
// adj[i] = đỉnh kề thông qua các cạnh loại 1
// nadj[i] = đỉnh kề thông qua các cạnh loại 2
vector < pair < int, int >> adj[N], nadj[N];

// Nhập dữ liệu
void Read() {
  cin >> n >> m >> k;
  for (int i = 1; i <= m; ++i) {
    cin >> s1[i].u >> s1[i].v >> s1[i].w;
    adj[s1[i].u].emplace_back(s1[i].v, i);
    adj[s1[i].v].emplace_back(s1[i].u, i);
  }

  for (int i = 1; i <= k; ++i) {
    s2[i].u = 1;
    cin >> s2[i].v >> s2[i].w;
    nadj[s2[i].u].emplace_back(s2[i].v, i);
    nadj[s2[i].v].emplace_back(s2[i].u, i);
  }
}

// Tính a ^ b % mod
ll Pow(ll a, ll b) {
  ll ans(1);

  for (; b; b >>= 1) {
    if (b & 1)
      ans = ans * a % mod;
    a = a * a % mod;
  }

  return ans;
}

// Thuật toán tìm đường đi ngắn nhất
// Kết quả trả về mảng d[], d[i] = đường đi ngắn nhất từ x đến i
void ShortestPath(int x) {
  // Bạn đọc vui lòng tự cài đặt lại thuật toán
}

// Thực hiện thuật toán
void Solve() {
  ll ans(1);
  ShortestPath(1);

  /* Dựng Shortest Path DAG */

  for (int i = 1; i <= m; ++i)
    if (d[s1[i].u] + s1[i].w == d[s1[i].v])
      ++deg_1[s1[i].v];
    else if (d[s1[i].v] + s1[i].w == d[s1[i].u])
    ++deg_1[s1[i].u] = 1;

  for (int i = 1; i <= k; ++i)
    if (d[s2[i].u] + s2[i].w == d[s2[i].v])
      ++deg_2[s2[i].v];
    else if (d[s2[i].v] + s2[i].w == d[s2[i].u])
    ++deg_2[s2[i].u];
  else
    ans = ans * 2 % mod; // Cạnh này không sinh cung

  /* Kết thúc dựng Shortest Path DAG */

  for (int i = 2; i <= n; ++i)
    if (deg_1[i] > 0)
      ans = ans * Pow(2, deg_2[i]) % mod;
    else if (deg_2[i] > 0)
    ans = ans * (Pow(2, deg_2[i]) - 1) % mod;

  cout << (ans + mod) % mod;
}

int32_t main() {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);
  Read();
  Solve();
}
```

## Template 3 - Thuật toán

```cpp
#include <iostream>
#include <cstdio>
#include <vector>
#include <cstring>
#include <algorithm>

using namespace std;
using ll = long long;

constexpr int N = 5e2 + 5;
constexpr ll Inf = 1e17;
// Mình tính cnt(i,j) trong hai modulo nguyên tố là 1e9+7 và 998244353
constexpr int mod[2] = {
  1000000007,
  998244353
};

inline void Add(int & x,
  const int & y,
    const int & mod) { // Chỉ là template cộng mod mà thôi
  x += y;
  if (x >= mod)
    x -= mod;
}

int n, m;

struct Edge {
  int u, v, w;
}
e[N * N];
int ans[N * N];

vector < pair < int, int >> adj[N];
vector < int > candidate;

ll d[N][N];
int cnt[N][N][2];
int mark, check[N];

// Thuật toán Dijkstra cổ điển
void Dijkstra(int x, ll d[N]) {
  ++mark;
  fill_n(d, N, Inf);
  d[x] = 0;
  cnt[x][x][0] = cnt[x][x][1] = 1;

  for (int i = 1; i <= n; ++i) {
    pair < ll, int > ans = {
      Inf,
      0
    };

    for (int j = 1; j <= n; ++j) // Thay vì dùng Hàng đợi ưu tiên, ta duyệt lại toàn bộ
      if (check[j] != mark && d[j] < ans.first)
        ans = {
          d[j],
          j
        };

    if (ans.first == Inf)
      break;

    check[ans.second] = mark;

    for (auto i: adj[ans.second])
      if (d[i.first] > ans.first + e[i.second].w) {
        d[i.first] = ans.first + e[i.second].w;
        cnt[x][i.first][0] = cnt[x][ans.second][0];
        cnt[x][i.first][1] = cnt[x][ans.second][1];
      }
    else if (d[i.first] == ans.first + e[i.second].w) {
      Add(cnt[x][i.first][0], cnt[x][ans.second][0], mod[0]);
      Add(cnt[x][i.first][1], cnt[x][ans.second][1], mod[1]);
    }
  }
}

// dfs để tìm tập "ứng cử viên"
void dfs(int v, int p, ll d[N]) {

  for (auto i: adj[v])
    if (i.first != p && d[i.first] == d[v] + e[i.second].w) {
      candidate.emplace_back(i.second);
      dfs(i.first, v, d);
    }
}

int32_t main() {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);

  cin >> n >> m;
  for (int i = 1; i <= m; ++i) {
    cin >> e[i].u >> e[i].v >> e[i].w;
    adj[e[i].u].emplace_back(e[i].v, i);
    adj[e[i].v].emplace_back(e[i].u, i);
  }

  // Thực hiện n lần Dijkstra và cho chạy thuật toán đếm đường đi ngắn nhất song song với Dijkstra
  for (int i = 1; i <= n; ++i)
    Dijkstra(i, d[i]);

  for (int i = 1; i <= n; ++i) {
    candidate.clear();

    dfs(i, -1, d[i]);

    for (auto j: candidate) {
      // Xác định chiều của cung
      int v = d[i][e[j].u] > d[i][e[j].v] ? e[j].u : e[j].v;
      int u = e[j].u + e[j].v - v;

      for (int t = 1; t <= n; ++t)
        if (d[i][u] + e[j].w + d[v][t] == d[i][t] && 1 ll * cnt[i][u][0] * cnt[v][t][0] % mod[0] == cnt[i][t][0] && 1 ll * cnt[i][u][1] * cnt[v][t][1] % mod[1] == cnt[i][t][1])
          ++ans[j];
    }
  }

  for (int i = 1; i <= m; ++i)
    cout << ans[i] / 2 << "\n"; // Vì mỗi cặp định được tính hai lần nên kết quả phải chia cho 2
}
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/vnoi-magazine/2023/shortest-path-dag>)
- [Mở bản Markdown offline](<../../Quy hoạch động/Quy hoạch động trên DAG.md>)

Các tên bài toán hoặc bộ bài tập được nhắc trong nội dung:

- `Link bài tập gốc: https://vjudge.net/problem/Gym-406204J`

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
