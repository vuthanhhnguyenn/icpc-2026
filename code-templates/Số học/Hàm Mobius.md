---
title: "Hàm Mobius"
category: "Số học"
source: "https://wiki.vnoi.info/translate/quora/mobius-function.md"
source_markdown: ../../Số học/Hàm Mobius.md
code_blocks: 4
---

# Hàm Mobius

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Các định nghĩa

```cpp
mu[1] = 1;
for (int i = 1; i <= N; i++)
    for (int j = 2*i; j <= N; j += i)
        mu[j] -= mu[i];
```

## Template 2 - Các định nghĩa

```cpp
for (int i = 1; i <= N; i++) phi[i] = i;
for (int i = 2; i <= N; i++)
    if (phi[i] == i)
       for (int j = i; j <= N; j += i)
           phi[j] -= phi[j]/i;
```

## Template 3 - SPOJ_-_gcdEX

```cpp
for (int i = 1; i <= N; i++)
    for (int j = i; j <= N; j += i)
        f[j] += h[i] * mu[j/i];
```

## Template 4 - SPOJ_-_gcdEX

```cpp
for (int i = 1,j; i <= n; i = j + 1) {
    j = n / (n/i); //vị trí j xa i nhất mà n/i=n/j
    res += n/i*(n/i - 1)/2 * (Sf[j] - Sf[i-1]);//Sf[i]=f[1]+f[2]+f[3]+...+f[i]
}
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/translate/quora/mobius-function.md>)
- [Mở bản Markdown offline](<../../Số học/Hàm Mobius.md>)

Các tên bài toán hoặc bộ bài tập được nhắc trong nội dung:

- `Bài toán tổng quát hơn của bài toán trên là tính $G=\sum\limits {i=1}^{n}`
- `Các bước tính toán gần như giống với bài toán trên.`

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
