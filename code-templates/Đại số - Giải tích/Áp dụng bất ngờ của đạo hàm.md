---
title: "Áp dụng bất ngờ của đạo hàm"
category: "Đại số - Giải tích"
source: "https://wiki.vnoi.info/vnoi-magazine/2023/derivative-application"
source_markdown: ../../Đại số - Giải tích/Áp dụng bất ngờ của đạo hàm.md
code_blocks: 3
---

# Áp dụng bất ngờ của đạo hàm

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Lời giải $O(N+max_H)$

```cpp
vector<int> F2(MAX_H + 1);  // F2[x] = F''(x)
for (int i = 0; i < N; ++i) {
    // f''i(x) = 2*C(i) at x = H(i)+1
    F2[H[i] + 1] += 2 * C[i];
}
```

## Template 2 - Lời giải $O(N+max_H)$

```cpp
vector<int> F1(MAX_H + 1);  // F1[x] = F'(x)
// Tính F'(0)
for (int i = 0; i < N; ++i) {
    F1[0] -= C[i];
}
// Tính F'(x)
for (int x = 1; x <= MAX_H; ++x) {
    F1[x] = F1[x-1] + F2[x];
}
```

## Template 3 - Lời giải $O(N+max_H)$

```cpp
vector<int> F(MAX_H + 1);
// Tính F(0)
for (int i = 0; i < N; ++i) {
    F[0] += H[i] * C[i];
}
// Tính F(x)
for (int x = 1; x <= MAX_H; ++x) {
    F[x] = F[x-1] + F1[x];
}
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/vnoi-magazine/2023/derivative-application>)
- [Mở bản Markdown offline](<../../Đại số - Giải tích/Áp dụng bất ngờ của đạo hàm.md>)

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
