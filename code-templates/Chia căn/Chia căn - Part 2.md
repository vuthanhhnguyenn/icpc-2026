---
title: "Chia căn - Part 2"
category: "Chia căn"
source: "https://wiki.vnoi.info/algo/data-structures/mo-algorithm"
source_markdown: ../../Chia căn/Chia căn - Part 2.md
code_blocks: 3
---

# Chia căn - Part 2

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Duyệt

```cpp
function mode(l, r):
  // Khởi tạo mảng count = toàn 0
  res = -1;
  for i = l .. r:
    count[A[i]] += 1;
    if res == -1 or count[A[i]] > count[res]:
      res = A[i];
  return res;
```

## Template 2 - Thuật toán Mo

```cpp
S = sqrt(N);
bool cmp(Query A, Query B) // so sánh 2 truy vấn
{
  if (A.l / S != B.l / S) {
    return A.l / S < B.l / S;
  }
  return A.r < B.r;
}
```

## Template 3 - Mở rộng

```cpp
   rt = sqrt(n);
   init();  // this initializes our data structure (clears it)
   snapshot();
   for all queries q
       if q.r - q.l + 1 <= rt + 1 // we process light queries
           for j := q.l to q.r
               insert(j);
           store answer for query q;
           rollback();
   last_bucket = -1;
   for all queries q 
       if q.r - q.l + 1 <= rt + 1: continue;
       bucket = q.l / rt;

       if bucket != last_bucket
           init();
           l = (bucket + 1) * rt; // right border of the bucket
           r = q.r;
           for j := l to r
               insert(j);
       last_bucket = bucket;

       while r < q.r 
           insert(++r);
       snapshot();
       for j := q.l to l - 1
           insert(j);
       store answer for query q;
       rollback();
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/algo/data-structures/mo-algorithm>)
- [Mở bản Markdown offline](<../../Chia căn/Chia căn - Part 2.md>)

Các tên bài toán hoặc bộ bài tập được nhắc trong nội dung:

- `Khi đọc đề một bài toán truy vấn kiểu này, có lẽ CTDL đầu tiên mà các bạn nghĩ`
- `Codeforces Yandex 2011 Round 2 - D`

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
