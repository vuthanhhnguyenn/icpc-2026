---
title: "Hai con trỏ"
category: "Các kỹ thuật cơ bản"
source: "https://wiki.vnoi.info/algo/basic/two-pointers"
source_markdown: ../../Các kỹ thuật cơ bản/Hai con trỏ.md
code_blocks: 6
---

# Hai con trỏ

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Tăng vị trí con trỏ ở phần tử được đưa vào lên một đơn vị.

```cpp
int i = 1, j = 1;
vector<int> c;
while (i <= n || j <= m){
    if (j == m + 1 || (i <= n && a[i] <= b[j]))
        c.push_back(a[i++]);
    else
        c.push_back(b[j++]);
}
for (auto it: c)
    cout << it << " ";
```

## Template 2 - Giải pháp

```cpp
int i = 1, j = N;
while (i < j) {
    if (a[i] + a[j] == x) {
        cout << i << " " << j;
        return 0;
    }
    if (a[i] + a[j] < x)
        i += 1;
    else
        j -= 1;
}
cout << "No solution";
```

## Template 3 - $sum(l,r) > s$: tăng dần vị trí con trỏ $l$ cho đến khi

```cpp
int ans = 0, sum = 0;
for (int l = 1, r = 1; r <= n; r++) {
    sum += a[r];
    while (sum > s) {
      sum -= a[l];
      l++;
    }
    ans = max(ans, r - l + 1);
}
cout << ans;
```

## Template 4 - $2t \geq \mu$: $x_{\mu+(2t-\mu) \ mod \ \lambda}$

```cpp
int tortoise = 1, hare = 1;
while (true) {
    tortoise = f(tortoise);
    hare = f(f(hare));
    if (tortoise == hare)
      break;
}
```

## Template 5 - Tìm $\mu$

```cpp
int mu = 0, p = 1;
while (p != tortoise) {
    p = f(p);
    tortoise = f(tortoise);
    mu++;
}
```

## Template 6 - Tìm $\lambda$

```cpp
int lambda = 0;
while (true) {
    lambda++;
    p = f(p);
    if (tortoise == p)
      break;
}
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/algo/basic/two-pointers>)
- [Mở bản Markdown offline](<../../Các kỹ thuật cơ bản/Hai con trỏ.md>)

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
