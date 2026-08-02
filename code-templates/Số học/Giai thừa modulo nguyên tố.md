---
title: "Giai thừa modulo nguyên tố"
category: "Số học"
source: "https://wiki.vnoi.info/algo/math/factorial-modulo-prime"
source_markdown: ../../Số học/Giai thừa modulo nguyên tố.md
code_blocks: 6
---

# Giai thừa modulo nguyên tố

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Thuật toán "ngây thơ"

```cpp
factorial[0] = 1;
for (int i = 1; i <= n; i++) {
    factorial[i] = factorial[i - 1] * i % p;
}
```

## Template 2 - Công thức Legendre

```cpp
int vp(int n, int p) {
    int cnt = 0;
    while (n) {
        n /= p;
        cnt += n;
    }
    return cnt;
}
```

## Template 3 - Công thức Legendre

```cpp
#include<bits/stdc++.h>
using namespace std;
const int N = 1000000; // 10^6
vector<int> primes;

// Công thức Legendre
int largestPower(int n, int p){
    int x = 0;
    while (n) {
    	n /= p;
    	x += n;
    }
    return x;
}

int binpow(int x, int y, int mod){
    int res = 1;
    x = x % mod;
    while (y) {
    	if (y & 1)
            res = (1LL * res * x) % mod;
        y >>= 1;
        x = (1LL* x * x) % mod;
    }
    return res;
}

// Sàng nguyên tố
void prepare(){
    bool isPrime[N + 1];
    memset(isPrime, 1, sizeof(isPrime));
    isPrime[0] = isPrime[1] = 0;
    for (int i = 2; i * i <= N; i++) {
    	if (isPrime[i]) {
    	    for (int j = i * i; j <= N; j += i) {
                isPrime[j] = 0;
            }
        }
    }
    for (int i = 2; i <= N; i++) {
    	if (isPrime[i]) {
            primes.push_back(i);
        }
    }
}

int modFact(int n, int mod){
    int res = 1;
    for (int p : primes) {
    	if (p <= n) {
            int k = largestPower(n, p);
            res = (1LL * res * binpow(p, k, mod)) % mod;
        }
        else {
            break;
        }
    }
    return res;
}

int main(){
    prepare();
    int n, mod;
    cin >> n >> mod;
    cout << modFact(n, mod);
    return 0;
}
```

## Template 4 - Chia căn

```cpp
const int MOD = 1e9 + 7;
const int S = 1e7;

// Phần này thực hiện ở code khác 
// và lấy kết quả vào mảng fact[] trong code chính.
void prepare(){
    int tmp = 1;
    for (int i = 1; i < MOD; i++){
        tmp = 1LL * tmp * i % MOD;
        if (i % S == 0) {
            cout << tmp << ", ";
        }
    }
}
```

## Template 5 - Chia căn

```cpp
const int MOD = 1e9 + 7;
const int S = 1e7;

// Dãy được copy từ kết quả in ra của code bên trên
int fact[] = {1, 641102369, 578095319, 5832229, ...};

int get_fact(int n){
    int t = n / S;
    int res = fact[t];
    for (int i = t * S + 1; i <= n; i++)
        res = 1LL * res * i % MOD;
    return res;
}
```

## Template 6 - Áp dụng bổ để trên với $h(i) = P_d(i \cdot m)$ và $x = d\cdot

```cpp
int MOD;

// hàm trả về nghịch đảo x modulo MOD
long long inv(long long x);

// hàm trả về đa thức a * b
vector<long long> NTT(vector<long long> a, vector<long long> b);

void mul(long long &x, long long y){
    x = __int128(x) * y % MOD;
}

// Biết h(0), h(1), ..., h(d)
// Hàm trả về h(m), h(m + 1), ..., h(m + cnt - 1)
// m > d
vector<long long> Lagrange(vector<long long> h, long long m, int cnt){
    int d = h.size() - 1;
    // tính h[i] = (-1)^(d-i) h(i)/(i! (d-i)!)
    // hệ số x^i
    for (int i = 0; i <= d; i++){
        mul(h[i], (ifact[i] * ifact[d - i]) % MOD);
        if ((d - i) & 1)
            h[i] = (MOD - h[i]) % MOD;
    }

    //tính f[i] = 1/(m+i-d)
    // hệ số x^(m + cnt - 1 - i)
    vector<long long> f(d + cnt);
    long long now = m - d;

    for (int i = 0; i < d + cnt; i++)
        f[i] = inv(now+i);

    // Nhân 2 đa thức và hệ số được lấy mod p
    h = NTT(f, h);
    h.resize(d + cnt);
    // chỉ lấy hệ số x^(m) đến x^(m+cnt-1)
    h = vector<long long>(h.begin() + d, h.end());
    now = 1;

    for (int i = 0; i <= d; i++)
        mul(now, m - i);

    mul(h[0], now);

    for (int i = 1; i < cnt; i++){
        mul(now, m + i);
        mul(now, inv(m + i - d - 1));
        mul(h[i], now);
    }

    return h;
}

long long factorial(long long n, long long p){
    if (n >= p) return 0;
    if (n < 2) return 1;
    int s = __builtin_sqrtl(n);
    MOD = p;
    vector<long long> h{1, s + 1};
    for (int bit = __lg(s) - 1, d = 1; bit >= 0; bit--){
        // Hiện tại h(i) = (i * s + 1) * (i * s + 1) ... (i * s + d)
        // Tính h(d+1), ..., h(2d)
        auto nh1 = Lagrange(h, d + 1, d);
        // Tính h(d.inv(s)), ..., h(d.inv(s) + 2d)
        // Như vậy, nh2(i) = (i * s + d + 1) * (i * s + d + 2) ... (i * s + d * 2)
        auto nh2 = Lagrange(h, 1LL * inv(s) * d % mod, 2 * d + 1);
        // h giờ đây là h(0), h(1), ..., h(2d)
        h.insert(h.end(), nh1.begin(), nh1.end());
        // d --> d * 2
        d <<= 1;

        // Hiện tại h(i) = (i * s + 1) * (i * s + 2) ... (i * s + d/2)
        // Còn nh2(i) = (i * s + d/2 + 1) * (i * s + d/2 + 2) ... (i * s + d)
        for (int i = 0 ; i <= d; i++)
            h[i] *= nh2[i];
        // Tại đây h(i) = (i * s + 1) * (i * s + 1) ... (i * s + d)

        // Nếu bit hiện tại của s là 1
        if (s >> bit & 1){
            d |= 1;
            long long tmp = d;

            // h[i] *= (d + i * s)
            for (int i = 0; i < d; i++, tmp += s)
                mul(h[i], tmp);

            long long last = 1, tj = 1LL * s * d;

            // last = (d*s+1)(d*s+2)...(d*s+d)
            for (int i = 1; i <= d; i++)
                tj++, last *= tj;
            
            // Thêm biến last vào h
            h.emplace_back(last);
        }
    }
    long long ans = 1;

    for (int i = 0; i < s; i++)
        mul(ans, h[i]);

    for (long long i = 1LL * s * s + 1; i <= n; i++)
        mul(ans, i);

    return ans;
}
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/algo/math/factorial-modulo-prime>)
- [Mở bản Markdown offline](<../../Số học/Giai thừa modulo nguyên tố.md>)

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
