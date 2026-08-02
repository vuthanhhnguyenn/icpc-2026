---
title: "Quy hoạch động Chia để trị"
category: "Quy hoạch động"
source: "https://wiki.vnoi.info/algo/dp/dpdnc"
source_markdown: ../../Quy hoạch động/Quy hoạch động Chia để trị.md
code_blocks: 3
---

# Quy hoạch động Chia để trị

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Cài đặt

```cpp
int m, n;
vector<int> dp_before(n + 1), dp_cur(n + 1);

// hàm chi phí
int C(int l, int r);

// tính dp_cur[l], ..., dp_cur[r]
void compute(int l, int r, int optl, int optr) {
    if (l > r) return;

    int mid             = (l + r) >> 1;
    pair<int, int> best = { INT_MAX, -1 };

    // tính dp_cur[mid] và opt[i][mid] dựa vào dp_before và hàm chi phí
    for (int k = optl; k <= min(mid, optr); ++k) {
        best = min(best, { dp_before[k] + C(k, mid), k });
    }
    dp_cur[mid] = best.first;
    int opt     = best.second;

    // đệ quy để tính dp_cur[l..mid-1] và dp_cur[mid+1..r]
    compute(l, mid - 1, optl, opt);
    compute(mid + 1, r, opt, optr);
}

int solve() {
    for (int i = 0; i <= n; ++i)
        dp_before[i] = C(0, i);

    for (int i = 1; i < m; ++i) {
        compute(0, n, 0, n);
        dp_before = dp_cur;
    }

    return dp_before[n];
}
```

## Template 2 - Cài đặt

```cpp
#include <bits/stdc++.h>
using namespace std;

const int N = 1e6 + 9;
int n, m;
int a[N], b[N], c[N * 2];

int p[N];
int prf[N], suf[N];

int bit[N * 2];

int calcPos(int optl, int optr, int bi) {
    prf[optl - 1] = suf[optr + 1] = 0;
    for (int i = optl; i <= optr; ++i) prf[i] = prf[i - 1] + (a[i] > bi);
    for (int i = optr; i >= optl; --i) suf[i] = suf[i + 1] + (bi > a[i]);

    int pos = optl;
    for (int i = optl + 1; i <= optr; ++i)
        if (prf[pos - 1] + suf[pos] > prf[i - 1] + suf[i]) pos = i;
    return pos;
}
void compute(int l, int r, int optl, int optr) {
    if (l > r) return;

    int mid = (l + r) >> 1;
    p[mid]  = calcPos(optl, optr, b[mid]);

    compute(l, mid - 1, optl, p[mid]);
    compute(mid + 1, r, p[mid], optr);
}
void compress_c() {
    vector<int> tmp(c + 1, c + n + 1);
    sort(tmp.begin(), tmp.end());
    tmp.erase(unique(tmp.begin(), tmp.end()), tmp.end());
    for (int i = 1; i <= n; ++i)
        c[i] = lower_bound(tmp.begin(), tmp.end(), c[i]) - tmp.begin() + 1;
}
void upd(int p, int v) {
    for (; p; p ^= p & -p) bit[p] += v;
}
int get(int p) {
    int res = 0;
    for (; p <= n; p += p & -p) res += bit[p];
    return res;
}

long long solve() {
    cin >> n >> m;
    for (int i = 1; i <= n; ++i) cin >> a[i];
    for (int i = 1; i <= m; ++i) cin >> b[i];
    a[n + 1] = INT_MAX;
    sort(b + 1, b + m + 1);
    compute(1, m, 1, n + 1);

    // dựng mảng c từ mảng a, b và p
    for (int i = 1, j = 1, sz = 0; i <= n + 1; ++i) {
        while (j <= m && p[j] == i) c[++sz] = b[j++];
        if (i <= n) c[++sz] = a[i];
    }
    n += m;
    compress_c();

    fill(bit + 1, bit + n + 1, 0);
    long long res = 0;
    for (int i = 1; i <= n; ++i) {
        res += get(c[i] + 1);
        upd(c[i], 1);
    }
    return res;
}

int main() {
    int test;
    cin >> test;
    while (test--) {
        cout << solve() << '\n';
    }
}
```

## Template 3 - Cài đặt

```cpp
#include <bits/stdc++.h>
using namespace std;

const int N = 1e5 + 9;
int n, k;
int w[N], prf1[N];
long long prf2[N];
vector<long long> dp_before, dp_cur;

long long C(int l, int r) {
    return (prf2[r] - prf2[l - 1]) - 1LL * l * (prf1[r] - prf1[l - 1]);
}
void compute(int l, int r, int optl, int optr) {
    if (l > r) return;

    int mid                   = (l + r) >> 1;
    pair<long long, int> best = { LONG_LONG_MAX, -1 };

    for (int i = optl; i <= min(mid, optr); ++i) {
        best = min(best, { dp_before[i] + C(i + 1, mid), i });
    }
    dp_cur[mid] = best.first;
    int opt     = best.second;

    compute(l, mid - 1, optl, opt);
    compute(mid + 1, r, opt, optr);
}

int main() {
    cin >> n >> k;
    for (int i = 1; i <= n; ++i) {
        cin >> w[i];
        prf1[i] = prf1[i - 1] + w[i];
        prf2[i] = prf2[i - 1] + w[i] * i;
    }

    dp_before.assign(n + 1, LONG_LONG_MAX / 2);
    dp_before[0] = 0;
    dp_cur.resize(n + 1);
    for (int i = 1; i <= k; ++i) {
        compute(i, n, i - 1, n - 1);
        dp_before.swap(dp_cur);
    }

    cout << dp_before[n];
    return 0;
}
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/algo/dp/dpdnc>)
- [Mở bản Markdown offline](<../../Quy hoạch động/Quy hoạch động Chia để trị.md>)

Các tên bài toán hoặc bộ bài tập được nhắc trong nội dung:

- `Codeforces - 321E (Ciel and Gondolas)`
- `Codeforces - 834D (The Bakery)`
- `Codeforces - 868F (Yet Another Minimization Problem)`
- `Atcoder - ARC067D (Yakiniku Restaurants)`

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
