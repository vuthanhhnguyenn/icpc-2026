---
title: "Mảng và danh sách liên kết"
category: "Cấu trúc dữ liệu"
source: "https://wiki.vnoi.info/algo/data-structures/array-vs-linked-lists"
source_markdown: ../../Cấu trúc dữ liệu/Mảng và danh sách liên kết.md
code_blocks: 3
---

# Mảng và danh sách liên kết

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Danh sách liên kết (Linked Lists)

```cpp
struct ListNode {
    int data; // dữ liệu được lưu ở nút của linked list
    ListNode* nextNode; // con trỏ trỏ tới phần tử tiếp theo của linked list.
};
ListNode* firstNode;
```

## Template 2 - Danh sách liên kết (Linked Lists)

```cpp
ListNode* newNode = new ListNode();
newNode->nextNode = firstNode;
firstNode = newNode;
```

## Template 3 - Danh sách liên kết (Linked Lists)

```cpp
ListNode* curNode = firstNode;
while (curNode != NULL) {
   cout << curNode->data << endl;
   curNode = curNode->nextNode;
}
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/algo/data-structures/array-vs-linked-lists>)
- [Mở bản Markdown offline](<../../Cấu trúc dữ liệu/Mảng và danh sách liên kết.md>)

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
