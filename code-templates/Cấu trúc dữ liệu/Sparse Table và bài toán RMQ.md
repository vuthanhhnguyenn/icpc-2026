---
title: "Sparse Table và bài toán RMQ"
category: "Cấu trúc dữ liệu"
source: "https://wiki.vnoi.info/algo/data-structures/rmq"
source_markdown: ../../Cấu trúc dữ liệu/Sparse Table và bài toán RMQ.md
code_blocks: 10
---

# Sparse Table và bài toán RMQ

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Giới thiệu

```cpp
int lg2[N];
void BuildLog2Array() {
    lg2[1] = 0;
    for (int i = 2; i < N; ++i)
        lg2[i] = lg2[i / 2] + 1;
}
```

## Template 2 - Thuật toán ngây thơ

```cpp
int a[N];
int queryMin(int l, int r) {
    int mi = INT_MAX;
    for (int i = l; i <= r; ++i) {
        mi = min(mi, a[i]);
    }
    return mi;
}
```

## Template 3 - Thuật toán tối ưu 1.1

```cpp
int a[N], a2[N];
void preprocess() {
    for (int i = 1; i + 1 <= n; ++i) {
        a2[i] = min(a[i], a[i + 1]);
    }
}
int queryMin(int l, int r) {
    int len = r - l + 1;
    if (len == 1) return a[l];

    int mi = INT_MAX;
    for (int i = l; i + 1 <= r; i += 2) {
        mi = min(mi, a2[i]);
    }
    // khi kết thúc vòng lặp phía trên, có thể còn 1 số phần tử chưa được xét
    // ví dụ [l, r] = [1, 5], ta chỉ mới xét a[1...4] chứ chưa xét a[5]
    // nhận xét: lượng phần tử chưa xét nhỏ hơn 2
    //           vậy nên ta chỉ cần xét thêm a[r - 1] và a[r]
    //           (sức mạnh của tính chất Idempotence bắt đầu tại đây)
    mi = min(mi, a2[r - 1]);
    return mi;
}
```

## Template 4 - Thuật toán tối ưu 1.2

```cpp
int a[N], a2[N], a4[N];
void preprocess() {
    for (int i = 1; i + 1 <= n; ++i) {
        a2[i] = min(a[i], a[i + 1]);
    }
    for (int i = 1; i + 3 <= n; ++i) {
        a4[i] = min(a2[i], a2[i + 2]);
    }
}
int queryMin(int l, int r) {
    int len = r - l + 1;
    if (len == 1) return a[l];
    if (len < 4) {
        return min(a2[l], a2[r - 1]);
        // dòng này hợp lý bởi vì chắc chắn 2 đoạn [l, l + 1] và [r - 1, r] sẽ giao nhau (vì 2 + 2 > len)
    }

    int mi = INT_MAX;
    for (int i = l; i + 3 <= r; i += 4) {
        mi = min(mi, a4[i]);
    }
    mi = min(mi, a4[r - 3]);
    return mi;
}
```

## Template 5 - Thuật toán tối ưu 1.3

```cpp
int a[N], a2[N], a4[N], a8[N];
void preprocess() {
    for (int i = 1; i + 1 <= n; ++i) {
        a2[i] = min(a[i], a[i + 1]);
    }
    for (int i = 1; i + 3 <= n; ++i) {
        a4[i] = min(a2[i], a2[i + 2]);
    }
    for (int i = 1; i + 7 <= n; ++i) {
        a8[i] = min(a4[i], a4[i + 4]);
    }
}
int queryMin(int l, int r) {
    int len = r - l + 1;
    if (len == 1) return a[l];
    if (len < 4) return min(a2[l], a2[r - 1]);
    if (len < 8) return min(a4[l], a4[r - 3]);

    int mi = INT_MAX;
    for (int i = l; i + 7 <= r; i += 8) {
        mi = min(mi, a8[i]);
    }
    mi = min(mi, a8[r - 7]);
    return mi;
}
```

## Template 6 - Thuật toán tối ưu 2

```cpp
// LG là số lớn nhất thoả 2^LG < N
// ví dụ: N = 10^5 thì LG = 16 vì 2^16 = 65536
int a[N], st[LG + 1][N];
void preprocess() {
    for (int i = 1; i <= n; ++i) st[0][i] = a[i];
    for (int j = 1; j <= LG; ++j)
        for (int i = 1; i + (1 << j) - 1 <= n; ++i)
            st[j][i] = min(st[j - 1][i], st[j - 1][i + (1 << (j - 1))]);
}
int queryMin(int l, int r) {
    int k = __lg(r - l + 1);
    return min(st[k][l], st[k][r - (1 << k) + 1]);
}
```

## Template 7 - Cài đặt

```cpp
// LG là số lớn nhất thoả 2^LG < N
// ví dụ: N = 10^5 thì LG = 16 vì 2^16 = 65536
int a[N], st[LG + 1][N];
void preprocess() {
    for (int i = 1; i <= n; ++i) st[0][i] = a[i];
    for (int j = 1; j <= LG; ++j)
        for (int i = 1; i + (1 << j) - 1 <= n; ++i)
            st[j][i] = st[j - 1][i] + st[j - 1][i + (1 << (j - 1))];
}
int querySum(int l, int r) {
    int len = r - l + 1;
    int sum = 0;
    for (int j = 0; (1 << j) <= len; ++j)
        if (len >> j & 1) {
            sum = sum + st[j][l];
            l = l + (1 << j);
        }
    return sum;
}
```

## Template 8 - Sparse Table 2D

```cpp
int a[M][N], st[LGM + 1][M][LGN + 1][N];
void preprocess() {
    for (int k = 0; k <= LGM; ++k) {
        for (int i = 1; i + (1 << k) - 1 <= m; ++i) {
            for (int l = 0; l <= LGN; ++l) {
                for (int j = 1; j + (1 << l) - 1 <= n; ++j) {
                    if (k == 0) {
                        if (l == 0) {
                            st[0][i][0][j] = a[i][j];
                        }
                        else {
                            st[0][i][l][j] = min(st[0][i][l - 1][j], st[0][i][l - 1][j + (1 << (l - 1))]);
                        }
                    }
                    else {
                        st[k][i][l][j] = min(st[k - 1][i][l][j], st[k - 1][i + (1 << (k - 1))][l][j]);
                    }
                }
            }
        }
    }
}
```

## Template 9 - Sparse Table 2D

```cpp
int getMin(int x, int y, int a, int b) {
    int k = __lg(a - x + 1);
    int l = __lg(b - y + 1);
    return min({ st[k][x][l][y],
                 st[k][x][l][b - (1 << l) + 1],
                 st[k][a - (1 << k) + 1][l][y],
                 st[k][a - (1 << k) + 1][l][b - (1 << l) + 1] });
```

## Template 10 - Cài đặt

```cpp
#include <bits/stdc++.h>
using namespace std;

const int N = 1000 + 3, LG = 9;
int m, n;
int a[N][N];

int prf[N][N];
int st[LG + 1][N][LG + 1][N];
void preprocess() {
    for (int i = 1; i <= m; ++i) {
        for (int j = 1; j <= n; ++j) {
            prf[i][j] = prf[i - 1][j] + prf[i][j - 1] - prf[i - 1][j - 1] + a[i][j];
        }
    }

    for (int k = 0; k <= LG; ++k) {
        for (int i = 1; i + (1 << k) - 1 <= m; ++i) {
            for (int l = 0; l <= LG; ++l) {
                for (int j = 1; j + (1 << l) - 1 <= n; ++j) {
                    if (k == 0) {
                        if (l == 0) {
                            st[0][i][0][j] = a[i][j];
                        }
                        else {
                            st[0][i][l][j] = max(st[0][i][l - 1][j], st[0][i][l - 1][j + (1 << (l - 1))]);
                        }
                    }
                    else {
                        st[k][i][l][j] = max(st[k - 1][i][l][j], st[k - 1][i + (1 << (k - 1))][l][j]);
                    }
                }
            }
        }
    }
}
int getSum(int x, int y, int a, int b) {
    return prf[a][b] - prf[a][y - 1] - prf[x - 1][b] + prf[x - 1][y - 1];
}
int getMax(int x, int y, int a, int b) {
    int k = __lg(a - x + 1);
    int l = __lg(b - y + 1);
    return max({ st[k][x][l][y],
                 st[k][x][l][b - (1 << l) + 1],
                 st[k][a - (1 << k) + 1][l][y],
                 st[k][a - (1 << k) + 1][l][b - (1 << l) + 1] });
}

int main() {
    cin >> m >> n;
    for (int i = 1; i <= m; ++i) {
        for (int j = 1; j <= n; ++j) {
            cin >> a[i][j];
        }
    }
    preprocess();

    int q;
    cin >> q;
    while (q--) {
        int a, b;
        cin >> a >> b;

        int ans = INT_MAX;
        for (int i = a; i <= m; ++i) {
            for (int j = b; j <= n; ++j) {
                int tmp = getMax(i - a + 1, j - b + 1, i, j) * a * b - getSum(i - a + 1, j - b + 1, i, j);
                ans = min(ans, tmp);
            }
        }
        cout << ans << '\n';
    }
}
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/algo/data-structures/rmq>)
- [Mở bản Markdown offline](<../../Cấu trúc dữ liệu/Sparse Table và bài toán RMQ.md>)

Các tên bài toán hoặc bộ bài tập được nhắc trong nội dung:

- `VNOJ - AVLBIT (Dãy cấp số cộng)`
- `Codeforces - 5C (Longest Regular Bracket Sequence)`
- `Codeforces - 1454F (Array Partition)`
- `Codeforces - 475D (CGCDSSQ)`
- `Codeforces - 487B (Strip)`

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
