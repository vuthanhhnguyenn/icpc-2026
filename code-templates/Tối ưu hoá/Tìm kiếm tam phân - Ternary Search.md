---
title: "Tìm kiếm tam phân - Ternary Search"
category: "Tối ưu hoá"
source: "https://wiki.vnoi.info/translate/emaxx/Tim-kiem-tam-phan-Ternary-Search"
source_markdown: ../../Tối ưu hoá/Tìm kiếm tam phân - Ternary Search.md
code_blocks: 1
---

# Tìm kiếm tam phân - Ternary Search

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Cài đặt

```cpp

double max_f(double left, double right) {

    int N_ITER = 100;

    for (int i = 0; i < N_ITER; i++) {

        double x1 = left + (right - left) / 3.0;
        double x2 = right - (right - left) / 3.0;

        if (f(x1) > f(x2)) right = x2;
        else left = x1;
    }
    return f(left);
}
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/translate/emaxx/Tim-kiem-tam-phan-Ternary-Search>)
- [Mở bản Markdown offline](<../../Tối ưu hoá/Tìm kiếm tam phân - Ternary Search.md>)

Các tên bài toán hoặc bộ bài tập được nhắc trong nội dung:

- `Codeforces - Weakness and Poorness`

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
