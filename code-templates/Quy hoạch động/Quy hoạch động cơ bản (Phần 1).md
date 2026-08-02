---
title: "Quy hoạch động cơ bản (Phần 1)"
category: "Quy hoạch động"
source: "https://wiki.vnoi.info/algo/dp/basic-dynamic-programming-1.md"
source_markdown: ../../Quy hoạch động/Quy hoạch động cơ bản (Phần 1).md
code_blocks: 13
---

# Quy hoạch động cơ bản (Phần 1)

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Thuật toán đệ quy

```cpp
// Tính số cách sắp xếp n cái ghế
int solve(int n)
{
    // Trường hợp cơ bản
    if (n == 1)
        return 3;
    if (n == 2)
        return 8;
    // Bước đệ quy
    return 2 * solve(n - 1) + 2 * solve(n - 2);
}
```

## Template 2 - Tối ưu thuật toán đệ quy

```cpp
int d[100010];

int solve(int n)
{
    if (n == 1)
        return 3;
    else if (n == 2)
        return 8;
    else if (d[n] != 0)
        return d[n];
    else
    {
        d[n] = 2 * f(n - 1) + 2 * f(n - 2);
        return d[n];
    }
}
```

## Template 3 - Code mẫu:

```cpp
#include <iostream>
using namespace std;

long long n, f[100010];

int main()
{
    cin >> n;
    f[1] = 3;
    f[2] = 8;
    for (int i = 3; i <= n; i++)
        f[i] = 2 * f[i - 1] + 2 * f[i - 2];
    cout << f[n];
    return 0;
}
```

## Template 4 - Code tham khảo:

```cpp
#include <iostream>
using namespace std;

const int N = 1e3 + 10;
int f[N], v[N], n, S;
// Gán f[i] = -1 nếu không thể tìm được một số đồng xu tổng bằng i

int main()
{
    cin >> n >> S;
    for (int i = 1; i <= n; i++)
        cin >> v[i];

    for (int i = 1; i <= S; i++)
        f[i] = -1;

    for (int i = 1; i <= S; i++)
        for (int j = 1; j <= n; j++)
            if (v[j] <= i && f[i - v[j]] != -1)
                {
                    if (f[i] != -1)
                        f[i] = min(f[i], f[i - v[j]] + 1);
                    else
                        f[i] = f[i - v[j]] + 1;
                }
    cout << f[S];
}
```

## Template 5 - Code tham khảo

```cpp
#include <iostream>
using namespace std;

const int N = 1e3 + 10;
int f[N], a[N], n;

int main()
{
    cin >> n;
    for (int i = 1; i <= n; i++)
        cin >> a[i];
    for (int i = 1; i <= n; i++)
        f[i] = 1;
    for (int i = 2; i <= n; i++)
        for (int j = 1; j < i; j++)
            if (a[j] <= a[i])
                f[i] = max(f[i], f[j] + 1);
    int mx = f[1];
    for (int i = 2; i <= n; i++)
        mx = max(mx, f[i]);
    cout << mx;
}
```

## Template 6 - Tìm dãy con không giảm dài nhất

```cpp
#include <iostream>
#include <vector>
using namespace std;

const int N = 1e3 + 10;
int f[N], a[N], d[N], n;

int main()
{
    cin >> n;
    for (int i = 1; i <= n; i++)
        cin >> a[i];
    // Bước QHĐ
    for (int i = 1; i <= n; i++)
    {
        f[i] = 1;
        for (int j = 1; j < i; j++)
            if (a[j] <= a[i] && f[i] < f[j] + 1)
            {
                f[i] = f[j] + 1;
                d[i] = j;
            }
    }
    // Tìm t là vị trí cuối cùng của dãy dài nhất
    int t = 1;
    for (int i = 1; i <= n; i++)
        if (f[i] > f[t])
            t = i;
    // In ra dãy con đó
    vector<int> seq;
    while (t)
    {
        seq.push_back(a[t]);
        t = d[t];
    }
    for (auto i = seq.rbegin(); i != seq.rend(); i++)
        cout << (*i) << ' ';
}
```

## Template 7 - Bố trí phòng họp (mất tính thứ tự so với dãy ban đầu)

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Meeting
{
    Meeting(int aa = 1, int bb = 1, int nn = 1)
    : a(aa), b(bb), num(nn)
    { };
    int a; // Thời điểm bắt đầu cuộc họp
    int b; // Thời điểm kết thúc cuộc họp
    int num; // Số thứ tự của cuộc họp
};

const int N = 1e3 + 10;
int n, f[N], d[N];
Meeting m[N];

// Hàm so sánh để sắp xếp
bool compare(const Meeting& x, const Meeting& y)
{
    return x.a < y.a || (x.a == y.a && x.b < y.b);
}

int main()
{
    cin >> n;
    for (int i = 1; i <= n; i++)
    {
        m[i].num = i;
        cin >> m[i].a >> m[i].b;
    }
    sort(m + 1, m + n + 1, compare);
    // Bước quy hoạch động
    for (int i = 1; i <= n; i++)
    {
        f[i] = 1;
        for (int j = 1; j < i; j++)
            if (m[j].b <= m[i].a && f[i] < f[j] + 1)
            {
                f[i] = f[j] + 1;
                d[i] = j;
            }
    }
    // Truy vết
    int t = 1;
    for (int i = 1; i <= n; i++)
        if (f[i] > f[t])
            t = i;
    vector<int> seq;
    while (t)
    {
        seq.push_back(m[t].num);
        t = d[t];
    }
    for (auto i = seq.rbegin(); i != seq.rend(); i++)
        cout << (*i) << ' ';
}
```

## Template 8 - Cho thuê máy

```cpp
struct Value
{
    Value(int aa = 1, int bb = 1, int cc = 1, int nn = 1)
    : a(aa), b(bb), num(nn)
    { };
    int a; // Thời điểm bắt đầu thuê
    int b; // Thời điểm kết thúc thuê
    int c; // Tiền thuê
    int num; // Số thứ tự
}

const int N = 1e3 + 10;
int n, f[N], d[N];
Value m[N];

bool compare(const Value& x, const Value& y)
{
    return x.a < y.a || (x.a == y.a && x.b < y.b);
}
int main()
{
    // ...
    sort(m + 1, m + n + 1, compare);
    // Bước quy hoạch động
    for (int i = 1; i <= n; i++)
    {
        f[i] = m[i].c;
        for (int j = 1; j < i; j++)
            if (m[j].b <= m[i].a && f[i] < f[j] + m[i].c)
            {
                f[i] = f[j] + m[i].c;
                d[i] = j;
            }
    }
    // ... truy vết
}
```

## Template 9 - Dãy đổi dấu

```cpp
#include <iostream>
using namespace std;

const int N = 1e3 + 10;
int a[N], P[N], Q[N], n, U, L;

int main()
{
    cin >> n >> U >> L;
    for (int i = 1; i <= n; i++)
        cin >> a[i];
    for (int i = 1; i <= n; i++)
    {
        P[i] = 1; Q[i] = 1;
        for (int j = 1; j <= i - L; j++)
        {
            if (a[i] - U <= a[j] && a[j] < a[i])
                Q[i] = max(Q[i], P[j] + 1);
            if (a[j] > a[i] && a[j] <= a[i] + U)
                P[i] = max(P[i], Q[j] + 1);
        }
    }
    int mx = Q[1];
    for (int i = 1; i <= n; i++)
        mx = max(mx, max(P[i], Q[i]));
    cout << mx;
}
```

## Template 10 - Intermediate

```cpp
#include <iostream>
using namespace std;

const int N = 1e3 + 10;
int m, n, a[N][N];
long long f[N][N];

int main()
{
    cin >> n >> m;
    for (int i = 1; i <= m; i++)
        for (int j = 1; j <= n; j++)
            cin >> a[i][j];
    for (int i = 1; i <= m; i++)
        for (int j = 1; j <= n; j++)
            f[i][j] = max(f[i - 1][j], f[i][j - 1]) + a[i][j];
    cout << f[m][n];
}
```

## Template 11 - 2.3. Cài đặt

```cpp
long long L[1010];

for (int i = 1; i <= n; i++)
    for (int j = 1; j <= W; j++)
        if (A[i] <= j)
            L[i][j] = max(L[i - 1][j - A[i]]  + B[i], L[i - 1][j]);
        else
            L[i][j] = L[i - 1][j];
```

## Template 12 - Dãy con có tổng bằng S

```cpp
long long L[1010];

L[0] = 1;
for (int i = 1; i <= n; i++)
    for (int t = S; t >= a[i]; t--)
        if (L[t - a[i]] == 1)
            L[t] = 1;
```

## Template 13 - Chia kẹo

```cpp
#include <iostream>
using namespace std;

const int N = 310;
int n, a[N];
bool L[N][N];

int main()
{
    cin >> n;
    int t = 0;
    for (int i = 1; i <= n; i++)
    {
        cin >> a[i];
        t += a[i];
    }
    for (int i = 0; i <= n; i++)
        L[i][0] = true;
    for (int i = 1; i <= n; i++)
        for (int j = 1; 2 * j <= t; j++)
        {
            L[i][j] |= L[i - 1][j];
            if (a[i] <= j)
                L[i][j] |= L[i - 1][j - a[i]];
        }
    int mx = 0;
    for (int i = 1; 2 * i <= t; i++)
        if (L[n][i])
            mx = i;
    cout << mx << ' ' << t - mx;
}
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/algo/dp/basic-dynamic-programming-1.md>)
- [Mở bản Markdown offline](<../../Quy hoạch động/Quy hoạch động cơ bản (Phần 1).md>)

Các tên bài toán hoặc bộ bài tập được nhắc trong nội dung:

- `Trạng thái là một trường hợp, một bài toán con của bài toán lớn với tham số cho`

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
