---
title: "Nhân ma trận"
category: "Đại số - Giải tích"
source: "https://wiki.vnoi.info/algo/trick/matrix-multiplication"
source_markdown: ../../Đại số - Giải tích/Nhân ma trận.md
code_blocks: 8
---

# Nhân ma trận

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Cài đặt

```cpp
#include <bits/stdc++.h>

using namespace std;

using type = int; // Kiểu dữ liệu các phần tử của ma trận

struct Matrix {
    vector <vector <type> > data;

    // Số lượng hàng của ma trận
    int row() const { return data.size(); }

    // Số lượng hàng của ma trận
    int col() const { return data[0].size(); }

    auto & operator [] (int i) { return data[i]; }

    const auto & operator[] (int i) const { return data[i]; }

    Matrix() = default;

    Matrix(int r, int c): data(r, vector <type> (c)) { }

    Matrix(const vector <vector <type> > &d): data(d) {

        // Kiểm tra các hàng có cùng size không và size có lớn hơn 0 hay không
        // Tuy nhiên không thực sự cần thiết, ta có thể bỏ các dòng /**/ đi
        /**/ assert(d.size());
        /**/ int size = d[0].size();
        /**/ assert(size);
        /**/ for (auto x : d) assert(x.size() == size);
    }

    // In ra ma trận.
    friend ostream & operator << (ostream &out, const Matrix &d) {
        for (auto x : d.data) {
            for (auto y : x) out << y << ' ';
            out << '\n';
        }
        return out;
    }

    // Ma trận đơn  vị
    static Matrix identity(long long n) {
        Matrix a = Matrix(n, n);
        while (n--) a[n][n] = 1;
        return a;
    }

    // Nhân ma trận
    Matrix operator * (const Matrix &b) {
        Matrix a = *this;

        // Kiểm tra điều kiện nhân ma trận
        assert(a.col() == b.row());

        Matrix c(a.row(), b.col());
        for (int i = 0; i < a.row(); ++i)
            for (int j = 0; j < b.col(); ++j)
                for (int k = 0; k < a.col(); ++k)
                    c[i][j] += a[i][k] * b[k][j];
        return c;
    }

    // Lũy thừa ma trận
    Matrix pow(long long exp) {

        // Kiểm tra điều kiện lũy thừa ma trận (là ma trận vuông)
        assert(row() == col());

        Matrix base = *this, ans = identity(row());
        for (; exp > 0; exp >>= 1, base = base * base)
            if (exp & 1) ans = ans * base;
        return ans;
    }
};

int main(){
    Matrix a({
        {1, 2},
        {3, 4}
    });

    Matrix b({
        {0, 10, 100},
        {1,  1,  10}
    });

    cout << a * b << '\n';
    // 2 12 120
    // 4 34 340

    cout << a.pow(3) << '\n';
    // 37 54
    // 81 118

    b = a;
    cout << b << '\n';
    // 1 2
    // 3 4

    b = Matrix::identity(3);
    cout << b << '\n';
    // 1 0 0
    // 0 1 0
    // 0 0 1

    b = Matrix(2, 3);
    cout << b << '\n';
    // 0 0 0
    // 0 0 0

    Matrix c(3, 2);
    cout << c << '\n';
    // 0 0
    // 0 0
    // 0 0
}
```

## Template 2 - Đánh giá

```cpp
Matrix pow(long long exp) {
    Matrix base = *this;
    if (exp == 0) return identity(base.row());
    if (exp == 1) return base;
    Matrix p = pow(exp >> 1);
    p = p * p;
    if (exp & 1) return p * base;
    return p;
}
```

## Template 3 - Cài đặt

```cpp
#include <bits/stdc++.h>

using namespace std;

const int mod = 111539786;

using type = int;

struct Matrix {
    vector <vector <type> > data;

    int row() const { return data.size(); }

    int col() const { return data[0].size(); }

    auto & operator [] (int i) { return data[i]; }

    const auto & operator[] (int i) const { return data[i]; }

    Matrix() = default;

    Matrix(int r, int c): data(r, vector <type> (c)) { }

    Matrix(const vector <vector <type> > &d): data(d) { }

    friend ostream & operator << (ostream &out, const Matrix &d) {
        for (auto x : d.data) {
            for (auto y : x) out << y << ' ';
            out << '\n';
        }
        return out;
    }

    static Matrix identity(long long n) {
        Matrix a = Matrix(n, n);
        while (n--) a[n][n] = 1;
        return a;
    }

    Matrix operator * (const Matrix &b) {
        Matrix a = *this;
        assert(a.col() == b.row());
        Matrix c(a.row(), b.col());
        for (int i = 0; i < a.row(); ++i)
            for (int j = 0; j < b.col(); ++j)
                for (int k = 0; k < a.col(); ++k){
                    c[i][j] += 1ll * a[i][k] % mod * (b[k][j] % mod) % mod;
                    c[i][j] %= mod;
                }
        return c;
    }

    Matrix pow(long long exp) {
        assert(row() == col());
        Matrix base = *this, ans = identity(row());
        for (; exp > 0; exp >>= 1, base = base * base)
            if (exp & 1) ans = ans * base;
        return ans;
    }
};

int main(){
    Matrix a({
        {1, 1},
        {1, 0}
    });

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        Matrix tmp = a.pow(n - 1);
        cout << (tmp[0][0] + tmp[0][1]) % mod << '\n';
    }
}
```

## Template 4 - Cài đặt

```cpp
#include <bits/stdc++.h>

using namespace std;

const int mod  = 1e9;

using type = int;

struct Matrix {
    vector <vector <type> > data;

    int row() const { return data.size(); }

    int col() const { return data[0].size(); }

    auto & operator [] (int i) { return data[i]; }

    const auto & operator[] (int i) const { return data[i]; }

    Matrix() = default;

    Matrix(int r, int c): data(r, vector <type> (c)) { }

    Matrix(const vector <vector <type> > &d): data(d) { }

    friend ostream & operator << (ostream &out, const Matrix &d) {
        for (auto x : d.data) {
            for (auto y : x) out << y << ' ';
            out << '\n';
        }
        return out;
    }

    static Matrix identity(long long n) {
        Matrix a = Matrix(n, n);
        while (n--) a[n][n] = 1;
        return a;
    }

    Matrix operator * (const Matrix &b) {
        Matrix a = *this;
        assert(a.col() == b.row());
        Matrix c(a.row(), b.col());
        for (int i = 0; i < a.row(); ++i)
            for (int j = 0; j < b.col(); ++j)
                for (int k = 0; k < a.col(); ++k){
                    c[i][j] += 1ll * a[i][k] % mod * (b[k][j] % mod) % mod;
                    c[i][j] %= mod;
                }
        return c;
    }

    Matrix pow(long long exp) {
        assert(row() == col());
        Matrix base = *this, ans = identity(row());
        for (; exp > 0; exp >>= 1, base = base * base)
            if (exp & 1) ans = ans * base;
        return ans;
    }
};

int b[15], c[15];

int main(){
    int t;
    cin >> t;
    while (t--) {
        int n, k;
        cin >> k;
        for (int i = 1; i <= k; ++i) cin >> b[i];
        for (int i = 1; i <= k; ++i) cin >> c[i];
        cin >> n;

        if (n <= k) { cout << b[n] << '\n'; continue; }

        // Xây dựng ma trận cơ sở
        Matrix base(k, 1);
        for (int i = 1; i <= k; ++i) base[i - 1][0] = b[i];

        // Xây dựng ma trận hệ số D
        Matrix d(k, k);
        for (int i = 0; i < k - 1; ++i) d[i][i + 1] = 1;
        for (int i = 0; i < k; ++i) d[k - 1][i] = c[k - i];

        Matrix ans = d.pow(n - k) * base;
        cout << ans[k - 1][0] << '\n';
    }
}
```

## Template 5 - Phân tích

```cpp
#include <bits/stdc++.h>

using namespace std;

const int mod = 1e9 + 123;

int n;
int dp[10005][6][6][6];

long long digit_dp(int added, int ewoc, int owoc, int added_odd) {

    // Khi đã chọn đủ n chữ số
    if (added == n) return (!ewoc && owoc == added_odd);

    if (dp[added][ewoc][owoc][added_odd] != -1) return dp[added][ewoc][owoc][added_odd];
    long long cur = 0;

    // Thêm vào 1 số chẵn đã xuất hiện lẻ lần
    if (ewoc)
        cur += digit_dp(added + 1, ewoc - 1, owoc, added_odd) * ewoc;

    // Thêm vào 1 số chẵn đã xuất hiện chẵn lần
    if (ewoc < 5)
        cur += digit_dp(added + 1, ewoc + 1, owoc, added_odd) * (5 - ewoc);

    // Thêm vào 1 số lẻ chưa xuất hiện
    if (added_odd < 5)
        cur += digit_dp(added + 1, ewoc, owoc + 1, added_odd + 1) * (5 - added_odd);

    // Thêm vào 1 số lẻ đã xuất hiện lẻ lần
    if (owoc)
        cur += digit_dp(added + 1, ewoc, owoc - 1, added_odd) * owoc;

    // Thêm vào 1 số lẻ đã xuất hiện chẵn lần
    if (owoc < added_odd)
        cur += digit_dp(added + 1, ewoc, owoc + 1, added_odd) * (added_odd - owoc);

    // Không nhất thiết phải chọn đủ n chữ số
    if (!ewoc && owoc == added_odd) ++cur;

    return dp[added][ewoc][owoc][added_odd] = cur % mod;
}

int solve(int n1) {
    n = n1;
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < 6; ++j)
            for (int k = 0; k < 6; ++k)
                for (int l = 0; l < 6; ++l) dp[i][j][k][l] = -1;

    // Loại trường hợp chọn phải số 0 vô nghĩa bằng cách đặt trước chữ số đầu tiên
    long long tmp1 = digit_dp(1, 1, 0, 0) * 4;

    long long tmp2 = digit_dp(1, 0, 1, 1) * 5;
    return (tmp1 + tmp2) % mod;
}

int main(){
    int n1;
    while (cin >> n1) cout << solve(n1) << '\n';
}
```

## Template 6 - Cài đặt

```cpp
#include <bits/stdc++.h>

using namespace std;

const int mod = 1e9 + 123;

using type = int;

struct Matrix {
    vector <vector <type> > data;

    int row() const { return data.size(); }

    int col() const { return data[0].size(); }

    auto & operator [] (int i) { return data[i]; }

    const auto & operator[] (int i) const { return data[i]; }

    Matrix() = default;

    Matrix(int r, int c): data(r, vector <type> (c)) { }

    Matrix(const vector <vector <type> > &d): data(d) { }

    friend ostream & operator << (ostream &out, const Matrix &d) {
        for (auto x : d.data) {
            for (auto y : x) out << y << ' ';
            out << '\n';
        }
        return out;
    }

    Matrix operator * (const Matrix &b) {
        Matrix a = *this;
        assert(a.col() == b.row());
        Matrix c(a.row(), b.col());
        for (int i = 0; i < a.row(); ++i)
            for (int j = 0; j < b.col(); ++j)
                for (int k = 0; k < a.col(); ++k){
                    c[i][j] += 1ll * a[i][k] % mod * (b[k][j] % mod) % mod;
                    c[i][j] %= mod;
                }
        return c;
    }
};

int last;
int odd_id[6][6];
Matrix coef, base;
vector <Matrix> coef_pow;

int id(int ewoc, int owoc, int added_odd) {
    assert(owoc <= added_odd);
    return ewoc * last + odd_id[added_odd][owoc];
};

// Xây dựng ma trận hệ số
void build_coef() {
    int ans_id = id(5, 5, 5) + 1;
    coef = Matrix(ans_id + 1, ans_id + 1);

    for (int added_odd = 0; added_odd <= 5; ++added_odd)
        for (int ewoc = 0; ewoc <= 5; ++ewoc)
            for (int owoc = 0; owoc <= added_odd; ++owoc) {

                int cur_id = id(ewoc, owoc, added_odd);
                if (ewoc)
                    coef[id(ewoc - 1, owoc, added_odd)][cur_id] += ewoc;

                if (ewoc < 5)
                    coef[id(ewoc + 1, owoc, added_odd)][cur_id] += 5 - ewoc;

                if (added_odd < 5)
                    coef[id(ewoc, owoc + 1, added_odd + 1)][cur_id] += 5 - added_odd;

                if (owoc)
                    coef[id(ewoc, owoc - 1, added_odd)][cur_id] += owoc;

                if (owoc < added_odd)
                    coef[id(ewoc, owoc + 1, added_odd)][cur_id] += added_odd - owoc;

                if (!ewoc && owoc == added_odd) ++coef[ans_id][cur_id];
            }

    coef[ans_id][ans_id] = 1;
}

// Xây dựng ma trận cơ sở
void build_base() {
    int ans_id = id(5, 5, 5) + 1;
    base = Matrix(ans_id + 1, 1);
    base[id(1, 0, 0)][0] = 4;
    base[id(0, 1, 1)][0] = 5;
}

int main() {
    last = 0;
    for (int added_odd = 0; added_odd <= 5; ++added_odd)
        for (int owoc = 0; owoc <= added_odd; ++owoc)
            odd_id[added_odd][owoc] = ++last;

    build_base();
    build_coef();

    // Tính lũy thừa ma trận hệ số tương ứng với lũy thừa của 2
    coef_pow.push_back(coef);
    for (int i = 1; i <= 60; ++i)
        coef_pow.push_back(coef_pow[i - 1] * coef_pow[i - 1]);

    long long n;
    while (cin >> n) {
        Matrix ans = base;
        for (int i = 0; n > 0; n >>= 1, ++i)
            if (n & 1) ans = coef_pow[i] * ans;
        cout << ans[ans.row() - 1][0] << '\n';
    }
}
```

## Template 7 - Cài đặt

```cpp
#include <bits/stdc++.h>

using namespace std;

const int mod  = 1e9 + 9;

struct Matrix {
    static const int size = 2;
    int row, col;
    int data[size][size];

    Matrix(){
        row = col = size;
        for (int i = 0; i < row; ++i) fill_n(data[i], col, 0);
    };

    auto & operator [] (int i) { return data[i]; }

    const auto & operator[] (int i) const { return data[i]; }

    // Phép cộng ma trận
    Matrix operator + (const Matrix &b) {
        Matrix a = *this;
        for (int i = 0; i < a.row; ++i)
            for (int j = 0; j < a.col; ++j)
                a[i][j] = (a[i][j] + b[i][j]) % mod;
        return a;
    }

    Matrix operator * (const Matrix &b) {
        Matrix a = *this, c;
        for (int i = 0; i < a.row; ++i)
            for (int j = 0; j < b.col; ++j)
                for (int k = 0; k < a.col; ++k) {
                    c[i][j] += 1ll * a[i][k] * (b[k][j] % mod) % mod;
                    c[i][j] %= mod;
                }
        return c;
    }

    // Kiểm tra xem tất cả phần tử của ma trận có bằng 0 hay không
    bool iszero() {
        for (int i = 0; i < size; ++i)
            for (int j = 0; j < size; ++j)
                if (data[i][j]) return false;

        return true;
    }
};

const int maxN = 3e5 + 10;

int n, m;
int a[maxN];
int st[4 * maxN];
Matrix lazy[4 * maxN], base_pow[4 * maxN];

void build(int id, int l, int r) {
    if (l == r) {
        st[id] = a[l];
        return;
    }
    int mid = (l + r) >> 1;
    build(id << 1, l, mid);
    build(id << 1 | 1, mid + 1, r);
    st[id] = (st[id << 1] + st[id << 1 | 1]) % mod;
}

void fix(int id, int l, int r) {
    if (lazy[id].iszero()) return;

    long long a = lazy[id][0][1];
    long long b = lazy[id][0][0];
    int tmp = (r - l + 1) + 2;
    st[id] += (b * base_pow[tmp - 1][0][1] + a * base_pow[tmp - 2][0][1] - b) % mod;
    st[id] %= mod;

    if (l != r) {
        int mid = (r - l) >> 1;
        lazy[id << 1] = lazy[id << 1] + lazy[id];
        lazy[id << 1 | 1] = lazy[id << 1 | 1] + lazy[id] * base_pow[mid + 1];
    }
    lazy[id] = Matrix();
}

void update(int id, int l, int r, int u, int v) {
    fix(id, l, r);
    if (l >  v || r <  u) return;
    if (l >= u && r <= v) {
        lazy[id] = lazy[id] + base_pow[l - u + 1];
        fix(id, l, r);
        return;
    }
    int mid = (l + r) >> 1;
    update(id << 1, l, mid, u, v);
    update(id << 1 | 1, mid + 1, r, u, v);
    st[id] = (st[id << 1] + st[id << 1 | 1]) % mod;
}

int get(int id, int l, int r, int u, int v) {
    fix(id, l, r);
    if (l >  v || r <  u) return 0;
    if (l >= u && r <= v) return st[id];

    int mid = (l + r) >> 1;
    int g1 = get(id << 1, l, mid, u, v);
    int g2 = get(id << 1 | 1, mid + 1, r, u, v);
    return (g1 + g2) % mod;
}

main() {
    cin >> n >> m;
    for (int i = 1; i <= n; ++i) cin >> a[i];
    build(1, 1, n);

    // Xây dựng lũy thừa ma trận hệ số của dãy Fibonacci
    base_pow[1][0][0] = base_pow[1][0][1] = base_pow[1][1][0] = 1;
    for (int i = 2; i <= n + 2; ++i)
        base_pow[i] = base_pow[i - 1] * base_pow[1];

    while (m--) {
        int t, l, r;
        cin >> t >> l >> r;
        if (t == 1) update(1, 1, n, l, r);
        else cout << get(1, 1, n, l, r) << '\n';
    }
}
```

## Template 8 - Cài đặt

```cpp
#include <bits/stdc++.h>

using namespace std;

const int mod = 10;

using type = int;

struct Matrix {
    vector <vector <type> > data;

    int row() const { return data.size(); }

    int col() const { return data[0].size(); }

    auto & operator [] (int i) { return data[i]; }

    const auto & operator[] (int i) const { return data[i]; }

    Matrix() = default;

    Matrix(int r, int c): data(r, vector <type> (c)) { }

    Matrix(const vector <vector <type> > &d): data(d) { }

    friend ostream & operator << (ostream &out, const Matrix &d) {
        for (auto x : d.data) {
            for (auto y : x) out << y << ' ';
            out << '\n';
        }
        return out;
    }

    // Phép trừ ma trận
    Matrix operator - (const Matrix &b) {
        Matrix a = *this;

        // Kiểm tra điều kiện phép trừ ma trận
        assert(a.row() == b.row() && a.col() == b.col());

        for (int i = 0; i < a.row(); ++i)
            for (int j = 0; j < a.col(); ++j)
                a[i][j] = (a[i][j] - b[i][j] + mod) % mod;
        return a;
    }

    Matrix operator * (const Matrix &b) {
        Matrix a = *this;
        assert(a.col() == b.row());
        Matrix c(a.row(), b.col());
        for (int i = 0; i < a.row(); ++i)
            for (int j = 0; j < b.col(); ++j)
                for (int k = 0; k < a.col(); ++k){
                    c[i][j] += a[i][k] % mod * (b[k][j] % mod) % mod;
                    c[i][j] %= mod;
                }
        return c;
    }
};

mt19937 rd(chrono::steady_clock::now().time_since_epoch().count());

int random(int l, int r) { return l + rd() % (r - l + 1); }

bool check(Matrix a, Matrix b, Matrix c, int n) {
    int k = 5;
    while (k--) {
        Matrix v(n, 1);
        for (int i = 0; i < n; ++i) v[i][0] = random(0, 1);
        Matrix p = (a * (b * v)) - (c * v);
        for (int i = 0; i < n; ++i)
            if (p[i][0]) return false;
    }
    return true;
}

int main(){
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        Matrix a(n, n), b(n, n), c(n, n);
        for (int i = 0; i < 3 * n; ++i) {
            string s;
            cin >> s;
            for (int j = 0; j < s.size(); ++j) {
                if (i / n == 0) a[i][j] = s[j] - '0';
                if (i / n == 1) b[i - n][j] = s[j] - '0';
                if (i / n == 2) c[i - n - n][j] = s[j] - '0';
            }
        }

        if (check(a, b, c, n)) cout << "YES\n";
        else cout << "NO\n";
    }
}
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/algo/trick/matrix-multiplication>)
- [Mở bản Markdown offline](<../../Đại số - Giải tích/Nhân ma trận.md>)

Các tên bài toán hoặc bộ bài tập được nhắc trong nội dung:

- `VNOJ - THBAC`
- `Codeforces - 446C DZY Loves Fibonacci Numbers`
- `CSES - Graph Paths II`
- `Codeforces - 1182E Product Oriented Recurrence`
- `VNOJ - PA06ANT`
- `VNOJ - ONE4EVER`
- `VNOJ - CONNECTE`
- `VNOJ - DHLOCO`
- `VNOJ - FBRICK`

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
