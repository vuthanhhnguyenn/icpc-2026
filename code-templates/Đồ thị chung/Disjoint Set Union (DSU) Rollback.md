---
title: "Disjoint Set Union (DSU) Rollback"
category: "Đồ thị chung"
source: "https://wiki.vnoi.info/algo/data-structures/dsu-rollback"
source_markdown: ../../Đồ thị chung/Disjoint Set Union (DSU) Rollback.md
code_blocks: 1
---

# Disjoint Set Union (DSU) Rollback

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Code mẫu

```cpp

struct edge
{
    int u, v;
    edge() {}
    edge(int _u, int _v) : u(_u), v(_v) {}
};
 
// những cạnh được update
int answer[MAXQ];
vector<edge> nw_edges[MAXQ << 2];
 
// root[x] là gốc của thành phần liên thông chứa đỉnh x
// sz[x] là số đỉnh trong thành phần liên thông với gốc là đỉnh x
int sz[MAXN], root[MAXN];
 
// với mỗi lần cập nhật, ta lưu lại đỉnh được thay đổi size hoặc root để lúc sau cập nhật lại
// lưu ý rằng ta không cần lưu root cũ vì root cũ cảu một đỉnh trước khi merge là chính nó
struct update
{
    int node, old_size;
    update() {}
    update(int _node, int _old_size) : node(_node), old_size(_old_size) {}
};
 
stack<update> rollback;
 
int total_rollback[MAXQ << 2]; // với mỗi đỉnh trong segment tree, ta lưu số lần cập nhật để lúc sau có thể rollback
 
int rt(int x)
{ // ta không dùng path compression và chấp nhận đpt O(log2(n)) cho mỗi lần tìm root
    return (x == root[x] ? x : rt(root[x]));
}
 
// lưu lại số tplt hiện tại
int cur_comp;
 
void merge(int id, int x, int y)
{ // chúng ta merge như bình thường
    x = rt(x);
    y = rt(y);
    if(x == y) return;
    if (sz[x] < sz[y])
        swap(x, y);
    // lưu lại size cũ của các đỉnh để rollback lại
    rollback.push({x, sz[x]});
    rollback.push({y, sz[y]});
    total_rollback[id] += 2;
    sz[x] += sz[y];
    root[y] = x;
}
 
// cập nhật một cạnh tồn tại trong khoảng (l, r)
void upd(int id, int l, int r, int L, int R, edge cur_edge)
{
    if (l > R || r < L)
        return;
    if (l >= L && r <= R)
    {
        nw_edges[id].push_back(cur_edge);
        return;
    }
    int mid = (l + r) >> 1;
    upd(id << 1, l, mid, L, R, cur_edge);
    upd(id << 1 | 1, mid + 1, r, L, R, cur_edge);
}
 
void get_ans(int id, int l, int r)
{ 
    // giả sử ta đang ở đoạn (l, r)
    // thêm vào những cạnh được lưu trong đỉnh này
    // ngoài ra lưu những node thay đổi root và size trong DSU
    for (auto e : nw_edges[id])
    {
        merge(id, e.u, e.v);
    }
    // mỗi lần merge chúng ta cộng total_rollback[id] lên 2
    cur_comp -= ((int)total_rollback[id] >> 1);
    if (l == r)
    {
        answer[l] = cur_comp; // đáp án cho query thứ l là số component hiện tại
        // lưu đáp án
    }
    // đi xuống các node con
    else{
        int mid = (l + r) >> 1;
        get_ans(id << 1, l, mid);
        get_ans(id << 1 | 1, mid + 1, r);
    }
    // update lại đáp án
    cur_comp += ((int)total_rollback[id] >> 1);
    // xóa đi những cạnh vừa được thêm vào theo thứ tự ngược lại.
    // lưu ý rằng sau khi ra khỏi node hiện tại thì ta
    // quay về trạng thái trước khi vào node
    while (total_rollback[id])
    {
        int node = rollback.top().node, old_size = rollback.top().old_size;
        rollback.pop();
        root[node] = node;
        sz[node] = old_size;
        total_rollback[id]--;
    }
}
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/algo/data-structures/dsu-rollback>)
- [Mở bản Markdown offline](<../../Đồ thị chung/Disjoint Set Union (DSU) Rollback.md>)

Các tên bài toán hoặc bộ bài tập được nhắc trong nội dung:

- `Codeforces - Connect and disconnect`

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
