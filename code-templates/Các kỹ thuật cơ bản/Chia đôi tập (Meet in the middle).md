---
title: "Chia đôi tập (Meet in the middle)"
category: "Các kỹ thuật cơ bản"
source: "https://wiki.vnoi.info/algo/basic/meet-in-the-middle.md"
source_markdown: ../../Các kỹ thuật cơ bản/Chia đôi tập (Meet in the middle).md
code_blocks: 8
---

# Chia đôi tập (Meet in the middle)

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Cài đặt

```cpp
long long cnt;
// quay lui đến phần tử thứ i
// trong i-1 phần tử đầu, tổng các t[i] trong tập là sum
void Try(int i, int sum) {
    // tiếp tục quay lui với tập có sum > x là không cần thiết
    if (sum > x) return;

    if (i > n) {
        if (sum == x) ++cnt;
    }
    else {
        // không lấy phần tử thứ i
        Try(i + 1, sum);
        // lấy phần tử thứ i
        Try(i + 1, sum + t[i]);
    }
}
long long solve() {
    cnt = 0;
    Try(1, 0);
    return cnt;
}
```

## Template 2 - Cài đặt (sử dụng tìm kiếm nhị phân)

```cpp
#include <bits/stdc++.h>
using namespace std;
const int N = 40 + 2;
int n, x;
int t[N];
vector<int> A, B;

void TryX(int i, int sum) {
    if (sum > x) return;

    if (i > n / 2) A.push_back(sum);
    else {
        TryX(i + 1, sum);
        TryX(i + 1, sum + t[i]);
    }
}
void TryY(int i, int sum) {
    if (sum > x) return;

    if (i > n) B.push_back(sum);
    else {
        TryY(i + 1, sum);
        TryY(i + 1, sum + t[i]);
    }
}

int main() {
    cin >> n >> x;
    for (int i = 1; i <= n; ++i) cin >> t[i];

    // Quay lui 2 tập X và Y
    TryX(1, 0);
    TryY(n / 2 + 1, 0);

    // Sắp xếp mảng B
    sort(B.begin(), B.end());

    // Lặp qua mảng A và tìm kiếm nhị phân:
    // - Đếm số lượng phần tử trong B có giá trị bằng x - A[i]
    long long cnt = 0;
    for (int sum : A) {
        cnt += upper_bound(B.begin(), B.end(), x - sum)
             - lower_bound(B.begin(), B.end(), x - sum);
    }
    cout << cnt << '\n';
}
```

## Template 3 - Cài đặt (sử dụng kỹ thuật hai con trỏ)

```cpp
    // Quay lui 2 tập X và Y
    TryX(1, 0);
    TryY(n / 2 + 1, 0);

    // Sắp xếp mảng A và B
    sort(A.begin(), A.end(), greater<int>());
    sort(B.begin(), B.end());

    // Sử dụng kỹ thuật 2 con trỏ
    long long cnt = 0;
    for (int i = 0, j1 = 0, j2 = 0; i < A.size(); ++i) {
        int s = x - A[i]; // cần đếm lượng B[j] thoả B[j] = s
        while (j1 < B.size() && B[j1] < s) ++j1;
        while (j2 < B.size() && B[j2] <= s) ++j2;
        cnt += j2 - j1;
    }
    cout << cnt << '\n';
```

## Template 4 - Cài đặt

```cpp
#include <bits/stdc++.h>
using namespace std;
const int N = 40 + 2, MaxSize = (1 << 20) + 10;
int n, m;
int w[N], v[N];

long long sumVA[MaxSize];
int sumWA[MaxSize];
int sizeA;

pair<int, long long> B[MaxSize];
int sizeB;
int sumWB[MaxSize];
long long maxSumVB[MaxSize];

void TryX(int i, int sumW, long long sumV) {
    if (sumW > m) return;
    if (i > n / 2) {
        ++sizeA;
        sumWA[sizeA] = sumW;
        sumVA[sizeA] = sumV;
        return;
    }
    TryX(i + 1, sumW, sumV);
    TryX(i + 1, sumW + w[i], sumV + v[i]);
}

void TryY(int i, int sumW, long long sumV) {
    if (sumW > m) return;
    if (i > n) {
        ++sizeB;
        B[sizeB].first  = sumW;
        B[sizeB].second = sumV;
        return;
    }
    TryY(i + 1, sumW, sumV);
    TryY(i + 1, sumW + w[i], sumV + v[i]);
}

int main() {
    cin >> n >> m;
    for (int i = 1; i <= n; ++i) cin >> w[i] >> v[i];

    TryX(1, 0, 0);
    TryY(n / 2 + 1, 0, 0);
    sort(B + 1, B + sizeB + 1);
    for (int i = 1; i <= sizeB; ++i) {
        sumWB[i]    = B[i].first;
        maxSumVB[i] = max(maxSumVB[i - 1], B[i].second);
    }

    long long maxValue = 0;
    for (int i = 1; i <= sizeA; ++i) {
        int j    = upper_bound(sumWB + 1, sumWB + sizeB + 1, m - sumWA[i]) - sumWB - 1;
        maxValue = max(maxValue, sumVA[i] + maxSumVB[j]);
    }
    cout << maxValue;
}
```

## Template 5 - Cài đặt

```cpp
for (int j = 0; j < n; ++j) {
    int smaller = 0, bigger = 0;
    for (int i = 0; i < j; ++i) {
        if (a[i] < a[j]) ++smaller;
    }
    for (int k = j + 1; k < n; ++k) {
        if (a[k] > a[j]) ++bigger;
    }
    answer += smaller * bigger;
}
```

## Template 6 - Ý tưởng

```cpp
for (int i = 1; i <= n; ++i)
    for (int j = i + 1; j <= n; ++j)
        for (int k = j + 1; k <= n; ++k)
            for (int l = k + 1; l <= n; ++l)
                if (a[i] + a[j] + a[k] + a[l] == x) { ... }
```

## Template 7 - Cài đặt

```cpp
#include <bits/stdc++.h>
using namespace std;
const int N = 1000 + 3;
int n, x;
int a[N];

int main() {
    cin >> n >> x;
    for (int i = 1; i <= n; ++i) cin >> a[i];

    // preprocess
    map<int, pair<int, int>> mp;
    for (int i = 1; i <= n; ++i)
        for (int j = i + 1; j <= n; ++j)
            mp[a[i] + a[j]] = make_pair(i, j);

    // solve
    for (int i = 1; i <= n; ++i)
        for (int j = i + 1; j <= n; ++j) {
            // thay vì 2 vòng for, bây giờ ta chỉ cần
            // truy vấn trên std::map
            int X = x - a[i] - a[j];
            if (mp.count(X)) {
                pair<int, int> arr = mp[X];
                if (j < arr.first) {
                    cout << i << ' ' << j << ' ' << arr.first << ' ' << arr.second;
                    return 0;
                }
            }
        }

    cout << "IMPOSSIBLE";
}
```

## Template 8 - Cài đặt

```cpp
#include <bits/stdc++.h>
using namespace std;

const int N = 100 + 2;
int n;
int c[N];
vector<int> g[2][N];

int cntbit[16];
void init() {
    for (int msk = 1; msk < 16; ++msk) {
        cntbit[msk] = cntbit[msk >> 1] + (msk & 1);
    }
}

void readData() {
    cin >> n;
    map<string, int> artist;
    for (int i = 1; i <= n; ++i) {
        string name;
        cin >> name;
        c[i] = artist.count(name) ? artist[name] : (artist[name] = artist.size() + 1);

        int k, to;
        cin >> k;
        while (k--) {
            cin >> to;
            g[0][i].push_back(to);
            g[1][to].push_back(i);
        }
    }
}

vector<int> getAns(vector<int> res) {
    set<int> s;
    for (int u : res) s.insert(c[u]);

    for (int v0 : g[0][res.back()]) {
        if (s.count(c[v0])) continue;
        s.insert(c[v0]);
        for (int v1 : g[0][v0]) {
            if (s.count(c[v1])) continue;
            s.insert(c[v1]);
            for (int v2 : g[0][v1]) {
                if (s.count(c[v2])) continue;
                s.insert(c[v2]);
                for (int v3 : g[0][v2]) {
                    if (s.count(c[v3])) continue;

                    res.push_back(v0);
                    res.push_back(v1);
                    res.push_back(v2);
                    res.push_back(v3);
                    return res;
                }
                s.erase(c[v2]);
            }
            s.erase(c[v1]);
        }
        s.erase(c[v0]);
    }
    return {};
}

int cnt[N * N * N * N];
int getHash(const array<int, 4> &a, int msk) {
    int hsh = 0;
    for (int i = 0; i < 4; ++i) {
        if (msk >> i & 1) hsh = hsh * N + c[a[i]];
    }
    return hsh;
}
vector<int> solve(int u) {
    vector<int> sav(1, 0);

    for (int v0 : g[0][u]) {
        if (c[v0] == c[u]) continue;
        for (int v1 : g[0][v0]) {
            if (c[v1] == c[v0] || c[v1] == c[u]) continue;
            for (int v2 : g[0][v1]) {
                if (c[v2] == c[v1] || c[v2] == c[v0] || c[v2] == c[u]) continue;
                for (int v3 : g[0][v2]) {
                    if (c[v3] == c[v2] || c[v3] == c[v1] || c[v3] == c[v0] || c[v3] == c[u]) continue;

                    array<int, 4> a = { c[v0], c[v1], c[v2], c[v3] };
                    sort(a.begin(), a.end());
                    for (int msk = 0; msk < 16; ++msk) {
                        int hsh = getHash(a, msk);
                        ++cnt[hsh];
                        sav.push_back(hsh);
                    }
                }
            }
        }
    }

    for (int v0 : g[1][u]) {
        if (c[v0] == c[u]) continue;
        for (int v1 : g[1][v0]) {
            if (c[v1] == c[v0] || c[v1] == c[u]) continue;
            for (int v2 : g[1][v1]) {
                if (c[v2] == c[v1] || c[v2] == c[v0] || c[v2] == c[u]) continue;
                for (int v3 : g[1][v2]) {
                    if (c[v3] == c[v2] || c[v3] == c[v1] || c[v3] == c[v0] || c[v3] == c[u]) continue;

                    array<int, 4> a = { c[v0], c[v1], c[v2], c[v3] };
                    sort(a.begin(), a.end());
                    int sum = 0;
                    for (int msk = 0; msk < 16; ++msk) {
                        int hsh = getHash(a, msk);
                        sum += cnt[hsh] * (cntbit[msk] & 1 ? -1 : 1);
                    }
                    if (sum > 0) {
                        vector<int> res = { v3, v2, v1, v0, u };
                        return getAns(res);
                    }
                }
            }
        }
    }

    for (int x : sav) cnt[x] = 0;
    return vector<int>();
}

void solve() {
    for (int i = 1; i <= n; ++i) {
        vector<int> vec = solve(i);
        if (!vec.empty()) {
            for (int x : vec) cout << x << ' ';
            return;
        }
    }
    cout << "fail";
}

int main() {
    init();
    readData();
    solve();
}
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/algo/basic/meet-in-the-middle.md>)
- [Mở bản Markdown offline](<../../Các kỹ thuật cơ bản/Chia đôi tập (Meet in the middle).md>)

Các tên bài toán hoặc bộ bài tập được nhắc trong nội dung:

- `VNOJ - Chia vàng`
- `VNOJ - Phân tập`
- `VNOJ - Bipalindrome`
- `Codeforces - 888E (Maximum Subsequence)`
- `Codeforces - 1006F (Xor-Paths)`
- `Codeforces - 995E (Number Clicker)`
- `Atcoder - ARC135F (Delete 1, 4, 7, ...)`

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
