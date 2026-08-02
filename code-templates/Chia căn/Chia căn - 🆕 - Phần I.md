---
title: "Chia căn - 🆕 - Phần I"
category: "Chia căn"
source: "https://wiki.vnoi.info/algo/data-structures/sqrt-decomposition-I-new"
source_markdown: ../../Chia căn/Chia căn - 🆕 - Phần I.md
code_blocks: 12
---

# Chia căn - 🆕 - Phần I

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Cài đặt

```cpp
int n, q, a[N];

// Mảng đếm giá trị
int cnt[N];

// Lưu những giá trị cần phải xét
vector<int> value;
vector<vector<int>> prefix_sums;


// Phần khởi tạo
void init(){
    for(int i = 1; i <= n; i++){
        cin >> a[i];
        if (a[i] <= n)
            cnt[a[i]]++;
    }

    for(int x = 1; x <= n; x++){
        // Điều kiện để giá trị x được xét là có số lần xuất hiện ít nhất x lần, có không quá 2 * sqrt(n) giá trị cần xét
        if(cnt[x] >= x){
            value.push_back(x);

            // Mảng cộng dồn phục vụ việc đếm số lượng giá trị x nằm trong một đoạn liên tiếp với độ phức tạp thời gian O(1)
            vector<int> prefix_sum(n + 1);
            for(int i = 1; i <= n; i++){
                prefix_sum[i] = prefix_sum[i - 1] + (a[i] == x);
            }
            prefix_sums.push_back(prefix_sum);
        }
    }
}

// Phần truy vấn
int query(int l, int r){
    int answer = 0;

    for(int i = 0, _ = value.size(); i < _; i++){
        if(prefix_sums[i][r] - prefix_sums[i][l - 1] == value[i]){
            answer++;
        }
    }

    return answer;
}
```

## Template 2 - Quy hoạch động

```cpp
// Tập H lưu mã hash của các xâu trong tập S
unoredered_set<int64_t> H;

...

// Sử dụng index từ 1 sẽ thuận tiện hơn trong bài toán này
T = "#" + T;

for(int i = 1; i < T.size(); i++){
    for(int j = i; j >= 1; j--){
        // Tính hash của xâu con T[j...i]
        int64_t hash_value = get_hash(j, i);

        // Nếu trong tâp S có tồn tại xâu bằng với xâu con này
        if(H.count(hash_value)){
            count[i] += count[j - 1];
        }
    }
}
```

## Template 3 - Chia căn

```cpp
// Tập H[i] lưu mã hash của các xâu độ dài i trong tập S
unordered_set<int64_t> H[N];

// Danh sách các độ dài xâu khác nhau của các xâu trong tập S
vector<int> lengths;

...

T = "#" + T;

for(int i = 1; i < T.size(); i++){
    for(int &p : lengths){
        int64_t hash_value = get_hash(i - p + 1, i);

        if(H[p].count(hash_value)){
            count[i] += count[i - p];
        }
    }
}
```

## Template 4 - Quy hoạch động

```cpp
// d là số lượng khối lượng khác nhau
// W[i] là khối lương của nhóm thứ i
// c[i] là số lượng của nhóm thứ i

for(int i = 1; i <= d; i++){
    for(int p = 0; p <= T; p++){
        // k là số lượng vật lấy ở trong nhóm thứ i
        for(int k = 0; k * W[i] <= p, k <= c[i]; k++){
            if(possible[i - 1][p - k * W[i]])
                possible[i][p] = true;
        }
    }
}
```

## Template 5 - Quy hoạch động

```cpp
// last[u] lưu lại vị trí gần nhất mà possible[i - 1][p'] = true sao cho p' mod W[i] = u

for(int i = 1; i <= d; i++){
    memset(last, -1, sizeof last);
    for(int p = 0; p <= T; p++){
        // Cần phải sử dụng <= c[i] vật
        if(last[p % W[i]] != -1 && (p - last[p % W[i]]) / W[i] <= c[i]){
            possible[i][p] = true;
        }
        if(possible[i - 1][p]){
            last[p % W[i]] = p;
        }
    }
}
```

## Template 6 - Thuật toán cải tiến

```cpp
// Tham số value là giá trị cần thêm hoặc xóa
// Tham số delta là 1 tương ứng với thêm, -1 là xóa

int current_answer;

void update(long long value, int delta){
    // Khi thay đổi giá trị trong mảng đếm đồng thời cập nhật lại đáp án hiện tại
    current_answer -= count[value] * count[value] * value;
    count[value] += delta;
    current_answer += count[value] * count[value] * value;
}
```

## Template 7 - Thuật toán Mo

```cpp
struct query{
    int l, r;  // hai đầu mút của truy vấn
    int id;    // chỉ số của truy vấn, vì sau khi sắp xếp ta sẽ mất thứ tự ban đầu
}

bool cmp(const query &a, const query &b){
    if(a.l / S != b.l / S) // nếu đầu mút trái của hai truy vấn thuộc hai nhóm khác nhau
        return a.l < b.l;  // sắp xếp dựa trên đầu mút trái
       
    // ngược lại nếu chỉ số nhóm của đầu mút trái lẻ thì sắp xếp không tăng theo đầu mút phải
    if((a.l / S) % 2 == 1)
        return a.r < b.r;
    else
        return a.r > b.r
}
```

## Template 8 - Cài đặt mẫu

```cpp
long long current_answer = 0;

void update(long long value, int delta){
    current_answer -= cnt[value] * cnt[value] * value * delta;
    cnt[val] += delta;
    current_answer += cnt[value] * cnt[value] * value * delta;
}

int main(){
    //...
    
    sort(q + 1, q + Q + 1, cmp);
    
    // l, r là đầu mút của đoạn đang xét hiện tại
    int l = 1, r = 0;
    for(int i = 1; i <= Q; i++){
        // Cần di chuyển hai đầu mút l, r đến truy vấn mới
        while(l < q[i].l) update(a[l++], -1);
        while(l > q[i].l) update(a[--l], 1);
        while(r < q[i].r) update(a[++r], 1);
        while(r > q[i].r) update(a[r--], -1);
        ans[q[i].id] = current_answer;
    }
    
    //...
}
```

## Template 9 - Cài đặt

```cpp
// sum[b] là tổng của block thứ b

void update(int i, int x){
    sum[i / S] -= a[i];
    a[i] = x;
    sum[i / S] += a[i];
}
```

## Template 10 - Cài đặt

```cpp
int sum(int l, int r){
    int answer = 0;
    
    // Block chứa l và r
    int block_l = l / S;
    int block_r = r / S;
    
    
    // Trường hợp l và r nằm cùng block phải xử lí riêng
    if(block_l == block_r){
        for(int i = l; i <= r; i++){
            answer += a[i];
        }
    }else{

        // Tính tổng những phần thừa hai bên
        for(int i = l; i < (block_l + 1) * S; i++){
            answer += a[i];
        }
        for(int i = block_r * S; i <= r; i++){
            answer += a[i];
        }
        
        // Tính tổng những block nằm hoàn toàn trong truy vấn
        for(int i = block_l + 1; i < block_r; i++){
            answer += sum[i];
        }
    }
    
    return answer;
}
```

## Template 11 - Bài toán gốc

```cpp
void update_block(int block_l, int block_r, int x){
    for(int i = l; i <= r; i++){
        lazy[i] += x;
    }
}
```

## Template 12 - Bài toán gốc

```cpp
// count[i][j] là số lượng giá trị j nằm trong block i
map<int, int> count[];

void apply_lazy(int b){
    count[b].clear();

    // Cập nhật lazy[b] vào từng phần tử trong block b
    for(int i = b * S; i < (b + 1) * S; i++){
        a[i] += lazy[b];
        count[b][a[i]]++;
    }

    lazy[b] = 0;
}

// Cập nhật thủ công từ phần tử l đến r
void manual_update(int l, int r, int x){
    int b = l / S;
    for(int i = l; i <= r; i++){
        count[b][a[i]]--;
        
        if(count[b][a[i]] == 0){
            count[b].erase(a[i]);
        }
        
        a[i] += x;
        count[b][a[i]]++;
    }
}

void update(int l, int r, int x){
    int block_l = l / S;
    int block_r = r / S;

    // Không quên trường hợp đặc biệt l, r nằm cùng trong một block
    if(block_l == block_r){
        apply_lazy(block_l);
        manual_update(l, r, x);
    }else{
        update_block(block_l, block_r, x);
        
        // Phải cập nhật lazy vào các block chứa l, r trước khi cập nhật phần thừa
        apply_lazy(block_l);
        apply_lazy(block_r);

        // Phần thừa
        manual_update(l, (block_l + 1) * S - 1, x);
        manual_update(block_r * S, r, x);
    }
}
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/algo/data-structures/sqrt-decomposition-I-new>)
- [Mở bản Markdown offline](<../../Chia căn/Chia căn - 🆕 - Phần I.md>)

Các tên bài toán hoặc bộ bài tập được nhắc trong nội dung:

- `Bài toán này tuy không sử dụng thuật toán Mo, nhưng sẽ là tiền đề khi tìm hiểu`
- `VNOJ - D-Query`
- `Codeforces 877E - Ann and books`
- `Codeforces 617E - XOR and Favorite Number`
- `VNOJ - Inversion counting`
- `VNOJ - Minimum distance`
- `VNOJ - Vua Kẹo`
- `Codeforces 13E - Holes`
- `VNOJ - Educational SQRT Contest 1`
- `VNOJ - Educational SQRT Contest 2`
- `VNOI: Các bài toán chia căn trên Codeforces được phân loại theo cách làm.`

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
