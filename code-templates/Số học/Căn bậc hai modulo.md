---
title: "Căn bậc hai modulo"
category: "Số học"
source: "https://wiki.vnoi.info/algo/math/sqrt-mod-p"
source_markdown: ../../Số học/Căn bậc hai modulo.md
code_blocks: 4
---

# Căn bậc hai modulo

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Kiểm tra thặng dư bình phương

```cpp
int pow_mod(int a, int n, int p); // hàm tính lũy thừa nhanh modulo p
int legendre_symbol(int a, int p) {
    return pow_mod(a, (p - 1) >> 1, p);
}
```

## Template 2 - Nếu $m = 0 \iff b \equiv 1 \pmod p$ thì $x$ chính là đáp án

```cpp
int pow_mod(long long a, long long k, long long M) {
    long long ans = 1;
    for (; k > 0; a = a * a % M, k >>= 1) {
        if (k & 1) {
            ans = ans * a % M;
        }
    }
    return ans;
}

int Tonelli_Shanks(int a, int p) {
    if (p == 2) {
        return (a & 1);
    }
    int S = 0, Q = p - 1;
    while (Q % 2 == 0) {
        S++;
        Q /= 2;
    }
    int z = 2;
    while (legendre_symbol(z, p) != p - 1) {
        z++;
    }

    int x = pow_mod(a, (Q + 1) >> 1, p), b = pow_mod(a, Q, p);
    int m, v, e, u;

    while (b % p != 1) {
        m = 0, v = 1; // v = 2^m
        while (pow_mod(b, v, p) != 1) {
            m++;
            v <<= 1;
        }
        e = Q << (S - m - 1);
        u = pow_mod(z, e, p);
        x = (1LL * x * u) % p;
        b = (((1LL * u * u) % p) * b) % p;
    }
    return x;
}
```

## Template 3 - Thuật toán Cipolla

```cpp
int a, p;
int k; // thặng dư không chính phương mod p

struct Complex {
    int re, im;

    Complex(int a = 0, int b = 0) {
        re = a;
        im = b;
    }

    Complex operator*(const Complex &o) {
        Complex res;
        res.re = (1LL * re * o.re + (1LL * im * k % p) * o.im) % p;
        res.im = (1LL * re * o.im + 1LL * im * o.re) % p;
        return res;
    }

    Complex pow(long long k) {
        Complex res = Complex(1, 0), A = *this;
        while (k) {
            if (k & 1) res = res * A;
            A = A * A;
            k >>= 1;
        }
        return res;
    }
};

int Cipolla(long long a, long long p) {
    if (p == 2) {
        return (a & 1);
    }
    // Tìm k = b^2 - a, sao cho k không chính phương
    int b = 2;
    while (true) {
        b %= p;
        k = (b * b - a) % p;
        if (k < 0) k += p;
        if (legendre_symbol(k, p) == p - 1) break;
        b++;
    }
    // Ta cần tìm <b, 1>^((p+1)/2)
    return Complex(b, 1).pow((p + 1) >> 1).re;
}
```

## Template 4 - Fibonacci modulo p

```cpp
#include <bits/stdc++.h>
using namespace std;

const int MOD = 998244353;
const int inv = (MOD + 1) >> 1;
const int MAX = 1e6;
int fact[MAX + 5], ifact[MAX + 5];
long long N, K;

int pow_mod(long long A, long long k) {
    long long res = 1;
    while (k) {
        if (k & 1) res = res * A % MOD;
        A = A * A % MOD;
        k >>= 1;
    }
    return res;
}

void add(int &x, const int &y) {
    x += y;
    if (x >= MOD) x -= MOD;
}

struct Complex {
    int re, im;

    Complex(int a = 0, int b = 0) {
        re = a;
        im = b;
    }

    bool operator==(const Complex &o) { return re == o.re && im == o.im; }

    Complex operator+(const Complex &o) {
        Complex res = *this;
        add(res.re, o.re);
        add(res.im, o.im);
        return res;
    }

    Complex operator-(const Complex &o) {
        Complex res = *this;
        add(res.re, MOD - o.re);
        add(res.im, MOD - o.im);
        return res;
    }

    Complex operator*(const Complex &o) {
        Complex res;
        res.re = (1LL * re * o.re + 5LL * im * o.im) % MOD;
        res.im = (1LL * re * o.im + 1LL * im * o.re) % MOD;
        return res;
    }

    Complex operator*(int k) {
        return Complex(1LL * re * k % MOD, 1LL * im * k % MOD);
    }

    Complex pow(long long k) {
        if (k < 0) return this->pow(-k).inv();
        Complex res = Complex(1, 0), A = *this;
        while (k) {
            if (k & 1) res = res * A;
            A = A * A;
            k >>= 1;
        }
        return res;
    }

    Complex inv() {
        return Complex(re, MOD - im) *
               pow_mod((1LL * re * re + 5LL * (MOD - im) * im) % MOD, MOD - 2);
    }

    Complex operator-() { return Complex(MOD - re, MOD - im); }
};
const Complex unit = Complex(1, 0);

void factorial() {
    fact[0] = 1;
    for (int i = 1; i <= MAX; ++i) fact[i] = 1LL * fact[i - 1] * i % MOD;
    ifact[MAX] = pow_mod(fact[MAX], MOD - 2);
    for (int i = MAX; i >= 1; --i) ifact[i - 1] = 1LL * ifact[i] * i % MOD;
}

int C(int n, int k, int p) {
    return (1LL * fact[n] * ifact[k] % p) * ifact[n - k] % p;
}

int main() {
    cin.tie(NULL)->sync_with_stdio(false);
    factorial();
    cin >> N >> K;
    Complex res;
    for (int i = 0; i <= K; ++i) {
        Complex V1 = Complex(inv, inv).pow(2 * i - K);
        if ((K - i) & 1) V1 = -V1;

        Complex V2;

        if (V1 == unit)
            V2 = Complex((N + 1) % MOD, 0);
        else {
            V2 = V1.pow(N + 1);
            V2 = (V2 - unit) * (V1 - unit).inv();
        }

        V2 = V2 * C(K, i, MOD);

        if ((K - i) & 1)
            res = res - V2;
        else
            res = res + V2;
    }
    if (K & 1)
        cout << 1LL * res.im * pow_mod(5, MOD - 1 - K / 2) % MOD;
    else
        cout << 1LL * res.re * pow_mod(5, MOD - 1 - K / 2) % MOD;
}
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/algo/math/sqrt-mod-p>)
- [Mở bản Markdown offline](<../../Số học/Căn bậc hai modulo.md>)

Các tên bài toán hoặc bộ bài tập được nhắc trong nội dung:

- `VNOJ - Số học 1`
- `❥ VNOI - Số học 1`
- `❥ VNOI - Số học 2`
- `❥ Codeforces - Div.1C - DZY Loves Fibonacci Numbers`
- `❥ Codeforces - Mathematical Field of Experiments`
- `❥ Codeforces - G - New Year and the Factorisation Collaboration`

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
