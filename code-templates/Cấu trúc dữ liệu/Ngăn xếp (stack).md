---
title: "Ngăn xếp (stack)"
category: "Cấu trúc dữ liệu"
source: "https://wiki.vnoi.info/algo/data-structures/Stack"
source_markdown: ../../Cấu trúc dữ liệu/Ngăn xếp (stack).md
code_blocks: 10
---

# Ngăn xếp (stack)

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Cài đặt thủ công

```cpp
const int MAXN = 1e5 + 2;

int st[MAXN];
int top = 0;

void push(int x) // thêm x vào cuối Stack
{
    ++top;
    st[top] = x;
}

void pop() // loại bỏ phần tử ở cuối Stack
{
    assert(top); // đảm bảo Stack đang chứa ít nhất 1 phần tử
    --top;
}

int peek() // trả về giá trị của phần tử ở đỉnh Stack
{
    return st[top];
}
```

## Template 2 - Sử dụng thư viện chuẩn

```cpp
#include <iostream>
#include <stack>

using namespace std;

int main()
{
    stack<int> st;
    st.push(5); // thêm 5 vào stack
    st.push(10); // thêm 10 vào stack
    cout << st.top() << endl; // In ra 10
    st.pop(); // loại bỏ phần tử ở cuối
    cout << st.top() << endl; // In ra 5
    return 0;
}
```

## Template 3 - Cách giải

```cpp
// xử lý toán tử và cập nhật trực tiếp vào mảng val
void process_op(vector<int>& val, char op)
{
    // l, r là 2 toán hạng, op là dấu giữa chúng
    int r = val.back(); val.pop_back();
    int l = val.back(); val.pop_back();
    switch(op)
    {
    case '+':  val.push_back(l + r); break;
    case '-': val.push_back(l - r); break;
    }
}

// tính giá trị của biểu thức biểu diễn bởi s
int evaluate(string s)
{
    vector<int> val;
    vector<char> op;
    for (int i = 0; i < (int)s.size(); ++i)
    {
        if (isdigit(s[i]))
        {
            int number = 0; // giá trị của toán hạng đang xét
            while (i < (int)s.size() && isdigit(s[i]))
            {
                number = number * 10 + s[i] - '0';
                ++i;
            }
            val.push_back(number);
            --i; // cẩn thận với index!
        }
        else
        {
            if (!op.empty())
            {
                process_op(val, op.back()); // xử lý biểu thức từ trái sang phải
                op.pop_back();
            }
            op.push_back(s[i]);
        }
    }

    if (!op.empty())
    {
        process_op(val, op.back());
        op.pop_back();
    }

    return val.back();
}
```

## Template 4 - Cách giải

```cpp
// Trả về 2 nếu là nhân hoặc chia, 1 nếu là cộng hoặc trừ
int priority(char op)
{
    if (op == '+' || op == '-') return 1;
    else return 2;
}
```

## Template 5 - Cách giải

```cpp
void process_op(vector<int>& val, char op)
{
    int r = val.back(); val.pop_back();
    int l = val.back(); val.pop_back();
    switch(op)
    {
    case '+': val.push_back(l + r); break;
    case '-': val.push_back(l - r); break;
    case '*': val.push_back(l * r); break;
    case '/': val.push_back(l / r); break;
    }
}

int evaluate(string s)
{
    // ...
    for (int i = 0; i < (int)s.size(); ++i)
    {
        if (isdigit(s[i]))
        {
            // ...
        }
        else
        {
            char cur_op = s[i]; // toán tử hiện tại
            while (!op.empty() && priority(op.back()) >= priority(cur_op))
            // xử lý các toán tử ngay trước nó có độ ưu tiên bằng hoặc lớn hơn
            // chú ý rằng nếu thay dấu >= bằng dáu > thì đápđáp
            {
                process_op(val, op.back());
                op.pop_back();
            }
            op.push_back(cur_op);
        }
    }
    // do danh sách toán tử có độ ưu tiên tăng dần nên ta có thể xử lý
    // lần lượt như trong bài toán chỉ có + và -
    // chú ý là ta xử lý ngược từ đáy về đầu, nên các toán tử được xử lý
    // sẽ tạo thành một dãy giảm theo thứ tự ưu tiên
    while (!op.empty())
    {
        process_op(val, op.back());
        op.pop_back();
    }
    return val.back();
}
```

## Template 6 - Cài đặt

```cpp
stack<int> st;
vector<pair<int, int>> matches; // lưu các cặp dấu ngoặc tương ứng

bool solve(string s)
{
    int n = (int)s.size();
    for (int i = 0; i < n; ++i)
    {
        if (s[i] == '(') // chỉ đẩy dấu ngoặc mở vào Stack
            st.push(i);
        else
        {
            if (st.empty()) return false; // dãy không phải là dãy ngoặc đúng
            matches.push_back({st.top(), i}); // tìm thấy một cặp tương ứng
            st.pop();
        }
    }
    if (!st.empty()) return false; // nếu Stack không rỗng thì dãy không đúng
    return true;
}
```

## Template 7 - Sử dụng Stack để khử đệ quy

```cpp
void dfs(int start)
{
    visited[start] = true; // đánh dầu đỉnh đã thăm
    for (int u : adj[start]) // với các đỉnh thuộc danh sách kề của đỉnh đang xét
    {
        if (visited[u])
            continue;
        dfs(u); // đệ quy: thăm u
    }
}
```

## Template 8 - Sử dụng Stack để khử đệ quy

```cpp
void dfs(int start)
{
    stack<int> st;
    st.push(start); // ta bắt đầu từ đỉnh "start"

    while (!st.empty())
    {
        int v = st.top(); // thăm đỉnh v ở đỉnh Stack
        st.pop(); // loại bỏ đỉnh v khỏi Stack do đã thăm
        visited[v] = true; // đánh dấu v đã thăm

        for (int u : adj[v]) // xét các đỉnh của đồ thị chung cạnh với v
        {
            if (visited[u]) // nếu đã thăm thì thôi
                continue;
            st.push(u); // đẩy đỉnh u vào Stack thay vì gọi đệ quy đến u
        }
    }
}
```

## Template 9 - Cài đặt

```cpp
stack<int> st;

for (int i = 1; i <= n; ++i)
{
    while (!st.empty() && a[st.top()] <= a[i])
        st.pop();
    int ans = -1;
    if (!st.empty())
        ans = st.top();
    cout << ans << ' ';
    st.push(i);
}
```

## Template 10 - Hình chữ nhật lớn nhất trong lưới ô vuông

```cpp
for (int i = 1; i <= m; ++i) h[i] = 0;
for (int k = 1; k <= n; ++k)
{
    for (int j = 1; j <= m; ++j)
    {
        if (grid[k][j] == 1) ++h[j];
        else h[j] = 0;
    }
    // giải bài toán tìm hình chữ nhật lớn nhất trong các cột...
}
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/algo/data-structures/Stack>)
- [Mở bản Markdown offline](<../../Cấu trúc dữ liệu/Ngăn xếp (stack).md>)

Các tên bài toán hoặc bộ bài tập được nhắc trong nội dung:

- `Đây là bài toán dễ hơn của Expression Parsing.`
- `280B - Codeforces`
- `1132G - Codeforces`
- `Tham khảo thêm tại: VNOI Problem List`

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
