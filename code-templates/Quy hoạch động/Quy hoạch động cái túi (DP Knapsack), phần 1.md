---
title: "Quy hoạch động cái túi (DP Knapsack), phần 1"
category: "Quy hoạch động"
source: "https://wiki.vnoi.info/algo/dp/dp-knapsack-1"
source_markdown: ../../Quy hoạch động/Quy hoạch động cái túi (DP Knapsack), phần 1.md
code_blocks: 12
---

# Quy hoạch động cái túi (DP Knapsack), phần 1

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Cài đặt

```cpp
using ll = long long;

bool ready[110][100010];
ll dp[110][100010], w[110], v[110];

ll solve (int i, int j) {
    if (i == 0)
        return (j == 0 ? 0 : LLONG_MIN);
    if (ready[i][j]) return dp[i][j];

    ready[i][j] = 1, dp[i][j] = solve(i - 1, j);
    if (j >= w[i] && solve(i - 1, j - w[i]) != LLONG_MIN)
        dp[i][j] = max(dp[i][j], solve(i - 1, j - w[i]) + v[i]);
    return dp[i][j];
}
```

## Template 2 - Cài đặt

```cpp
// khởi tạo bảng dp & trường hợp cơ sở
for (int i = 0; i <= n; i++)
    fill(dp[i], dp[i] + C + 1, LLONG_MIN);
dp[0][0] = 0;

// tính giá trị cho mọi trạng thái
for (int i = 1; i <= n; i++) {
    for (int j = 0; j <= C; j++) {
        dp[i][j] = dp[i - 1][j];
        if (j >= w[i] && dp[i - 1][j - w[i]] != LLONG_MIN)
            dp[i][j] = max(dp[i][j], dp[i - 1][j - w[i]] + v[i]);
    }
}

// tính đáp án cuối cùng
cout << *max_element(dp[n], dp[n] + C + 1);
```

## Template 3 - Sử dụng mảng $2C$ phần tử

```cpp
for (int i = 0; i < 2; i++)
    fill(dp[i], dp[i] + C + 1, LLONG_MIN);
dp[0][0] = 0;

for (int i = 1; i <= n; i++) {
    int t = i & 1;
    for (int j = 0; j <= C; j++) {
        dp[t][j] = dp[t ^ 1][j];
        if (j >= w[i] && dp[t ^ 1][j - w[i]] != LLONG_MIN)
            dp[t][j] = max(dp[t][j], dp[t ^ 1][j - w[i]] + v[i]);
    }
}

cout << *max_element(dp[n & 1], dp[n & 1] + C + 1);
```

## Template 4 - Sử dụng mảng $C$ phần tử

```cpp
fill(dp, dp + C + 1, LLONG_MIN);
dp[0] = 0; // trường hợp cơ sở

for (int i = 1; i <= n; i++)
    for (int j = C; j >= w[i]; j--)
        if (dp[j - w[i]] != LLONG_MIN)
            dp[j] = max(dp[j], dp[j - w[i]] + v[i]);
cout << *max_element(dp, dp + C + 1);
```

## Template 5 - Cài đặt

```cpp
dp[0] = 1;
for (int i = 1; i <= n; i++)
    for (int j = C; j >= w[i]; j--)
        dp[j] += dp[j - w[i]]; // thêm modulo khi cần
cout << dp[C];
```

## Template 6 - Tối ưu 1

```cpp
bitset<2'000'001> exist;
exist.set(0); // gán exsit[0] = 1, trường hợp cơ sở
for (int u : w)
    exist |= (exist << u);
cout << exist[C];
```

## Template 7 - Tối ưu 2

```cpp
// chuẩn bị mảng thống kê
for (int u : components) cnt[u]++;
exist.set(0);
         
for (int i = 1; i <= S; i++) {
    if (!cnt[i]) continue;
    int delta = (cnt[i] - 1) / 2;
    cnt[i] -= (delta * 2);
    if (i * 2 <= S) cnt[i * 2] += delta;
    for (int j = 0; j < cnt[i]; j++) exist |= (exist << i);
}
```

## Template 8 - Bỏ phần tử với bài toán đếm

```cpp
for (int j = C; j >= weight; j--)
    dp[j] += dp[j - weight]; // thêm modulo khi cần
```

## Template 9 - Bỏ phần tử với bài toán đếm

```cpp
for (int j = weight; j <= C; j++)
    dp[j] -= dp[j - weight]; // thêm modulo khi cần
```

## Template 10 - Lời giải quy về quy hoạch động cái túi kinh điển

```cpp
#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using ld = long double;
using pl = pair<ll,ll>;
using pii = pair<int,int>;
using tpl = tuple<int,int,int>;

#define all(a) a.begin(), a.end()
#define filter(a) a.erase(unique(all(a)), a.end())

const int mn = 1e5 + 5;
ll V[mn], W[mn], K[mn], dp[2020], used[2020];

int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int S, n; cin >> S >> n;
    for (int i = 1; i <= n; i++) cin >> V[i] >> W[i] >> K[i];

    vector<int> ord(n);
    iota(ord.begin(), ord.end(), 1);
    sort(all(ord), [&] (int a, int b) { return V[a] > V[b]; });

    int t = 0, counter = 0;
    for (int i : ord) {
        for (int iter = 0; iter < K[i]; iter++) {
            if (used[W[i]] * W[i] > S) break;
            for (int j = S; j >= W[i]; j--)
                dp[j] = max(dp[j], dp[j - W[i]] + V[i]);
            used[W[i]]++;
        }
    }
    cout << dp[S];

    return 0;
}
```

## Template 11 - Lời giải sử dụng deque trick

```cpp
#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using ld = long double;
using pl = pair<ll,ll>;
using pii = pair<int,int>;
using tpl = tuple<int,int,int>;

#define all(a) a.begin(), a.end()
#define filter(a) a.erase(unique(all(a)), a.end())

const int mn = 1e5 + 5;
ll V[mn], W[mn], K[mn], dp[2][2020], used[2020];

struct dqTrick {
    deque<ll> dq;

    void push (ll x) {
        while (dq.size() && dq.back() < x) dq.pop_back();
        dq.push_back(x);
    }

    void pop (ll x) {
        if (dq.size() && dq.front() == x) dq.pop_front();
    }

    ll best() { return (dq.empty() ? LLONG_MIN : dq.front()); }
};

int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int S, n; cin >> S >> n;
    for (int i = 1; i <= n; i++) cin >> V[i] >> W[i] >> K[i];

    vector<int> ord(n);
    iota(ord.begin(), ord.end(), 1);
    sort(all(ord), [&] (int a, int b) { return V[a] > V[b]; });

    int t = 0;
    for (int i : ord) {
        if (used[W[i]] * W[i] > S) continue;
        vector<dqTrick> opt(W[i]);
        for (int j = 0; j <= S; j++) {
            int R = j % W[i], D = j / W[i];
            opt[R].push(dp[t ^ 1][j] - D * V[i]);
            if (j >= W[i] * (K[i] + 1))
                opt[R].pop(dp[t ^ 1][j - W[i] * (K[i] + 1)] - (D - K[i] - 1) * V[i]);

            dp[t][j] = opt[R].best() + D * V[i];
        }
        t ^= 1, used[W[i]] += K[i];
    }
    cout << dp[t ^ 1][S];

    return 0;
}
```

## Template 12 - Cài đặt

```cpp
#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using ld = long double;
using pl = pair<ll,ll>;
using pii = pair<int,int>;
using tpl = tuple<int,int,int>;

#define all(a) a.begin(), a.end()
#define filter(a) a.erase(unique(all(a)), a.end())

const int mn = 1e6 + 6;
bool vis[mn];
int p[mn], n, k;

namespace solveMin {
    bitset<mn> exist;
    int cnt[mn];

    int solve (const vector<int> &components) {
        for (int u : components) cnt[u]++;
        exist.set(0);
        
        for (int i = 1; i <= n; i++) {
            if (!cnt[i]) continue;
            int merged = (cnt[i] - 1) >> 1;
            cnt[i] -= (merged << 1);
            if ((i << 1) <= n) cnt[i << 1] += merged;
            for (int j = 0; j < cnt[i]; j++) exist |= (exist << i);
        }

        return k + (exist[k] == 0);
    }
};

namespace solveMax {
    int solve (const vector<int> &components) {
        vector<int> cnt(3);
        for (int u : components)
            cnt[2] += u >> 1, cnt[1] += u & 1;

        int pickTwo = min(cnt[2], k);
        return (pickTwo << 1) + min(cnt[1], k - pickTwo);
    }
};

int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    cin >> n >> k;
    for (int i = 1; i <= n; i++) cin >> p[i];

    // thực hiện DFS khử đệ quy trên đồ thị hàm
    vector<int> components;
    for (int i = 1; i <= n; i++) {
        if (vis[i]) continue;
        int counter = 0;
        for (int node = i; !vis[node]; node = p[node]) counter++, vis[node] = 1;
        components.push_back(counter);
    }

    cout << solveMin::solve(components) << " "
         << solveMax::solve(components) << "\n";

    return 0;
}
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/algo/dp/dp-knapsack-1>)
- [Mở bản Markdown offline](<../../Quy hoạch động/Quy hoạch động cái túi (DP Knapsack), phần 1.md>)

Các tên bài toán hoặc bộ bài tập được nhắc trong nội dung:

- `Giả sử ta cần xử lý bài toán Subset Sum theo dạng "online" với ba loại truy vấn`
- `ảnh hưởng đến kết quả bài toán, do đó, ta giả sử phần tử cần bỏ cũng là phần tử`
- `Đối với các bài toán đếm liên quan đến Subset Sum, ta thường được yêu`
- `Ta sẽ lần lượt giải quyết từng yêu cầu của bài toán, bắt đầu với yêu cầu cực`
- `Đối với bài toán cực tiểu hóa, ta lại dùng ý tưởng tham lam nhưng lần này, ta`
- `Để kiểm tra trường hợp, ta lại quy bài toán đồ thị thành bài toán cái túi: mỗi`

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
