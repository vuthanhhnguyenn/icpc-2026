---
title: "Định lý Lucas"
category: "Số học"
source: "https://wiki.vnoi.info/translate/he/Lucas-theorem"
source_markdown: ../../Số học/Định lý Lucas.md
code_blocks: 6
---

# Định lý Lucas

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Biểu diễn một số $N$ ở dạng cơ số $M$

```cpp
vector<int> getRepresentation(int N) {
    vector<int> res;
    while (N > 0) {
        res.push_back(N % M);
        N /= M;
    }
    return res;
}
```

## Template 2 - Thuật toán $< O(n^2),O(1) >$

```cpp
int C[M][M];
for (int i = 0; i < M; ++i) {
    for (int j = 0; j <= i; ++j) {
        if (i == 0 || j == 0) {
            C[i][j] = 1;
        } else {
            C[i][j] = (C[i - 1][j - 1] + C[i - 1][j]) % M;
        }
    }
}
```

## Template 3 - Tiền xử lý

```cpp
long long fact[M];
fact[0] = 1;
for (int i = 1; i < M; ++i) {
    fact[i] = (fact[i - 1] * i) % M;
}
```

## Template 4 - Truy vấn

```cpp
int C(int N, int K) {
    if (K > N) {
        return 0;
    }
    return (((fact[N] * binpow(fact[N - K], M - 2)) % M) * binpow(fact[K], M - 2)) % M;
}
```

## Template 5 - Truy vấn

```cpp
int binpow(int a, int n) {
    long long res = 1;
    while (n > 0) {
        if (n % 2 != 0) {
            res = (res * a) % M;
        }
        a = ((long long)a * a) % M;
        n /= 2;
    }
    return (int)res;
}
```

## Template 6 - Tính $C_N^K$

```cpp
vector<int> n = getRepresentation(N);
vector<int> k = getRepresentation(K);
long long res = 1;
for (int i = 0; i < k.size(); ++i) {
    res = (res * C(n[i], k[i])) % M;
}
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/translate/he/Lucas-theorem>)
- [Mở bản Markdown offline](<../../Số học/Định lý Lucas.md>)

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
