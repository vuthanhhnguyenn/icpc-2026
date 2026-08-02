---
title: "Chia căn - 🆕 - Phần II"
category: "Chia căn"
source: "https://wiki.vnoi.info/algo/data-structures/sqrt-decomposition-II-new"
source_markdown: ../../Chia căn/Chia căn - 🆕 - Phần II.md
code_blocks: 2
---

# Chia căn - 🆕 - Phần II

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Thuật toán Mo có truy vấn cập nhật

```cpp
struct query{
    // t là số lượng truy vấn cập nhật đứng trước truy vấn này
    int l, r, t;
    int id;
}

bool cmp(const query &a, const query &b){
    if(a.l / S != b.l / S)
        return a.l < b.l;
    else if(a.r / S != b.r / S){
        if((a.l / S) % 2 == 1)
            return a.r < b.r;
        else
            return a.r > b.r
    }
    return a.t < b.t;
}
```

## Template 2 - Cài đặt

```cpp
const int maxN = 2e5 + 5;

struct query{
    int l, r, t, id;
}

// Lưu lại thông tin cập nhật: Sau khi thực hiện truy vấn này, a[index] = old sẽ trở thành a[index] = next. Lưu lại như vậy nhằm mục đích thuận tiện khi đảo ngược truy vấn.
struct update{
    int index, old, next;
};

vector<update> update_queries;
vector<query> queries;

int n, q;
int a[maxN], b[maxN], ans[maxN];
int S = 0;
int l = 0, r = -1, t = -1;

bool cmp(const query &a, const query &b){
    if(a.l / S != b.l / S)
        return a.l < b.l;
    else if(a.r / S != b.r / S){
        if((a.l / S) % 2 == 1)
            return a.r < b.r;
        else
            return a.r > b.r
    }
    return a.t < b.t;
}
void run_update(int i, int x){
    // Nếu i nằm trong [l, r], việc cập nhật sẽ ảnh hưởng đến đáp án
    if(l <= i && i <= r){
        sum -= a[i];
        sum += x;
    }
    a[i] = x;
}

signed main(){
    ios_base::sync_with_stdio(false); cin.tie(0); cout.tie(0);

    cin >> n >> q;
    for(int i = 1; i <= n; i++){
        cin >> a[i];
        b[i] = a[i];
    }

    S = pow(n, 2. / 3.) + 1;

    for(int i = 1; i <= q; i++){
        int t, u, v;
        cin >> t >> u >> v;

        if(t == 1){
            update_queries.push_back({u, b[u], v});
            b[u] = v;
        }else{
            queries.push_back({u, v, (int)update_queries.size() - 1, i});
        }
    }

    sort(queries.begin(), queries.end(), cmp);

    for(query &q : queries){
        // Truy vấn cập nhật
        while(t < q.t) t++, run_update(update_queries[t].index, update_queries[t].next);
        
        // Đảo ngược truy vấn cập nhật
        while(t > q.t) run_update(update_queries[t].index, update_queries[t].old), t--;

        while (l > q.l) sum += a[--l];
        while (r < q.r) sum += a[++r];
        while (l < q.l) sum -= a[l++];
        while (r > q.r) sum -= a[r--];	

        ans[q.id] = sum;
    }
}
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/algo/data-structures/sqrt-decomposition-II-new>)
- [Mở bản Markdown offline](<../../Chia căn/Chia căn - 🆕 - Phần II.md>)

Các tên bài toán hoặc bộ bài tập được nhắc trong nội dung:

- `VNOJ - DeMen100ns và thành phố`
- `VNOJ - Demen và những truy vấn lẻ`
- `VNOJ - Subset sums`
- `VNOJ - Minimum Distance`
- `VNOJ - Dynamic connectivity`
- `Codeforces 455D - Serega and Fun`
- `Codeforces 1619H - Permutation and Queries`
- `VNOJ - Reversals and Sums`
- `VNOJ - Line queries`
- `Codeforces 487D - Conveyor Belts`
- `Codeforces 100962F`
- `VNOJ - Primitive queries: Bài toán áp dụng cả thuật toán Mo có truy vấn`
- `Codeforces 940F - Machine Learning: Bài toán áp dụng cả thuật toán Mo có`
- `VNOJ - Educational SQRT Contest 1`
- `VNOJ - Educational SQRT Contest 2`
- `VNOI: Các bài toán chia căn trên Codeforces được phân loại theo cách làm.`

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
