---
title: "Ước chung lớn nhất & Thuật toán Euclid"
category: "Số học"
source: "https://wiki.vnoi.info/algo/algebra/euclid"
source_markdown: ../../Số học/Ước chung lớn nhất & Thuật toán Euclid.md
code_blocks: 5
---

# Ước chung lớn nhất & Thuật toán Euclid

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Cài đặt

```cpp
int gcd(int a, int b)
{
    if (b == 0) return a;
    return gcd(b, a % b);
}
```

## Template 2 - Cài đặt

```cpp
int gcd(int a, int b)
{
    return (b ? gcd(b, a % b) : a);
}
```

## Template 3 - Cải tiến

```cpp
int gcd(int a, int b)
{
    if (!a || !b) return a | b;
    int shift = __builtin_ctz(a | b);
    a >>= __builtin_ctz(a);
    do
    {
        b >>= __builtin_ctz(b);
        if (a > b)
            swap(a, b);
        b -= a;
    } while (b);

    return a << shift;
}
```

## Template 4 - Cài đặt

```cpp
// Hàm trả về ƯCLN của a và b đồng thời thay đổi giá trị của x, y
int extEuclid(int a, int b, int& x, int& y)
{
    if (b == 0)
    {
        x = 1;
        y = 0;
        return a;
    }
    int q = a / b;
    int r = a - b * q;
    int x1 = 0, y1 = 0;
    int d = extEuclid(b, r, x1, y1);
    x = y1;
    y = x1 - q * y1;
    return d;
}
```

## Template 5 - Cài đặt

```cpp
const pair <int, int> INVALID_ROOT = {INT_MAX, INT_MAX};

//Hàm trả về ƯCLN của a và b, biến đổi x, y thoả mãn ax + by = \gcd(a, b)
int extEuclid(int a, int b, int &x, int&y)
{
    if (b == 0)
    {
        x = 1;
        y = 0;
        return a;
    }
    int q = a / b;
    int r = a - b * q;
    int x1 = 0, y1 = 0;
    int d = extEuclid(b, r, x1, y1);
    x = y1;
    y = x1 - q * y1;
    return d;
}

//Tìm 1 nghiệm nguyên của phương trình ax + by + c = 0
pair <int, int> diophantineSolve(int a, int b, int c)
{
    int x = 0, y = 0;
    int d = extEuclid(a, b, x, y);
    if (c % d != 0) return INVALID_ROOT;
    x *= c / d;
    y *= c / d;
    if (a < 0) x = -x;
    if (b < 0) y = -y;
    return make_pair(x, y);
}
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/algo/algebra/euclid>)
- [Mở bản Markdown offline](<../../Số học/Ước chung lớn nhất & Thuật toán Euclid.md>)

Các tên bài toán hoặc bộ bài tập được nhắc trong nội dung:

- `Codeforces - Ebony and Ivory`
- `Codeforces - Beautiful Numbers`
- `VNOJ - VM 08 Bài 05 - Số nguyên`

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
