---
title: "Chia căn - Part 1"
category: "Chia căn"
source: "https://wiki.vnoi.info/algo/data-structures/sqrt-decomposition"
source_markdown: ../../Chia căn/Chia căn - Part 1.md
code_blocks: 9
---

# Chia căn - Part 1

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Cài đặt

```cpp
const int BLOCK_SIZE = 320;
const int N = 1e5 + 2;

int n;
int cnt[N / BLOCK_SIZE + 2][N];
int a[N];

void preprocess()
{
    for (int i = 0; i < n; ++i)
        ++cnt[i / BLOCK_SIZE][a[i]];
}
```

## Template 2 - Cài đặt

```cpp
int query(int l, int r, int k)
{
    int blockL = (l + BLOCK_SIZE - 1) / BLOCK_SIZE;
    int blockR = r / BLOCK_SIZE;
    if (blockL >= blockR)
        return count(a + l, a + r + 1, k);

    int sum = 0;
    for (int i = blockL; i < blockR; ++i)
        sum += cnt[i][k];

    for (int i = l, lim = blockL * BLOCK_SIZE; i < lim; ++i)
        if (a[i] == k) ++sum;

    for (int i = blockR * BLOCK_SIZE; i <= r; ++i)
        if (a[i] == k) ++sum;

    return sum;
}
```

## Template 3 - Cài đặt

```cpp
void update(int u, int v)
{
    int block = u / BLOCK_SIZE;
    --cnt[block][a[u]];
    a[u] = v;
    ++cnt[block][a[u]];
}
```

## Template 4 - Giả sử các truy vấn đều có $l = 1, r=N$

```cpp
for (int i = 1; i <= 100; ++i) {
    if (lazy[i] == oval) lazy[i] = nval;
}
```

## Template 5 - Giả sử các truy vấn đều có $l = 1, r=N$

```cpp
for (int i = 1; i <= n; ++i) {
    a[i] = lazy[a[i]];
}
```

## Template 6 - Đầu tiên, chúng ta cập nhật phần đầy đủ các block:

```cpp
void blockUpdate(int id, int oval, int nval) {
    for (int i = 1; i <= LIM; ++i) {
        if (lazy[id][i] == oval) {
            lazy[id][i] = nval;
        }
    }
}
```

## Template 7 - Tiếp theo, chúng ta cập nhật phần dư bên trái:

```cpp
void manualUpdate(int L, int R, int oval, int nval) { // L R là đầu trái và đầu phải của phần dư bên trái
    for (int i = L; i <= R; ++i) {
        if (a[i] == oval) {
            a[i] = nval;
        }
    }
}
```

## Template 8 - Tiếp theo, chúng ta cập nhật phần dư bên trái:

```cpp
void doLazy(int id) { // L R là đầu trái và đầu phải của phần dư bên trái
    int L = id * BLOCK_SIZE;
    int R = min(n - 1, (id + 1) * BLOCK_SIZE - 1);
    for (int i = L; i <= R; ++i) {
        a[i] = lazy[id][a[i]]; // thay đổi giá trị các phần tử bằng mảng lazy
    }
    for (int i = 1; i <= 100; ++i) {
        lazy[id][i] = i; // đã cập nhật xong, reset lại mảng lazy về ban đầu
    }
}
```

## Template 9 - Tiếp theo, chúng ta cập nhật phần dư bên trái:

```cpp
void manualUpdate(int L, int R, int oval, int nval) { // L R là đầu trái và đầu phải của phần dư bên trái
    doLazy(R / BLOCK_SIZE); // R / BLOCK_SIZE chính là block của của phần này. L / BLOCK_SIZE = R / BLOCK_SIZE
    for (int i = L; i <= R; ++i) {
        if (a[i] == oval) {
            a[i] = nval;
        }
    }
}

/* Chúng ta sẽ gọi hàm như dưới đây để cập nhật cho phần dư bên trái */
manualUpdate(l, blockL * BLOCK_SIZE - 1, oval, nval);

/* Chúng ta sẽ gọi hàm như dưới đây để cập nhật cho phần dư bên phải */
manualUpdate(blockR * BLOCK_SIZE, r, oval, nval);
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/algo/data-structures/sqrt-decomposition>)
- [Mở bản Markdown offline](<../../Chia căn/Chia căn - Part 1.md>)

Các tên bài toán hoặc bộ bài tập được nhắc trong nội dung:

- `Giả sử ta luôn có $l = 1$ và $r = N$, bài toán trên có thể giải đơn giản bằng`
- `Ta áp dụng ý tưởng này để giải bài toán tổng quát, bằng cách tạo ra $\sqrt{N}$`
- `Cấu trúc trên vẫn có thể giải bài toán này khi có thêm truy vấn chỉnh sửa một`
- `Tiếp nối bài toán đầu tiên, chúng ta hãy cùng đi sâu hơn vào các bài toán chia`
- `Lưu ý: Bài tập có cách giải tối ưu nhất sử dụng Segment Tree, tuy nhiên vì mục`
- `đích của bài viết này nên bài tập sẽ được giải bằng chia căn.`
- `Ta sẽ áp dụng ý tưởng trên vào để giải bài toán gốc. Ta cũng chia mảng thành`

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
