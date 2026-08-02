---
title: "Fenwick Tree (Binary Indexed Tree)"
category: "Cấu trúc dữ liệu dạng cây"
source: "https://wiki.vnoi.info/algo/data-structures/fenwick"
source_markdown: ../../Cấu trúc dữ liệu dạng cây/Fenwick Tree (Binary Indexed Tree).md
code_blocks: 8
---

# Fenwick Tree (Binary Indexed Tree)

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Ngây thơ 1

```c++
const int N = 200003;
int a[N];

void update(int u, int x) {
    a[u] = a[u] + x;
}

int getSum(int p) {
    int ans = 0;
    for (int i = 1; i <= p; ++i)
        ans = ans + a[i];
    return ans;
}
```

## Template 2 - Ngây thơ 2

```c++
int sum[N];

void preprocess() {
    sum[1] = a[1];
    for (int i = 2; i <= n; ++i) {
        sum[i] = sum[i - 1] + a[i];
    }
}

void update(int u, int x) {
    for (int i = u; i <= n; ++i) {
        sum[i] = sum[i] + x;
    }
}

int getSum(int p) {
    return sum[p];
}
```

## Template 3 - Cài đặt BIT

```c++
int bit[N];
```

## Template 4 - Thao tác tìm tổng

```c++
int getSum(int p) {
    int idx = p, ans = 0;
    while (idx > 0) {
        ans += bit[idx];
        idx -= (idx & (-idx));
    }
    return ans;
}
```

## Template 5 - Thao tác cập nhật

```c++
void update(int u, int v) {
    int idx = u;
    while (idx <= n) {
        bit[idx] += v;
        idx += (idx & (-idx));
    }
}
```

## Template 6 - Truy vấn từng phần tử

```c++
int diff[N + 1];

diff[1] = a[1];
for (int i = 2; i <= n; ++i) {
    diff[i] = a[i] - a[i - 1];
    // lấy phần tử thứ i trừ cho phần tử trước nó
}
```

## Template 7 - Truy vấn từng phần tử

```c++
void updatePoint(int u, int v) {
    int idx = u;
    while (idx <= n) {
        bit[idx] += v;
        idx += (idx & (-idx));
    }
}

void updateRange(int l, int r, int v) {
    updatePoint(l, v);
    updatePoint(r + 1, -v);
}

int get(int u) {
    int idx = u, ans = 0;
    while (idx > 0) {
        ans += bit[idx];
        idx -= (idx & (-idx));
    }
    return ans;
}
```

## Template 8 - Truy vấn trên đoạn

```c++
vector<int> bit1, bit2;
/*
    Các hàm update và sum cần làm việc trên một trong hai BIT riêng biệt.
    Sử dụng vector cho phép truyền BIT vào làm việc trực tiếp dễ dàng hơn.
*/

void updatePoint(vector<int>& b, int u, int v) {
    int idx = u;
    while (idx <= n) {
        b[idx] += v;
        idx += (idx & (-idx));
    }
}

void updateRange(int l, int r, int v) {
    updatePoint(bit1, l, (n - l + 1) * v);
    updatePoint(bit1, r + 1, -(n - r) * v);
    updatePoint(bit2, l, v);
    updatePoint(bit2, r + 1, -v);
}

int getSumOnBIT(vector<int>& b, int u) {
    int idx = u, ans = 0;
    while (idx > 0) {
        ans += b[idx];
        idx -= (idx & (-idx));
    }
    return ans;
}

int prefixSum(int u) {
    return getSumOnBIT(bit1, u) - getSumOnBIT(bit2, u) * (n - u);
}

int rangeSum(int l, int r) {
    return prefixSum(r) - prefixSum(l - 1);
}
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/algo/data-structures/fenwick>)
- [Mở bản Markdown offline](<../../Cấu trúc dữ liệu dạng cây/Fenwick Tree (Binary Indexed Tree).md>)

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
