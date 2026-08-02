---
title: "Nghịch đảo modulo"
category: "Số học"
source: "https://wiki.vnoi.info/algo/math/modular-inverse"
source_markdown: ../../Số học/Nghịch đảo modulo.md
code_blocks: 5
---

# Nghịch đảo modulo

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Sử dụng định lí Euler

```cpp
int modInv(int a, int m){ // giả sử a, m nguyên tố cùng nhau
    int p = phi(m); // hàm `phi(n)` tính phi hàm Euler của n
    int x = Pow(a, p - 1, m); // hàm `Pow(a, b, c)` tính a^b mod c
    return x;
}
```

## Template 2 - Sử dụng thuật toán Euclid mở rộng

```cpp
int modInv(int a, int m){
    int x, y;
    d = extEuclid(a, m, x, y); // hàm euclid mở rộng ở bài Thuật toán Euclid
    if (d != 1) return -1; // không tồn tại nghịch đảo modulo
    x = (x % m + m) % m; 
    return x; // nghịch đảo modulo
}
```

## Template 3 - Tính nhanh nghịch đảo modulo trong đoạn $[1; m - 1]$

```cpp
int inv[N];

void findInv(int m){
    inv[1] = 1;
    for(int i = 2; i < m; ++i){
        inv[i] = m - 1ll * (m / i) * inv[m % i] % m;
    }
}
```

## Template 4 - Tính nhanh nghịch đảo modulo của một mảng

```cpp
vector<int> arrInv (vector<int> &arr, int m){
    int n = arr.size();
    int v = 1; 
    vector<int> inv(n, 0);
    for(int i = 0; i < n; ++i){
        inv[i] = v;
        v = (1ll * v * arr[i]) % m;
    }
    v = modInv(v, m);
    for(int i = n - 1; i >= 0; --i){
        inv[i] = (1ll * inv[i] * v) % m;
        v = (1ll * v * arr[i]) % m;
    }
    return inv;
}
```

## Template 5 - Tính nhanh nghịch đảo modulo của một mảng

```cpp
vector<int> facInv (int n, int m){
    int v = 1; 
    for(int x = 2; x <= n; ++x){
        v = (1ll * v * x) % m;
    }
    vector<int> inv(n + 1, 1);
    inv[n] = modInv(v, m);
    for(int i = n; i >= 1; --i){
        inv[i - 1] = (1ll * inv[i] * i) % m;
    }
    return inv;
}
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/algo/math/modular-inverse>)
- [Mở bản Markdown offline](<../../Số học/Nghịch đảo modulo.md>)

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
