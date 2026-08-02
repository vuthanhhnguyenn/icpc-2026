---
title: "Fun with bits"
category: "Các kỹ thuật cơ bản"
source: "https://wiki.vnoi.info/translate/topcoder/fun-with-bits"
source_markdown: ../../Các kỹ thuật cơ bản/Fun with bits.md
code_blocks: 1
---

# Fun with bits

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Cài đặt:

```cpp
// xét tất cả các tập con khác rỗng của S
for (int i = S; i > 0; i = (i - 1) & S); {
}
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/translate/topcoder/fun-with-bits>)
- [Mở bản Markdown offline](<../../Các kỹ thuật cơ bản/Fun with bits.md>)

Các tên bài toán hoặc bộ bài tập được nhắc trong nội dung:

- `chúng ta có thông tin này, ta có thể giải quyết vấn đề còn lại của bài toán`

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
