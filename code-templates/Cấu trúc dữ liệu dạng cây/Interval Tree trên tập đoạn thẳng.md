---
title: "Interval Tree trên tập đoạn thẳng"
category: "Cấu trúc dữ liệu dạng cây"
source: "https://wiki.vnoi.info/algo/data-structures/interval-tree-tap-doan-thang"
source_markdown: ../../Cấu trúc dữ liệu dạng cây/Interval Tree trên tập đoạn thẳng.md
code_blocks: 9
---

# Interval Tree trên tập đoạn thẳng

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Ý tưởng

```cpp
int Get(line d, int x)
{
    return d.a * x + d.b;
}
```

## Template 2 - Query

```cpp
int Query(int node, int pos)
{
    if(low[node] > pos || high[node] < pos)
    {
        return -oo;
    }
    res = Get(it[node], pos);
    if(low[node] == high[node])
    {
        return res;
    }
    res = max(res, Query(node * 2, pos));
    res = max(res, Query(node * 2 + 1, pos));
    return res;
}
```

## Template 3 - Update

```cpp
void Update(int node, int l, int h, line val)
{
    if(low[node] > h || high[node] < l)
    {
        return;
    }
    if(low[node] >= l && high[node] <= h)
    {
        // Do something
        return;
    }
    Update(node * 2, l, h, val);
    Update(node * 2 + 1, l, h, val);
}
```

## Template 4 - Update

```cpp
if(Get(it[node], low[node]) >= Get(val, low[node]) && Get(it[node], high[node]) >= Get(val, high[node]))
{
    return;
}
```

## Template 5 - Update

```cpp
if(Get(it[node], low[node]) <= Get(val, low[node]) && Get(it[node], high[node]) <= Get(val, high[node]))
{
    it[node] = val;
    return;
}
```

## Template 6 - Update

```cpp
if(Get(it[node], low[node]) >= Get(val, low[node]) && Get(it[node], mid) >= Get(val, mid))
{
    Update(node * 2 + 1, l, h, val);
    return;
}
```

## Template 7 - Update

```cpp
if(Get(it[node], low[node]) <= Get(val, low[node]) && Get(it[node], mid) <= Get(val, mid))
{
    Update(node * 2 + 1, l, h, it[node]);
    it[node] = val;
    return;
}
```

## Template 8 - Update

```cpp
if(Get(it[node], mid + 1) >= Get(val, mid + 1) && Get(it[node], high[node]) >= Get(val, high[node]))
{
    Update(node * 2, l, h, val);
    return;
}
```

## Template 9 - Update

```cpp
if(Get(it[node], mid + 1) <= Get(val, mid + 1) && Get(it[node], high[node]) <= Get(val, high[node]))
{
    Update(node * 2, l, h, it[node]);
    it[node] = val;
    return;
}
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/algo/data-structures/interval-tree-tap-doan-thang>)
- [Mở bản Markdown offline](<../../Cấu trúc dữ liệu dạng cây/Interval Tree trên tập đoạn thẳng.md>)

Các tên bài toán hoặc bộ bài tập được nhắc trong nội dung:

- `Để giải bài toán này, hai cách phổ biến là ứng dụng bao lồi và sử dụng cây`
- `Bài toán tìm max, min của $ax + b$ thường đi kèm với thuật toán quy hoạch động,`
- `chẳng hạn như bài toán quy hoạch động có công thức $f[i] = \max(a[j] \times x`
- `phương pháp thường được sử dụng trong bài toán này. Hạn chế của bao lồi là $a`
- `Ngoài ra, có một số bài toán yêu cầu tìm max, min trên tập đoạn thẳng. Đây là`
- `những bài toán IT đoạn thẳng gần như là cách làm duy nhất.`
- `VNOJ - VMPIZZA`
- `Để làm những bài tập này, đầu tiên ta sẽ giải bằng cách quy hoạch động với độ`

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
