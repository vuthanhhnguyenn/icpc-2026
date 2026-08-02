---
title: "\\\"Nhảy nhị phân\\\" với bộ nhớ O(n)"
category: "Cấu trúc dữ liệu"
source: "https://wiki.vnoi.info/vnoi-magazine/2023/binary-lifting"
source_markdown: ../../Cấu trúc dữ liệu/＂Nhảy nhị phân＂ với bộ nhớ O(n).md
code_blocks: 6
---

# \"Nhảy nhị phân\" với bộ nhớ O(n)

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Cấu trúc

```cpp
class Node {
  int depth;
  Node parent;
  Node jump;
}
```

## Template 2 - Cấu trúc

```cpp
root.parent = null;
root.depth = 0;
root.jump = root;
```

## Template 3 - Binary Lifting

```cpp
Node find(Node u, int d) {
  // Lặp đến khi độ sâu đỉnh hiện tại là d
  while (u.depth > d) {
      // Nếu đỉnh jump có độ sâu
      // bé hơn d thì ta chỉ nhảy lên cha
      if (u.jump.depth < d) {
        u = u.parent;
      }
      else {
        // Còn không ta sẽ nhảy lên qua con trỏ jump
        u = u.jump;
      }
  }
  return u;
}
```

## Template 4 - Định nghĩa con trỏ jump

```cpp
Node makeLeaf(Node p) {
  Node leaf = new Node();
  leaf.parent = p;
  leaf.depth = p.depth + 1;

  if (p.depth - p.jump.depth == p.jump.depth - p.jump.jump.depth) {
     leaf.jump = p.jump.jump;
  }
  else {
      leaf.jump = p;
  }

  return leaf;
}
```

## Template 5 - Định nghĩa con trỏ jump

```cpp
p.depth - p.jump.depth == p.jump.depth - p.jump.jump.depth
```

## Template 6 - Tìm tổ tiên chung sâu nhất của hai đỉnh

```cpp
Node lca(Node u, Node v) {
  if (u.depth < v.depth) swap(u, v);
  u = find(u, v.depth);

  while (u != v) {
      if (u.jump == v.jump) {
          u = u.parent;
          v = v.parent;
      }
      else {
          u = u.jump;
          v = v.jump;
      }
  }

  return u;
}
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/vnoi-magazine/2023/binary-lifting>)
- [Mở bản Markdown offline](<../../Cấu trúc dữ liệu/＂Nhảy nhị phân＂ với bộ nhớ O(n).md>)

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
