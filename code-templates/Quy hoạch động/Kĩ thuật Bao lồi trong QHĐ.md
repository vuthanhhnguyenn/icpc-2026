---
title: "Kĩ thuật Bao lồi trong QHĐ"
category: "Quy hoạch động"
source: "https://wiki.vnoi.info/algo/dp/cht"
source_markdown: ../../Quy hoạch động/Kĩ thuật Bao lồi trong QHĐ.md
code_blocks: 14
---

# Kĩ thuật Bao lồi trong QHĐ

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Ví dụ 1: VNOJ_-_Phân_nhóm

```cpp
// Tham khảo: https://wcipeg.com/wiki/Convex_hull_trick/acquire.cpp
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const int N = 3e5 + 7;
int n;
pair<int, int> p[N];

int ptr; // Con trỏ lưu vị trí của đường thẳng trả về kết quả của truy vấn trước đó
vector<ll> A; //  Hệ số góc  của các đường thẳng trong bao lồi
vector<ll> B; // Tung độ gốc của các đường thẳng trong bao lồi

// Trả về true nếu l1 hoặc l3 luôn tốt hơn l2
bool bad(int l1, int l2, int l3) {
    /*
    l1 và l2 giao ở x = (b1 - b2) / (a2 - a1)
    l1 và l3 giao ở x = (b1 - b3) / (a3 - a1)
    Nhân chéo để loại bỏ phép chia
    */
    return (B[l3] - B[l1]) * (A[l1] - A[l2]) < (B[l2] - B[l1]) * (A[l1] - A[l3]);
}

// Thêm đường thẳng mới (có hệ số góc nhỏ nhất)
void add(ll a, ll b) {
    // Đầu tiên, thêm đường thẳng vào cuối
    A.push_back(a);
    B.push_back(b);
    // Nếu đường thẳng áp chót không còn "tiềm năng" thì loại bỏ
    // Lặp lại nhiều lần nếu cần thiết
    while (A.size() >= 3 && bad(A.size() - 3, A.size() - 2, A.size() - 1)) {
        A.erase(A.end() - 2);
        B.erase(B.end() - 2);
    }
}

// Trả về tọa độ y nhỏ nhất với giá trị x cho trước
ll query(ll x) {
    // Nếu ta đã loại bỏ đường thẳng tốt nhất cho truy vấn trước đó
    // thì đường thẳng vừa được thêm vào sẽ là đường thẳng tốt nhất mới
    if (ptr >= A.size())
        ptr = A.size() - 1;
    // Đường thẳng tốt hơn luôn ở bên phải, vì giá trị truy vấn không giảm
    while (ptr < A.size() - 1 && A[ptr + 1] * x + B[ptr + 1] < A[ptr] * x + B[ptr])
        ++ptr;
    return A[ptr] * x + B[ptr];
}

int main() {
    cin >> n;
    for (int i = 0; i < n; ++i)
        cin >> p[i].first >> p[i].second;

    sort(p, p + n);
    int cnt = 0;
    for (int i = 0; i < n; ++i) {
        // Loại bỏ các hình chữ nhật không quan trọng
        while (cnt > 0 && p[cnt - 1].second <= p[i].second)
            --cnt;
        p[cnt++] = p[i];
    }

    ll cost;
    add(p[0].second, 0);
    // Ban đầu, đường thẳng tốt nhất có thể là
    // bất kỳ đường thẳng nào trong trong bao lồi
    ptr = 0;
    for (int i = 0; i < n; ++i) {
        cost = query(p[i].first);
        if (i < n - 1)
            add(p[i + 1].second, cost);
    }
    cout << cost << '\n';
}
```

## Template 2 - Ví dụ 3: HARBINGERS (CEOI_2009)

```cpp
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

typedef pair<int, int> Line;
#define X first
#define Y second

const int N = 1e5 + 9;
const ll INF = (ll)1e18;

struct operation {
    int pos, top;
    Line overwrite;
    operation(int _p, int _t, Line _o) {
        pos = _p; top = _t; overwrite = _o;
    }
};
vector<operation> undoLst;
Line lines[N];
int n, top;

ll eval(Line line, ll x) { return line.X * x + line.Y; }
bool bad(Line a, Line b, Line c) {
    return (double)(b.Y - a.Y) / (a.X - b.X) >= (double)(c.Y - a.Y) / (a.X - c.X);
}

ll getMin(ll coord) {
    int l = 0, r = top - 1; ll ans = eval(lines[l], coord);
    while (l < r) {
        int mid = l + r >> 1;
        ll x = eval(lines[mid], coord);
        ll y = eval(lines[mid + 1], coord);
        if (x > y) l = mid + 1; else r = mid;
        ans = min(ans, min(x, y));
    }
    return ans;
}

bool insertLine(Line newLine) {
    int l = 1, r = top - 1, k = top;
    while (l <= r) {
        int mid = l + r >> 1;
        if (bad(lines[mid - 1], lines[mid], newLine)) {
            k = mid; r = mid - 1;
        }
        else l = mid + 1;
    }
    undoLst.push_back(operation(k, top, lines[k]));
    top = k + 1;
    lines[k] = newLine;
    return true;
}

void undo() {
    operation ope = undoLst.back(); undoLst.pop_back();
    top = ope.top; lines[ope.pos] = ope.overwrite;
}

ll f[N], S[N], V[N], d[N];
vector<Line> a[N];

void dfs(int u, int par) {
    if (u > 1)
        f[u] = getMin(V[u]) + S[u] + V[u] * d[u];
    insertLine(make_pair(-d[u], f[u]));
    for (vector<Line>::iterator it = a[u].begin(); it != a[u].end(); ++it) {
        int v = it->X;
        int uv = it->Y;
        if (v == par) continue;
        d[v] = d[u] + uv;
        dfs(v, u);
    }
    undo();
}

int main() {
    cin.tie(NULL)->sync_with_stdio(false);
    cin >> n;
    for (int i = 1; i < n; ++i) {
        int u, v, c;
        cin >> u >> v >> c;
        a[u].emplace_back(v, c);
        a[v].emplace_back(u, c);
    }
    for (int i = 2; i <= n; ++i) cin >> S[i] >> V[i];
    dfs(1, 0);
    for (int i = 2; i <= n; ++i) cout << f[i] << ' ';
}
```

## Template 3 - Cài đặt

```cpp
struct Line {
    // Line: y = ax + b
    int a, b;
    // các đường thẳng được sắp xếp theo hệ số góc a
    bool operator<(const Line& o) const { return a < o.a; }
};
multiset<Line> myLC;
```

## Template 4 - Cài đặt

```cpp
const double INF = 1/.0;
struct Line {
    int a, b;
    mutable double p; // như định nghĩa, p trong myLC cũng sẽ có thứ tự tăng dần
    bool operator<(const Line& o) const { return a < o.a; }
};
multiset<Line> myLC;
```

## Template 5 - Cài đặt

```cpp
const double INF = 1/.0;
struct Line {
    int a, b;
    mutable double p;
    bool operator<(const Line& o) const { return a < o.a; }
};
multiset<Line> myLC;

// trả về 'true' nếu x->p >= y->p
bool isect(multiset<Line>::iterator x, multiset<Line>::iterator y) {
    //// tính x->p
    if (y == myLC.end()) {
        // không tồn tại y
        // => x là đường thẳng cuối cùng
        // => x->p = +inf
        x->p = INF;
        return false; // trả về 'false' vì mục đích cài đặt
    }
    if (x->a == y->a) {
        // x và y song song
        // => hàm nào có b lớn hơn thì "tiềm năng"
        if (x->b > y->b)
            x->p = INF;
        else x->p = -INF;
    }
    else {
        // 2 đường thẳng giao nhau
        // => x->p là vị trí giao nhau đó
        x->p = (double)(y->b - x->b) / (x->a - y->a);
    }
    return x->p >= y->p;
}

void add(int a, int b) {
    ...
}
```

## Template 6 - Cài đặt

```cpp
const double INF = 1/.0;
struct Line {
    int a, b;
    mutable double p;
    bool operator<(const Line& o) const { return a < o.a; }
};
multiset<Line> myLC;

bool isect(multiset<Line>::iterator x, multiset<Line>::iterator y) {
    // rút gọn cài đặt nhưng ý nghĩa vẫn không thay đổi
    if (y == myLC.end()) return x->p = INF, false;
    if (x->a == y->a) x->p = (x->b > y->b) ? INF : -INF;
    else x->p = (double)(y->b - x->b) / (x->a - y->a);
    return x->p >= y->p;
}

void add(int a, int b) {
    //// đầu tiên, ta thêm y=ax+b vào 'myLC'
    // từ C++11 trở đi, ta có thể sử dụng từ khoá 'auto' để thay thế
    // 'multiset<Line>::iterator' vì sự tiện lợi và ngắn gọn
    multiset<Line>::iterator x = myLC.insert({ a, b, 0 }); // p=0 là không có 
    // 'multiset::insert' trả về con trỏ đến vị trí mà Line được thêm vào
    
    //// tiếp theo, ta cần xoá các đường thẳng "không tiềm năng"
    //// liền sau 'x' và tính `x->p`
    // hàm 'next' trả về con trỏ đến vị trí liền sau của 'x' trong myLC
    multiset<Line>::iterator y = next(x);
    // "isect(x, y)" trả về 'true' nếu 'y' không còn
    // là hàm "tiềm năng" => xoá 'y' và tiếp tục vòng lặp
    while (isect(x, y)) y = myLC.erase(y);
    // hàm 'erase' sẽ xoá 'y' và trả về con trỏ đến vị trí liền sau
    // của 'y' trong myLC
    //// sau bước này, các liền sau của 'x' đều là các hàm "tiềm năng"
    
    //// sau khi đã tính được 'x->p'
    //// ta cần kiểm tra xem 'x' có phải một "hàm tiềm năng" hay không
    if (x != myLC.begin()) {
        // hàm 'prev' trả về con trỏ đến vị trí liền trước của 'x' trong myLC
        y = prev(x);
        if (isect(y, x)) isect(y, myLC.erase(x));
        // sau bước này, 'y->p' đã được tính lại dù có xoá 'x' hay không
    }

    //// cuối cùng, ta cần xoá các đường thẳng "không tiềm năng" trước 'x'
    //// NOTE: 'y' là con trỏ đến vị trí liền trước của 'x', có 2 trường hợp:
    //// - 'x' là một đường thẳng "không tiềm năng":
    ////   + sau khi xoá 'x', myLC vẫn duy trì các 'p' tăng dần như cũ
    ////     => các dòng code tiếp theo sẽ không thay đổi bất cứ thứ gì
    //// - 'x' là một đường thẳng "tiềm năng":
    ////   + như ở phần mô tả cài đặt, ta cần xoá một số đường thẳng
    ////     trở nên "không tiềm năng" sau khi thêm 'x'
    while (y != myLC.begin()) {
        // lưu ý, từ đây sẽ ta tận dụng lại biến 'x' nên 'x' không còn là
        // đường thẳng được thêm vào nữa
        x = prev(y);
        if (x->p >= y->p) {
            // 'y' trở nên "không tiềm năng" => xoá 'y' và tính lại 'x->p'
            isect(x, myLC.erase(y));
            y = x; // đặt lại 'y' là đường thẳng liền trước của 'y' cũ
        }
        else {
            // 'y' và các đường thẳng phía trước là "tiềm năng"
            // => thoát khỏi vòng lặp
            break;
        }
    }
}
```

## Template 7 - Cài đặt

```cpp
const double INF = 1/.0;
struct Line {
    int a, b;
    mutable double p;
    bool operator<(const Line& o) const {
        // nếu a = b = INT_MAX thì so sánh theo p
        // o.p lúc này chính là x đã được truyền vào hàm
        if (o.a == INT_MAX && o.b == INT_MAX) return p < o.p;
        return a < o.a;
    }
};
multiset<Line> myLC;

bool isect(multiset<Line>::iterator x, multiset<Line>::iterator y) {
    if (y == myLC.end()) return x->p = INF, false;
    if (x->a == y->a) x->p = (x->b > y->b) ? INF : -INF;
    else x->p = (double)(y->b - x->b) / (x->a - y->a);
    return x->p >= y->p;
}

void add(int a, int b) {
    // rút gọn cài đặt nhưng ý nghĩa vẫn không thay đổi
    auto x = myLC.insert({ a, b, 0 }), y = next(x);
    while (isect(x, y)) y = myLC.erase(y);
    if ((y = x) != myLC.begin() && isect(--y, x)) isect(y, myLC.erase(x));
    // ở đây, ta có thể tiếp tục rút gọn bằng cách hoán đổi
    // ý nghĩa của 'x' và 'y' => giảm 1 lần gán 'x=y' hoặc 'y=x'
    while ((x = y) != myLC.begin() && (--x)->p >= y->p)
        isect(x, myLC.erase(y)), y = x;
}

int query(int x) {
    // tìm đường thẳng đầu tiên có it->p >= x
    // => đoạn thẳng mà đường thẳng này "quản lý" chắc chắn chứa x
    Line l = *myLC.lower_bound({ INT_MAX, INT_MAX, x });
    return l.a * x + l.b;
}
```

## Template 8 - Cài đặt

```cpp
const double INF = 1/.0;
struct Line {
    int a, b;
    mutable double p;
    bool operator<(const Line& o) const {
        if (o.a == INT_MAX && o.b == INT_MAX) return p < o.p;
        return a < o.a;
    }
};
struct LineContainer {
    multiset<Line> myLC;
    bool isect(multiset<Line>::iterator x, multiset<Line>::iterator y) {
        if (y == myLC.end()) return x->p = INF, false;
        if (x->a == y->a) x->p = (x->b > y->b) ? INF : -INF;
        else x->p = (double)(y->b - x->b) / (x->a - y->a);
        return x->p >= y->p;
    }
    void add(int a, int b) {
        auto x = myLC.insert({ a, b, 0 }), y = next(x);
        while (isect(x, y)) y = myLC.erase(y);
        if ((y = x) != myLC.begin() && isect(--y, x)) isect(y, myLC.erase(x));
        while ((x = y) != myLC.begin() && (--x)->p >= y->p)
            isect(x, myLC.erase(y)), y = x;
    }
    int query(int x) {
        Line l = *myLC.lower_bound({ INT_MAX, INT_MAX, x });
        return l.a * x + l.b;
    }
};
```

## Template 9 - Cài đặt

```cpp
int f(int a, int b) {
    int res = a / b;
    if (a % b) {
        if (a > 0 && b < 0) --res;
        if (a < 0 && b > 0) --res;
    }
    return res;
}
```

## Template 10 - Cài đặt

```cpp
int f(int a, int b) {
    int res = a / b;
    if (a % b && (a ^ b) < 0) --res;
    return res;
}
```

## Template 11 - Cài đặt

```cpp
int f(int a, int b) {
    return a / b - ((a ^ b) < 0 && a % b);
}
```

## Template 12 - Cài đặt

```cpp
// với double, sử dụng INF = 1/.0 và div(a,b) = a/b
const int INF = INT_MAX;
struct Line {
    int a, b;
    mutable int p;
    bool operator<(const Line& o) const {
        if (o.a == INT_MAX && o.b == INT_MAX) return p < o.p;
        return a < o.a;
    }
};
struct LineContainer {
    multiset<Line> myLC;
    int div(int a, int b) { // floored division
        return a / b - ((a ^ b) < 0 && a % b);
    }
    bool isect(multiset<Line>::iterator x, multiset<Line>::iterator y) {
        if (y == myLC.end()) return x->p = INF, false;
        if (x->a == y->a) x->p = (x->b > y->b) ? INF : -INF;
        else x->p = div(y->b - x->b, x->a - y->a);
        return x->p >= y->p;
    }
    void add(int a, int b) {
        auto x = myLC.insert({ a, b, 0 }), y = next(x);
        while (isect(x, y)) y = myLC.erase(y);
        if ((y = x) != myLC.begin() && isect(--y, x)) isect(y, myLC.erase(x));
        while ((x = y) != myLC.begin() && (--x)->p >= y->p)
            isect(x, myLC.erase(y)), y = x;
    }
    int query(int x) {
        Line l = *myLC.lower_bound({ INT_MAX, INT_MAX, x });
        return l.a * x + l.b;
    }
};
```

## Template 13 - Bài toán 1: Codeforces_-_660F_(Bear_and_Bowling_4)

```cpp
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const int N = 2e5 + 8;
int n, a[N];
ll prf1[N], prf2[N];

// với double, sử dụng INF = 1/.0 và div(a,b) = a/b
const ll INF = LLONG_MAX;
struct Line {
    ll a, b;
    mutable ll p;
    bool operator<(const Line& o) const {
        if (o.a == LLONG_MAX && o.b == LLONG_MAX) return p < o.p;
        return a < o.a;
    }
};
struct LineContainer {
    multiset<Line> myLC;
    ll div(ll a, ll b) { // floored division
        return a / b - ((a ^ b) < 0 && a % b);
    }
    bool isect(multiset<Line>::iterator x, multiset<Line>::iterator y) {
        if (y == myLC.end()) return x->p = INF, false;
        if (x->a == y->a) x->p = (x->b > y->b) ? INF : -INF;
        else x->p = div(y->b - x->b, x->a - y->a);
        return x->p >= y->p;
    }
    void add(ll a, ll b) {
        auto x = myLC.insert({ a, b, 0 }), y = next(x);
        while (isect(x, y)) y = myLC.erase(y);
        if ((y = x) != myLC.begin() && isect(--y, x)) isect(y, myLC.erase(x));
        while ((x = y) != myLC.begin() && (--x)->p >= y->p)
            isect(x, myLC.erase(y)), y = x;
    }
    ll query(ll x) {
        Line l = *myLC.lower_bound({ LLONG_MAX, LLONG_MAX, x });
        return l.a * x + l.b;
    }
};

int main() {
    cin.tie(NULL)->sync_with_stdio(false);
    cin >> n;
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        prf1[i] = prf1[i - 1] + 1LL * a[i] * i;
        prf2[i] = prf2[i - 1] + a[i];
    }

    LineContainer cht;
    ll ans = 0;
    for (int i = 1; i <= n; ++i) {
        ll k = 1 - i;
        ll m = (i - 1) * prf2[i - 1] - prf1[i - 1];
        cht.add(k, m);
        ans = max(ans, cht.query(prf2[i]) + prf1[i]);
    }
    cout << ans << '\n';
}
```

## Template 14 - Bài toán 2: Codeforces_-_455E_(Function)

```cpp
#include <bits/stdc++.h>
using namespace std;

const int N = 1e5 + 9;
int n;
int a[N];
int prf[N];

// với double, sử dụng INF = 1/.0 và div(a,b) = a/b
const int INF = INT_MAX;
struct Line {
    int a, b;
    mutable int p;
    bool operator<(const Line& o) const {
        if (o.a == INT_MAX && o.b == INT_MAX) return p < o.p;
        return a < o.a;
    }
};
struct LineContainer {
    multiset<Line> myLC;
    int div(int a, int b) { // floored division
        return a / b - ((a ^ b) < 0 && a % b);
    }
    bool isect(multiset<Line>::iterator x, multiset<Line>::iterator y) {
        if (y == myLC.end()) return x->p = INF, false;
        if (x->a == y->a) x->p = (x->b > y->b) ? INF : -INF;
        else x->p = div(y->b - x->b, x->a - y->a);
        return x->p >= y->p;
    }
    void add(int a, int b) {
        auto x = myLC.insert({ a, b, 0 }), y = next(x);
        while (isect(x, y)) y = myLC.erase(y);
        if ((y = x) != myLC.begin() && isect(--y, x)) isect(y, myLC.erase(x));
        while ((x = y) != myLC.begin() && (--x)->p >= y->p)
            isect(x, myLC.erase(y)), y = x;
    }
    int query(int x) {
        Line l = *myLC.lower_bound({ INT_MAX, INT_MAX, x });
        return l.a * x + l.b;
    }
} seg[N << 2];

void addLine(int u, int l, int r, int p, int k, int m) {
    seg[u].add(k, m);
    if (l < r) {
        int mid = (l + r) >> 1;
        if (p <= mid)
            addLine(u << 1, l, mid, p, k, m);
        else addLine(u << 1 | 1, mid + 1, r, p, k, m);
    }
}
void init() {
    for (int i = 1; i <= n; ++i) {
        int k = a[i];
        int m = a[i] * i - prf[i];
        // đổi dấu tham số để truy vấn min
        addLine(1, 1, n, i, -k, -m);
    }
}
int query(int u, int l, int r, int a, int b, int x) {
    if (a <= l && r <= b) {
        // đổi dấu kết quả để truy vấn min
        return -seg[u].query(x);
    }
    if (b < l || r < a) return INT_MAX;

    int mid = (l + r) >> 1, u1 = u << 1, u2 = u1 | 1;
    return min(query(u1, l, mid, a, b, x), query(u2, mid + 1, r, a, b, x));
}

int main() {
    cin.tie(NULL)->sync_with_stdio(false);
    cin >> n;
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        prf[i] = prf[i - 1] + a[i];
    }
    init();

    int m;
    cin >> m;
    while (m--) {
        int x, y;
        cin >> x >> y;
        cout << prf[y] + query(1, 1, n, y - x + 1, y, x - y) << '\n';
    }
}
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/algo/dp/cht>)
- [Mở bản Markdown offline](<../../Quy hoạch động/Kĩ thuật Bao lồi trong QHĐ.md>)

Các tên bài toán hoặc bộ bài tập được nhắc trong nội dung:

- `Sau khi vẽ các đường thẳng lên hệ trục tọa độ (Hình 1), bài toán trở thành: với`
- `VNOJ - NKLEAVES`
- `Ý tưởng chung cho các bài toán sử dụng kĩ thuật bao lồi là ta sẽ cố gắng biến`
- `Trong bài toán này, mục tiêu biến đổi là đưa công thức về dạng $k(l)\times x`
- `Ta có thể phát biểu lại bài toán như sau:`
- `Codeforces - 631E (Product Sum)`
- `Codeforces - 311B (Cats Transport)`
- `Codeforces - 673E (Levels and Regions)`
- `Codeforces - 1179D (Fedor Runs for President)`
- `Codeforces Gym - 105383G (Game of Rounding)`

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
