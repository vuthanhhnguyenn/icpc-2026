---
title: "Phân tích thừa số nguyên tố"
category: "Số học"
source: "https://wiki.vnoi.info/algo/math/integer-factorization"
source_markdown: ../../Số học/Phân tích thừa số nguyên tố.md
code_blocks: 10
---

# Phân tích thừa số nguyên tố

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Thuật toán ngây thơ

```cpp
vector<long long> trial_division1(long long n) {

    vector<long long> factorization;
    for (long long d = 2; d * d <= n; d++) {
        while (n % d == 0) {
            factorization.push_back(d);
            n /= d;
        }
    }
    if (n > 1)
        factorization.push_back(n);
    return factorization;

}
```

## Template 2 - Bánh xe phân tích - Wheel Factorization

```cpp
vector<long long> trial_division2(long long n) {
    vector<long long> factorization;
    while (n % 2 == 0) {
        factorization.push_back(2);
        n /= 2;
    }
    for (long long d = 3; d * d <= n; d += 2) {
        while (n % d == 0) {
            factorization.push_back(d);
            n /= d;
        }
    }
    if (n > 1)
        factorization.push_back(n);
    return factorization;
}
```

## Template 3 - Bánh xe phân tích - Wheel Factorization

```cpp
vector<long long> trial_division3(long long n) {

    vector<long long> factorization;
    for (int d : {2, 3, 5}) {
        while (n % d == 0) {
            factorization.push_back(d);
            n /= d;
        }
    }
    
    const int increments[] = {4, 2, 4, 2, 4, 6, 2, 6};
    
    int i = 0;
    for (long long d = 7; d * d <= n; d += increments[i++]) {
        while (n % d == 0) {
            factorization.push_back(d);
            n /= d;
        }
        if (i == 8)
            i = 0;
    }
    if (n > 1)
        factorization.push_back(n);
    return factorization;
}
```

## Template 4 - Sử dụng sàng nguyên tố

```cpp
vector<long long> primes;

vector<pair<unsigned long long, int>> trial_division4(unsigned long long n){
  vector<pair<unsigned long long, int>> result;
  for (auto p: primes) {
    if (p * p > n) break;
    if (n % p) continue;

    int cnt = 0;
    while (n % p == 0) {
      cnt++;
      n /= p;
    }
    result.emplace_back(p, n);
  }
  return result;
}
```

## Template 5 - 3.1. Thuật toán rùa và thỏ (Thuật toán Floyd)

```cpp
int Floyd(int x0){
    int tortoise = f(x0);
    int hare = f(f(x0));
    while (tortoise != hare){
        tortoise = f(tortoise);
        hare = f(f(hare));
    }
    return hare;
}
```

## Template 6 - 3.1. Thuật toán rùa và thỏ (Thuật toán Floyd)

```cpp
long long mult(long long a, long long b, long long mod) {
    return (__int128_t)a * b % mod;
}

long long f(long long x, long long c, long long mod) {
    return (mult(x, x, mod) + c) % mod; 
}

long long rho(long long n, long long x0 = 2, long long c = 1) {
    long long tortoise = x0; 
    long long hare = x0; 
    long long g = 1; 
    while (g == 1) {
        tortoise = f(tortoise, c, n); 
        hare = f(hare, c, n); 
        hare = f(hare, c, n); 
        g = gcd(abs(tortoise - hare), n); 
    }
    return g; 
}
```

## Template 7 - 3.1. Thuật toán rùa và thỏ (Thuật toán Floyd)

```cpp
long long mult(long long a, long long b, long long mod){
    if (!b) return 0;
    long long x = mult(a, b / 2);
    if (b % 2 == 0) 
        return 2 * x % mod;
    else 
        return (2 * x + a) % mod;
}
```

## Template 8 - 3.2. Thuật toán Brent

```cpp
int f(int x, int c = 1){
    return x * x + c;
}

int Brent(int x0){
    int tortoise = x0;
    int hare = f(x0);
    int power = 1;
    while (tortoise != hare){
        tortoise = hare;
        for (int i = 1; i <= power; ++i){
            hare = f(hare);
            if (tortoise == hare){
                break;
            }
        }
        power *= 2;
    }
    return hare;
}
```

## Template 9 - Nếu $g = N$, ta cần một lần duyệt $\lambda$ bước để tìm vị

```cpp
// CP- Algorithms
long long brent(long long n, long long x0 = 2, long long c = 1) {

    long long tortoise = x0;
    long long g = 1;
    long long q = 1;
    long long hare, xs;

    int m = 128;
    int l = 1;
    while (g == 1) {
        hare = tortoise;
        for (int i = 1; i < l; i++)
            tortoise = f(tortoise, c, n);
        int k = 0;
        while (k < l && g == 1) {
            xs = tortoise;
            for (int i = 0; i < m && i < l - k; i++) {
                tortoise = f(tortoise, c, n);
                q = mult(q, abs(hare - tortoise), n);
            }
            g = gcd(q, n);
            k += m;
        }
        l *= 2;
    }
    if (g == n) {
        do {
            xs = f(xs, c, n);
            g = gcd(abs(xs - hare), n);
        } while (g == 1);
    }
    return g;

}

`
```

## Template 10 - Code C++ phân tích thừa số nguyên tố tham khảo

```cpp
#include <bits/stdc++.h>
using namespace std;
// Copied from
// https://github.com/ngthanhtrung23/ACM_Notebook_new/blob/master/Math/NumberTheory/Pollard_factorize.h
using ll = long long;
using ull = unsigned long long;
using ld = long double;
// Dưới đây là hàm mult nhanh gấp đôi sử dụng __int128_t
/* License: CC0
 * Source: https://github.com/RamchandraApte/OmniTemplate/blob/master/src/number_theory/modulo.hpp
 * Description: Calculate $a\cdot b\bmod c$ (or $a^b \bmod c$) for $0 \le a, b \le c \le 7.2\cdot 10^{18}$.
 * Time: O(1) for \texttt{modmul}, O(\log b) for \texttt{modpow}
 * Status: stress-tested, proven correct
 * Details:
 * This runs ~2x faster than the naive (__int128_t)a * b % M.
 * A proof of correctness is in doc/modmul-proof.tex. An earlier version of the proof,
 * from when the code used a * b / (long double)M, is in doc/modmul-proof.md.
 * The proof assumes that long doubles are implemented as x87 80-bit floats; if they
 * are 64-bit, as on e.g. MSVC, the implementation is only valid for
 * $0 \le a, b \le c < 2^{52} \approx 4.5 \cdot 10^{15}$.
 */
ll mult(ll x, ll y, ll md) {
    ull q = (ld)x * y / md;
    ll res = ((ull)x * y - q * md);
    if (res >= md) res -= md;
    if (res < 0) res += md;
    return res;
}

// Hàm tính lũy thừa nhanh
ll powMod(ll x, ll p, ll md) {
    if (p == 0) return 1;
    if (p & 1) return mult(x, powMod(x, p - 1, md), md);
    return powMod(mult(x, x, md), p / 2, md);
}

// Thuật toán Rabin Miller hỗ trợ kiểm tra các số nguyên tố lớn
bool checkMillerRabin(ll x, ll md, ll s, int k) {
    x = powMod(x, s, md);
    if (x == 1) return true;
    while (k--) {
        if (x == md - 1) return true;
        x = mult(x, x, md);
        if (x == 1) return false;
    }
    return false;
}

// Hàm kiểm tra nhanh một số có nguyên tố hay không
bool isPrime(ll x) {
    if (x == 2 || x == 3 || x == 5 || x == 7) return true;
    if (x % 2 == 0 || x % 3 == 0 || x % 5 == 0 || x % 7 == 0) return false;
    if (x < 121) return x > 1;
    ll s = x - 1;
    int k = 0;
    while (s % 2 == 0) {
        s >>= 1;
        k++;
    }
    if (x < 1LL << 32) {
        for (ll z : {2, 7, 61}) {
            if (!checkMillerRabin(z, x, s, k)) return false;
        }
    } else {
        for (ll z : {2, 325, 9375, 28178, 450775, 9780504, 1795265022}) {
            if (!checkMillerRabin(z, x, s, k)) return false;
        }
    }
    return true;
}

ll gcd(ll x, ll y) { return y == 0 ? x : gcd(y, x % y); }

mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
long long get_rand(long long r) {
    return uniform_int_distribution<long long>(0, r - 1)(rng);
}

void pollard(ll x, vector<ll> &ans) {
    if (isPrime(x)) {
        ans.push_back(x);
        return;
    }
    ll c = 1;
    while (true) {
        // Định nghĩa hàm f sử dụng cú pháp lambda function
        c = 1 + get_rand(x - 1);
        auto f = [&](ll y) {
            ll res = mult(y, y, x) + c;
            if (res >= x) res -= x;
            return res;
        };
        ll y = 2;
        int B = 100;
        int len = 1;
        ll g = 1;
        // Sử dụng thuật cải tiến của Brent ở đây
        while (g == 1) {
            ll z = y;
            for (int i = 0; i < len; i++) {
                z = f(z);
            }
            ll zs = -1;
            int lft = len;
            while (g == 1 && lft > 0) {
                zs = z;
                ll p = 1;
                for (int i = 0; i < B && i < lft; i++) {
                    p = mult(p, abs(z - y), x);
                    z = f(z);
                }
                g = gcd(p, x);
                lft -= B;
            }
            if (g == 1) {
                y = z;
                len <<= 1;
                continue;
            }
            if (g == x) {
                g = 1;
                z = zs;
                while (g == 1) {
                    g = gcd(abs(z - y), x);
                    z = f(z);
                }
            }
            if (g == x) break;
            assert(g != 1);
            // Thay vì kết thúc như thuật toán Brent,
            // tiếp tục phân tích hai phần g và x / g
            pollard(g, ans);
            pollard(x / g, ans);
            return;
        }
    }
}

// return list of all prime factors of x (can have duplicates)
vector<ll> factorize(ll x) {
    vector<ll> ans;
    for (ll p : {2, 3, 5, 7, 11, 13, 17, 19}) {
        while (x % p == 0) {
            x /= p;
            ans.push_back(p);
        }
    }
    if (x != 1) {
        pollard(x, ans);
    }
    sort(ans.begin(), ans.end());
    return ans;
}

// return pairs of (p, k) where x = product(p^k)
vector<pair<ll, int>> factorize_pk(ll x) {
    auto ps = factorize(x);
    ll last = -1, cnt = 0;
    vector<pair<ll, int>> res;
    for (auto p : ps) {
        if (p == last)
            ++cnt;
        else {
            if (last > 0) res.emplace_back(last, cnt);
            last = p;
            cnt = 1;
        }
    }
    if (cnt > 0) {
        res.emplace_back(last, cnt);
    }
    return res;
}
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/algo/math/integer-factorization>)
- [Mở bản Markdown offline](<../../Số học/Phân tích thừa số nguyên tố.md>)

Các tên bài toán hoặc bộ bài tập được nhắc trong nội dung:

- `Phân tích thừa số nguyên tố là một bài toán cơ bản với mục tiêu là phân tích`

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
