---
title: "Khử nhân ma trận"
category: "Đại số - Giải tích"
source: "https://wiki.vnoi.info/algo/trick/counting-without-matrix-multiplication"
source_markdown: ../../Đại số - Giải tích/Khử nhân ma trận.md
code_blocks: 3
---

# Khử nhân ma trận

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Tổng quát

```cpp
long f(int n, int x, int Just) {
    if (x>=p) x=p;
    if (Just==2) {
        if (n==0) return 0;
        return f(n-1, x+1, 1);
    } else {
        if (n==0) return 1;
        if (F[x][Just].count(n)) return F[x][Just][n];
        long Sum = f(n-1, x+1, 1) * 2;
        if (Just==1) Sum += f(n-1, x+1, 2);
        if (x>=p) Sum += f(n-1, 0, 0);
        Sum += f(n-1, x+1, 0) * (t-4);
        return F[x][Just][n] = Sum % M;
    }
}

cout << f(n, ::p, 0) << endl;
```

## Template 2 - Tổng quát

```cpp
map<int, int> G[21][3][21][3][2];
#define C p][Just][p0][Just0][Stop

long g(int n, int p, int Just, int p0, int Just0, bool Stop) {
    if (p>=::p) p=::p;
    if (n%2==1 || n==0) {
        if (Just==2) {
            if (n==0) return Stop ? 0 : p==p0 && Just==Just0;
            return g(n-1, p+1, 1, p0, Just0, Stop);
        } else {
            if (n==0) return Stop ? 1 : p==p0 && Just==Just0;
            if (G[C].count(n)) return G[C][n];
            long Sum = g(n-1, p+1, 1, p0, Just0, Stop) * 2;
            if (Just==1) Sum += g(n-1, p+1, 2, p0, Just0, Stop);
            if (p>=::p) Sum += g(n-1, 0, 0, p0, Just0, Stop);
            Sum += g(n-1, p+1, 0, p0, Just0, Stop) * (t-4);
            return G[C][n] = Sum % M;
        }
    } else {
        if (G[C].count(n)) return G[C][n];
        long Sum = 0;
        for (int i=0; i<=::p; i++)
        for (int k=0; k<=2; k++) {
            long G1 = g(n/2, p, Just, i, k, false);
             long G2 = g(n/2, i, k, p0, Just0, Stop);
            Sum += G1*G2;
        }
        return G[C][n] = Sum % M;
     }
}

cout << g(n, ::p, 0, rand()%21, rand()%3, true) << endl;
```

## Template 3 - $f(n) = f(n-1) + f(n-2)$

```cpp
map<long, long> F;
F[0]=F[1]=1;

long f(long n) {
     if (F.count(n)) return F[n];
     long k=n/2;
     if (n%2==0) { // n=2*k
         return F[n] = (f(k) * f(k) + f(k-1) * f(k-1)) % M;
     } else { // n=2*k+1
         return F[n] = (f(k) * f(k+1) + f(k-1) * f(k)) % M;
     }
}
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/algo/trick/counting-without-matrix-multiplication>)
- [Mở bản Markdown offline](<../../Đại số - Giải tích/Khử nhân ma trận.md>)

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
