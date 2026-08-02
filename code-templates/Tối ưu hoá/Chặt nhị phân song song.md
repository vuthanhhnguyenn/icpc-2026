---
title: "Chặt nhị phân song song"
category: "Tối ưu hoá"
source: "https://wiki.vnoi.info/algo/search/parallel-binary-search"
source_markdown: ../../Tối ưu hoá/Chặt nhị phân song song.md
code_blocks: 3
---

# Chặt nhị phân song song

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Ngây thơ

```cpp
#define For(i, a, b) for (int i = a; i <= b; ++i)

int n, m, k;
int owner[N], req[N], L[N], R[N], A[N], l[N], r[N];
vector<int> pos[N];
BIT bit;

void update_info(int i, int d) {
    if (L[i] <= R[i]) {
        bit.add(L[i], R[i], d * A[i]);
    }
    else {
        bit.add(L[i], m, d * A[i]);
        bit.add(1, R[i], d * A[i]);
    }
}

bool check(int o, int k) {
    For(i, 1, k) {
        update_info(i, 1);
    }
    long long cnt = 0;
    for (int i : pos[o]) {
        cnt += bit.get(i);
        cnt = min(cnt, (long long)req[o] + 1);
    }
    For(i, 1, k) {
        update_info(i, -1);
    }
    return cnt >= req[o];
}

int main() {
    cin >> n >> m;
    For(i, 1, m) cin >> owner[i];
    For(i, 1, n) cin >> req[i];

    cin >> k;
    For(i, 1, k) cin >> L[i] >> R[i] >> A[i];

    For(i, 1, n) {
        l[i] = 0, r[i] = k + 1;
    }
    For(i, 1, m) {
        pos[owner[i]].push_back(i);
    }

    bit.makeBIT(m);
    For(i, 1, n) {
        int l = 0, r = k + 1;
        while (l < r) {
            int g = (l + r) / 2;
            if (check(i, g)) r = g;
            else l = g + 1;
        }
        if (r > k) cout << "NIE\n";
        else cout << r << "\n";
    }

    return 0;
}
```

## Template 2 - Cài đặt

```cpp
int owner[N], req[N], L[N], R[N], A[N], l[N], r[N];
vector<int> pos[N];
BIT bit;

bool check(int o) {
    long long cnt = 0;
    for (int i : pos[o]) {
        cnt += bit.get(i);
        cnt = min(cnt, (long long)req[o] + 1);
    }
    return cnt >= req[o];
}

int main() {
    int n, m; cin >> n >> m;
    For(i, 1, m) cin >> owner[i];
    For(i, 1, n) cin >> req[i];

    int k; cin >> k;
    For(i, 1, k) {
        cin >> L[i] >> R[i] >> A[i];
    }

    For(i, 1, n) {
        l[i] = 0, r[i] = k + 1;
    }
    For(i, 1, m) {
        pos[owner[i]].push_back(i);
    }

    int processing = 1;
    vector<vector<int>> queries;
    while (processing) {
        processing = 0;

        queries.assign(k + 5, vector<int>(0));
        bit.makeBIT(m);

        For(o, 1, n) {
            if (l[o] >= r[o]) continue;
            processing = 1;
            queries[(l[o] + r[o]) / 2].push_back(o);
        }

        For(ki, 0, k) {
            if (ki) {
                if (L[ki] <= R[ki]) {
                    bit.add(L[ki], R[ki], A[ki]);
                }
                else {
                    bit.add(L[ki], m, A[ki]);
                    bit.add(1, R[ki], A[ki]);
                }
            }
            for (int o : queries[ki]) {
                if (check(o)) r[o] = ki;
                else l[o] = ki + 1;
            }
        }

        queries.clear();
        bit.clear();
    }

    For(o, 1, n) {
        if (r[o] <= k) cout << r[o] << "\n";
        else cout << "NIE\n";
    }

    return 0;
}
```

## Template 3 - Cài đặt

```cpp
p = 0;
update(t):
    while (p < t) update_info(++p, +1);
    while (p > t) update_info(p--, -1);

solve(s, l, r):
    if (l == r):
        for each i in s: ans[i] = l;
        return;
            
    mid = (l + r) / 2;
    update(mid);
    for each i in s:
        if (count(i) >= require[i]):
            add i to left_set;
        else:
            add i to right_set;
    s.clear();
    solve(left_set, l, mid);
    solve(right_set, mid + 1, r);
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/algo/search/parallel-binary-search>)
- [Mở bản Markdown offline](<../../Tối ưu hoá/Chặt nhị phân song song.md>)

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
