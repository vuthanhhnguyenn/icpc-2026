---
title: "Fenwick Tree (Binary Indexed Tree) 2D"
category: "Cấu trúc dữ liệu dạng cây"
source: "https://wiki.vnoi.info/algo/data-structures/fenwick-2d"
source_markdown: ../../Cấu trúc dữ liệu dạng cây/Fenwick Tree (Binary Indexed Tree) 2D.md
code_blocks: 11
---

# Fenwick Tree (Binary Indexed Tree) 2D

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Thuật toán ngây thơ 1

```cpp
int A[N][M];

void add(int u, int v, int x){
    A[u][v] += x;
}

int query(int u, int v){
    int sum = 0;
    for(int i = 1; i <= u; i++){
        for(int j = 1; j <= v; j++){
            sum += A[i][j];
        }
    }
    return sum;
}
```

## Template 2 - Thuật toán ngây thơ 2

```cpp
int A[N][M], BIT[N][M];

void add(int u, int v, int x){
    for(v; v <= m; v += v&(-v))BIT[u][v]+=x;
}

int query(int u, int v){
    int sum = 0;
    for(int i = 1; i <= u; i++){
        for(int j = v; j > 0; j -= j&(-j))sum += BIT[i][j];
    }
    return sum;
}

void preprocess(){
    for(int i = 1; i <= n; i++){
        for(int j = 1; j <= m; j++){
            add(i, j, A[i][j]);
        }
    }
}
```

## Template 3 - Cài đặt

```cpp
int BIT[N][M];
```

## Template 4 - Cài đặt

```cpp
void add(int u, int v, int x){
    for(int i = u; i <= n; i += i&(-i)){
        for(int j = v; j <= m; j += j&(-j))BIT[i][j]+=x;
    }
}
```

## Template 5 - Cài đặt

```cpp
int query(int u, int v){
    int sum = 0;
    for(int i = u; i > 0; i -= i&(-i)){
        for(int j = v; j > 0; j -= j&(-j))sum += BIT[i][j];
    }
    return sum;
}
```

## Template 6 - Cài đặt

```cpp
void rectAdd(int a, int b, int u, int v, int x){
    add(a, b, x);
    add(u+1, v+1, x);
    add(u+1, b, -x);
    add(a, v+1, -x);
}
```

## Template 7 - Cập nhật hình chữ nhật con, truy vấn hình chữ nhật con

```cpp
int BIT[4][N][M]; // {D[i][j]; i*D[i][j]; j*D[i][j]; i*j*D[i][j]}

void add(int u, int v, int x){
    for(int i = u; i <= n; i += i&(-i)){
        for(int j = v; j <= m; j += j&(-j)){
            BIT[0][i][j] += x;
            BIT[1][i][j] += u * x;
            BIT[2][i][j] += v * x;
            BIT[3][i][j] += u * v * x;
        }
    }
}

void rectAdd(int a, int b, int u, int v, int x){
    add(a, b, x);
    add(a, v + 1, -x);
    add(u + 1, b, -x);
    add(u + 1, v + 1, x);
}
```

## Template 8 - Cập nhật hình chữ nhật con, truy vấn hình chữ nhật con

```cpp
int query(int u, int v){
    int a[4] = {0, 0, 0, 0};
    for(int ty = 0; ty < 4; ty++){
        for(int i = u; i > 0; i -= i&(-i)){
            for(int j = v; j > 0; j -= j&(-j)){
                a[ty] += BIT[ty][i][j];
            }
        }
    }
    return a[0]*(u + 1)*(v + 1) - a[1]*(v + 1) - a[2]*(u + 1) + a[3];
}
```

## Template 9 - Kĩ thuật nén BIT 2 chiều

```cpp
vector<int> pos[N];
vector<int> BIT[N];

void fakeAdd(int u, int v, int x){
    for(u; u <= n; u += u&(-u)){
        pos[u].push_back(v);
    }
}

void fakeQuery(int u, int v){
    for(u; u > 0; u -= u&(-u)){
        pos[u].push_back(v);
    }
}
```

## Template 10 - Kĩ thuật nén BIT 2 chiều

```cpp
void compress(){
    for(int i = 1; i <= n; i++){
        pos[i].push_back(0);
        sort(pos[i].begin(), pos[i].end());
        pos[i].erase(unique(pos[i].begin(), pos[i].end()), pos[i].end());
        BIT[i].assign(pos[i].size(), 0);
    }
}
```

## Template 11 - Kĩ thuật nén BIT 2 chiều

```cpp
void add(int u, int v, int x){
    for(int i = u; i <= n; i += i&(-i)){
        for(int j = lower_bound(pos[i].begin(), pos[i].end(), v) - pos[i].begin(); j < BIT[i].size(); j += j&(-j)){
            BIT[i][j] += x;
        }
    }
}

void query(int u, int v){
    int sum = 0;
    for(int i = u; i > 0; i -= i&(-i)){
        for(int j = lower_bound(pos[i].begin(), pos[i].end(), v) - pos[i].begin(); j > 0; j -= j&(-j)){
            sum += BIT[i][j];
        }
    }
    return sum;
}
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/algo/data-structures/fenwick-2d>)
- [Mở bản Markdown offline](<../../Cấu trúc dữ liệu dạng cây/Fenwick Tree (Binary Indexed Tree) 2D.md>)

Các tên bài toán hoặc bộ bài tập được nhắc trong nội dung:

- `Codeforces - The Untended Antiquity`
- `Thi thử VNOI - Đếm nghịch thế`
- `LQDOJ - Khu Rừng 5`
- `LQDOJ - Khu Rừng 6`
- `VNOJ - Another Longest Increasing Subsequence Problem`

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
