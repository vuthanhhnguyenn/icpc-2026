---
title: "a^b mod c - Lũy thừa nhị phân"
category: "Số học"
source: "https://wiki.vnoi.info/algo/algebra/binary_exponentation.md"
source_markdown: ../../Số học/a^b mod c - Lũy thừa nhị phân.md
code_blocks: 4
---

# a^b mod c - Lũy thừa nhị phân

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Thuật toán và cài đặt

```cpp
long long Pow(long long a, long long b) {
    if (!b) return 1;
    long long x = Pow(a, b / 2);
    if (b % 2 == 0)
        return x * x;
    else
        return x * x * a;
}
```

## Template 2 - Thuật toán và cài đặt

```cpp
long long Pow(long long a, long long b) {
    long long ans = 1;
    while (b > 0){
        if (b % 2) ans = ans * a;
        a = a * a;
        b /= 2;
    }
    return ans;
}
```

## Template 3 - Tính lũy thừa chia lấy dư

```cpp
long long Pow(long long a, long long b, long long M) {
    long long ans = 1;
    while (b > 0){
        if (b % 2) ans = ans * a % M;
        a = a * a % M;
        b /= 2;
    }
    return ans;
}
```

## Template 4 - Nhân lấy dư

```cpp
long long Mul(long long a, long long b) {
    if (!b) return 0;
    long long x = Mul(a, b / 2);
    if (b % 2 == 0)
        return 2 * x % m;
    else
        return (2 * x + a) % m;
}
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/algo/algebra/binary_exponentation.md>)
- [Mở bản Markdown offline](<../../Số học/a^b mod c - Lũy thừa nhị phân.md>)

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
