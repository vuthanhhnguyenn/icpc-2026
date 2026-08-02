---
title: "Modulo cơ bản"
category: "Số học"
source: "https://wiki.vnoi.info/algo/math/modulo"
source_markdown: ../../Số học/Modulo cơ bản.md
code_blocks: 3
---

# Modulo cơ bản

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Tránh tràn số trong phép tính với modulo

```cpp
int ans = 1ll * a * b % M
```

## Template 2 - Tính nghịch đảo modulo với modulo nguyên tố

```cpp
//Luỹ thừa nhị phân
int binPow(int x, int y, int mod) {
    int ret = 0;
    for (; y; y /= 2, x = 1ll * x * x % mod) {
        if (y % 2) ret = 1ll * ret * x % mod;
    }
    return ret;
}

//Nghịch đảo modulo
int inv(int x, int mod) {
    return binPow(x, mod - 2, mod);
}

//Phép chia modulo
int divMod(int a, int b, int mod) {
    return 1ll * a * inv(b) % mod;
}
```

## Template 3 - Trường hợp modulo không nguyên tố

```cpp
//Vẫn là phép chia modulo
int divMod(int a, int b, int mod) {
    return a % (1ll * b * mod) / b;
}
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/algo/math/modulo>)
- [Mở bản Markdown offline](<../../Số học/Modulo cơ bản.md>)

Các tên bài toán hoặc bộ bài tập được nhắc trong nội dung:

- `VNOJ - Đếm đi các bạn ơiiii`
- `VNOJ - Phi hàm Euler`
- `Codeforces - Competitive Programmer`
- `VNOJ - Số nguyên`
- `Codeforces - Remainders Game`
- `Codeforces - Congruence Equations`
- `Codeforces - Two Chandeliers`
- `VNOJ - Tổ hợp chẵn`
- `VNOJ - Hình vuông`

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
