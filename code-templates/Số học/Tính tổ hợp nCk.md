---
title: "Tính tổ hợp nCk"
category: "Số học"
source: "https://wiki.vnoi.info/algo/algebra/nCk"
source_markdown: ../../Số học/Tính tổ hợp nCk.md
code_blocks: 14
---

# Tính tổ hợp nCk

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Sử dụng định nghĩa

```cpp
long long res = 1;
for (int i = 1; i <= n; i++) res = res * i;
for (int i = 1; i <= k; i++) res = res / i;
for (int i = 1; i <= n-k; i++) res = res / i;
```

## Template 2 - Sử dụng định nghĩa

```cpp
long long res = 1;
for (int i = 1; i <= k; i++)
    res = res * (n - i + 1) / i;
```

## Template 3 - Sử dụng công thức truy hồi

```cpp
for (int i = 0; i <= n; i++){
    C[i][0] = 1;
    for (int k = 1; k <= i; k++){
        C[i][k] = C[i - 1][k - 1] + C[i - 1][k];
    }
}
```

## Template 4 - Sử dụng công thức truy hồi

```cpp
for (int i = 0; i <= n; i++){
    C[i][0] = 1 % MOD;
    for (int k = 1; k <= i; k++){
        C[i][k] = (C[i - 1][k - 1] + C[i - 1][k]) % MOD;
    }
}
```

## Template 5 - Ý tưởng

```cpp
const int MOD = 1e9 + 7;
const int N = 1e6;
int fact[N + 5], ifact[N + 5];

// Hàm lũy thừa nhanh
long long binpow(long long a, long long b) {
    long long ans = 1;
    while (b > 0){
        if (b % 2) ans = ans * a % MOD;
        a = a * a % MOD;
        b /= 2;
    }
    return ans;
}

// Chuẩn bị
void prepare(){
    // Tính fact[]
    fact[0] = 1;
    for (int i = 1; i <= N; i++)
        fact[i] = 1LL * fact[i - 1] * i % MOD;
        
    // Tính ifact[]
    ifact[N] = binpow(fact[N], MOD - 2);
    for (int i = N - 1; i >= 1; i--)
        ifact[i] = 1LL * ifact[i + 1] * (i + 1) % MOD;
}

// Hàm tính nCk
int C(int n, int k){
    if (k > n) return 0;
    return (1LL * fact[n] * ifact[k] % MOD) * ifact[n - k] % MOD;
}

int main(){
    prepare();        
    // Truy vấn
    int q; cin >> q;
    while (q--){
        int n, k; cin >> n >> k;
        cout << C(n, k) << '\n';
    }
}
```

## Template 6 - Sử dụng định lý Lucas

```cpp
int C(long long n, long long k){...} // hàm tính Ckn sử dụng định nghĩa bên trên

int comb(long long n, long long k){
    if (k > n) return 0;
    int res = 1;
    while (n > 0){
        res = 1LL * res * C(n % MOD, k % MOD) % MOD;
        n /= MOD; k/= MOD;
    }
    return res;
}
```

## Template 7 - Sử dụng định lý Lucas

```cpp
const int MOD = 1e6 + 3;
int fact[MOD + 5], ifact[MOD + 5];

// Hàm lũy thừa nhanh
long long binpow(long long a, long long b) {
    long long ans = 1;
    while (b > 0){
        if (b % 2) ans = ans * a % MOD;
        a = a * a % MOD;
        b /= 2;
    }
    return ans;
}

// Chuẩn bị
void prepare(){
    // Tính fact[]
    fact[0] = 1;
    for (int i = 1; i < MOD; i++)
        fact[i] = 1LL * fact[i - 1] * i % MOD;
        
    // Tính ifact[]
    ifact[MOD - 1] = binpow(fact[MOD - 1], MOD - 2);
    for (int i = MOD - 2; i >= 0; i--)
        ifact[i] = 1LL * ifact[i + 1] * (i + 1) % MOD;
}

// Hàm tính nCk với n < M
int C(int n, int k){
    if (k > n) return 0;
    return (1LL * fact[n] * ifact[k] % MOD) * ifact[n - k] % MOD;
}

// Hàm tính nCk với n có thể lớn hơn M
int comb(long long n, long long k){
    if (k > n) return 0;
    int res = 1;
    while (n > 0){
        res = 1LL * res * C(n % MOD, k % MOD) % MOD;
        n /= MOD; k/= MOD;
    }
    return res;
}

int main(){
    prepare();        
    // Truy vấn
    int q; cin >> q;
    while (q--){
        long long n, k; cin >> n >> k;
        cout << comb(n, k) << '\n';
    }
    
}
```

## Template 8 - Chi tiết các bước

```cpp
const int MOD = 27;
const int prime = 3;
long long fact[MOD], ifact[MOD];
```

## Template 9 - Chi tiết các bước

```cpp
void init(){
    fact[0] = 1;
    for (int i = 1; i < MOD; i++) {
        if (i % prime != 0)
            fact[i] = (fact[i - 1] * i) % MOD;
        else
            fact[i] = fact[i - 1];
    }
    int phi = MOD / prime * (prime - 1) - 1;
    ifact[MOD - 1] = binpow(fact[MOD - 1], phi, MOD);
    for (int i = MOD - 1; i > 0; i--) {
        if (i % prime != 0)
            ifact[i - 1] = (ifact[i] * i) % MOD;
        else
            ifact[i - 1] = ifact[i];
    }
}
```

## Template 10 - Chi tiết các bước

```cpp
long long C(long long N, long long K, long long R){
    return (fact[N] * ifact[R] % MOD) * ifact[K] % MOD;
}

int count_carry(long long n, long long k, long long r, int p, long long t){
    long long res = 0;
    while (n >= t) {
        res += ((n / t) - (k / t) - (r / t));
        t *= p;
    }
    return res;
}

long long calc(long long N, long long K, long long R) {
    if (K > N)
        return 0;
    long long res = 1;
    int vp = count_carry(N, K, R, prime, prime);
    int vp2 = count_carry(N, K, R, prime, MOD);
    while (N > 0) {
        res = (res * C(N % MOD, K % MOD, R % MOD)) % MOD;
        N /= prime; K /= prime; R /= prime;
    }
    res = res * binpow(prime, vp, MOD) % MOD;
    if ((vp2 % 2 == 1) && (prime != 2 || MOD <= 4))
        res = (MOD - res) % MOD;
    return res;
}
```

## Template 11 - Lời giải

```cpp
int n_primes = 4;
int primes[] = {3, 11, 13, 37};
int primes_pw[] = {27, 11, 13, 37};
int rem[n_primes];
vector<long long> fact[n_primes], ifact[n_primes];
```

## Template 12 - Lời giải

```cpp
void prepare(){
    for (int i = 0; i < n_primes; i++) {
        // M_i
        int tmp = MOD / primes_pw[i];
        //giá trị phi Euler của primes_pw[i]
        int phi = primes_pw[i] / primes[i] * (primes[i] - 1);
        // M_i * M_i^(-1)
        rem[i] = tmp * binpow(tmp, phi - 1, primes_pw[i]) % MOD;
    }
}
```

## Template 13 - Lời giải

```cpp
long long CRT(long long N, long long K) {
    long long res = 0;
    for (int i = 0; i < n_primes; i++) {
        // C(n, k, MOD) là hàm tính nCk modulo MOD
        int ans = C(N, K, MOD) * rem[i] % MOD;
        res = (res + ans) % MOD;
    }
    return res;
}
```

## Template 14 - Lời giải

```cpp
#include <bits/stdc++.h>
const int MOD = 142857;

using ll = long long;

using namespace std;

int primes[] = {3, 11, 13, 37};
int primes_pw[] = {27, 11, 13, 37};
int phi[] = {18, 10, 12, 36}; // phi = prime_pw * (prime - 1)/prime
int rem[4];
vector<ll> fact[4], ifact[4];
int t;

ll binpow(ll a, ll n, ll mod)
{
    ll res = 1;
    for (; n > 0; n >>= 1)
    {
        if (n & 1)
            res = res * a % mod;
        a = a * a % mod;
    }
    return res;
}

void init(int x)
{
    fact[x].assign(primes_pw[x], 0);
    ifact[x].assign(primes_pw[x], 0);
    fact[x][0] = 1;
    for (int i = 1; i < primes_pw[x]; i++)
    {
        if (i % primes[x] != 0)
            fact[x][i] = (fact[x][i - 1] * i) % primes_pw[x];
        else
            fact[x][i] = fact[x][i - 1];
    }
    ifact[x][primes_pw[x] - 1] = binpow(fact[x][primes_pw[x] - 1],
                                        primes_pw[x] / primes[x] * (primes[x] - 1) - 1,
                                        primes_pw[x]);
    for (int i = primes_pw[x] - 1; i > 0; i--)
    {
        if (i % primes[x] != 0)
            ifact[x][i - 1] = (ifact[x][i] * i) % primes_pw[x];
        else
            ifact[x][i - 1] = ifact[x][i];
    }
}

/*i is the order of prime*/
ll C(ll N, ll K, ll R, int i)
{
    return (fact[i][N] * ifact[i][R] % primes_pw[i]) * ifact[i][K] % primes_pw[i];
}

int count_carry(ll n, ll k, ll r, ll p, ll t)
{
    ll res = 0;
    while (n >= t)
    {
        res += (n / t - k / t - r / t);
        t *= p;
    }
    return res;
}

ll calc(ll N, ll K, ll R, int ord_pr)
{
    if (K > N)
        return 0;
    int prime = primes[ord_pr];
    int mod = primes_pw[ord_pr];
    ll res = 1;
    int vp = count_carry(N, K, R, prime, prime);
    int vp2 = count_carry(N, K, R, prime, mod);
    while (N > 0)
    {
        res = (res * C(N % mod, K % mod, R % mod, ord_pr)) % mod;
        N /= prime;
        K /= prime;
        R /= prime;
    }
    res = res * binpow(prime, vp, mod) % mod;
    if ((vp2 & 1) && (prime != 2 || mod <= 4))
        res = (mod - res) % mod;

    return res;
}

ll CRT(ll N, ll K)
{
    ll res = 0;
    for (int i = 0; i <= 3; i++)
    {
        int ans = calc(N, K, N - K, i) * rem[i] % MOD;
        res = (res + ans) % MOD;
    }
    return res;
}

void solve()
{
    for (int i = 0; i <= 3; i++)
    {
        init(i);
        int tmp = MOD / primes_pw[i];
        rem[i] = tmp * binpow(tmp, phi[i] - 1, primes_pw[i]) % MOD;
    }
    while (t--)
    {
        ll N, K;
        cin >> N >> K;
        cout << CRT(N, K) << '\n';
    }
}

int main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(NULL);
    cin >> t;
    solve();
}
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/algo/algebra/nCk>)
- [Mở bản Markdown offline](<../../Số học/Tính tổ hợp nCk.md>)

Các tên bài toán hoặc bộ bài tập được nhắc trong nội dung:

- `Codeforces 181C Div.2`
- `Codeforces 239C Div. 1`
- `VNOJ - Xông nhà ngày Tết`
- `LQDOJ - Tổ hợp nCk`

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
