---
title: "Bao hàm - Loại trừ (Principle of Inclusion-Exclusion)"
category: "Tổ hợp và Xác suất"
source: "https://wiki.vnoi.info/algo/algebra/pie"
source_markdown: ../../Tổ hợp và Xác suất/Bao hàm - Loại trừ (Principle of Inclusion-Exclusion).md
code_blocks: 7
---

# Bao hàm - Loại trừ (Principle of Inclusion-Exclusion)

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Công thức dạng tập hợp

```cpp
int Union = 0;
for (int mask = 0; mask < (1 << n); mask++) {

    // mask biểu diễn một tập con S của {0, 1, ..., n-1}
    // intersect[mask] = | ⋂_{i ∈ S} A_i |

    // __builtin_parity(mask) trả về:
    //   1 nếu số bit bật trong mask là lẻ  (|S| lẻ)
    //   0 nếu số bit bật trong mask là chẵn (|S| chẵn)

    if (__builtin_parity(mask))
        Union += intersect[mask];   // |S| lẻ ⇒ cộng
    else
        Union -= intersect[mask];   // |S| chẵn ⇒ trừ
}
```

## Template 2 - Áp dụng Bao hàm - loại trừ

```cpp
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

// Hàm tính C(n, k) (số cách chọn k từ n)
ll C(ll n, ll k) {
    if(k < 0 || k > n) return 0;
    ll res = 1;
    for(ll i = 1; i <= k; i++) {
        res = res * (n - i + 1) / i;
    }
    return res;
}

// Hàm tính số cách chia m viên kẹo cho n người với cận dưới L[]
ll eulerWays(ll m, int n, vector<int> &L) {
    ll sumL = accumulate(L.begin(), L.end(), 0LL);
    m -= sumL;
    if(m < 0) return 0;
    return C(m + n - 1, n - 1);
}

int main() {
    int K; // số người
    ll M; // tổng số kẹo
    cin >> K >> M;

    vector<int> L(K), U(K);
    for(int i = 0; i < K; i++) cin >> L[i]; // cận dưới
    for(int i = 0; i < K; i++) cin >> U[i]; // cận trên

    // Tính tổng số cách chia tự do (chỉ cận dưới)
    ll total = eulerWays(M, K, L);

    // Bao hàm–loại trừ để trừ các trường hợp vi phạm cận trên
    ll bad = 0;
    for(int mask = 1; mask < (1 << K); mask++) {
        vector<int> Lmod = L;
        int bits = __builtin_popcount(mask);
        ll subtract = 0;

        for(int i = 0; i < K; i++) {
            if(mask & (1 << i)) {
                // Nếu i-th người vi phạm, ta đặt xi > Ui => xi >= Ui+1
                Lmod[i] = U[i] + 1;
            }
        }
        ll ways = eulerWays(M, K, Lmod);
        if(bits % 2 == 1) bad += ways;
        else bad -= ways;
    }

    ll answer = total - bad;
    cout << answer << endl;

    return 0;
}
```

## Template 3 - Cài đặt

```cpp
const int maxN = 1e5 + 5;
const int maxA = 1e6 + 6;
int A[maxN], countMultiple[maxA], freq[maxA], sieve[maxA], N;

void preProcess() {
    // Sàng nguyên tố
    iota(sieve, sieve + maxA, 0);
    for (int p = 2; p * p < maxA; p++) {
        if (sieve[p] < p) continue;
        for (int a = p * p; a < maxA; a += p) sieve[a] = p;
    }

    // Chuẩn bị mảng countMultiple[S]
    for (int i = 0; i < N; i++) freq[A[i]]++;
    for (int p = 1; p < maxA; p++)
        for (int mult = p; mult < maxA; mult += p) countMultiple[p] += freq[mult];
}
```

## Template 4 - Cài đặt

```cpp
int query (int x) {
    // Phân tích thừa số nguyên tố và giữ lại tập thừa số phân biệt
    vector<int> vec;
    while (x > 1) {
        int curPrime = sieve[x];
        vec.push_back(curPrime);
        while (x % curPrime == 0) x /= curPrime;
    }

    // Tìm bội của từng tập con và thực hiện Bao hàm loại trừ
    vector<int> multiple(1 << vec.size(), 1);
    int ans = 0;
    for (int mask = 1; mask < (1 << vec.size()); mask++) {
        int cur = __builtin_ctz(mask);
        multiple[mask] = multiple[mask ^ (1 << cur)] * vec[cur];
        if (__builtin_parity(mask))
            ans += countMultiple[multiple[mask]];
        else ans -= countMultiple[multiple[mask]];
    }
    return ans;
}
```

## Template 5 - Phân tích

```cpp
#include <iostream>
#include <vector>
#include <cmath>
using namespace std;

// Thừa số nguyên tố phân biệt của n
vector<long long> facd(long long n) {
    vector<long long> p;
    if (n % 2 == 0) {
        p.push_back(2);
        while (n % 2 == 0) n /= 2;
    }
    for (long long i = 3; i * i <= n; i += 2) {
        if (n % i == 0) {
            p.push_back(i);
            while (n % i == 0) n /= i;
        }
    }
    if (n > 1) p.push_back(n);
    return p;
}

// Đếm số không cùng nhau trong [1..x]
long long cntn(long long x, const vector<long long>& p) {
    if (x <= 0) return 0;
    int k = p.size(); long long s = 0, tot = 1 << k;
    for (int m = 1; m < tot; ++m) {
        long long pr = 1; int b = 0; bool ov = 0;
        for (int i = 0; i < k; ++i) if (m & (1 << i)) {
            ++b;
            if (pr > x / p[i]) { ov = 1; break; }
            pr *= p[i];
        }
        if (ov) continue;
        long long c = x / pr;
        s += (b % 2 ? c : -c);
    }
    return s;
}

// Đếm số cùng nhau trong [1..x]
long long cntc(long long x, const vector<long long>& p) {
    return x <= 0 ? 0 : x - cntn(x, p);
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    int T; cin >> T;
    for (int t = 0; t < T; ++t) {
        long long a, b, n; cin >> a >> b >> n;
        vector<long long> p = facd(n);
        long long ans = cntc(b, p) - cntc(a - 1, p);
        cout << "Case #" << t + 1 << ": " << ans << '\n';
    }
    return 0;
}
```

## Template 6 - Phân tích

```cpp
#include <bits/stdc++.h>
using namespace std;

const long long MOD = 998244353LL;

// lũy thừa nhị phân mod MOD
long long pw(long long a, long long e) {
    long long r = 1 % MOD; a %= MOD;
    while (e) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

// tiền xử lý giai thừa và nghịch đảo giai thừa
void prep(int n, vector<long long>& f, vector<long long>& inv) {
    f.assign(n + 1, 1);
    inv.assign(n + 1, 1);
    for (int i = 1; i <= n; ++i) f[i] = f[i - 1] * i % MOD;
    inv[n] = pw(f[n], MOD - 2);
    for (int i = n; i >= 1; --i) inv[i - 1] = inv[i] * i % MOD;
}

// C(n, r) mod MOD
long long C(int n, int r, const vector<long long>& f, const vector<long long>& inv) {
    if (r < 0 || r > n) return 0;
    return f[n] * inv[r] % MOD * inv[n - r] % MOD;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int T; cin >> T;
    vector<int> n(T), m(T), k(T);
    int mx = 0;
    for (int i = 0; i < T; ++i) {
        cin >> n[i] >> m[i] >> k[i];
        mx = max(mx, k[i] + m[i]);
    }

    vector<long long> f, inv;
    prep(mx, f, inv);

    for (int t = 0; t < T; ++t) {
        int N = n[t], M = m[t], K = k[t];
        if (1LL * M * (N - 1) < K) {
            cout << 0 << '\n';
            continue;
        }
        long long ans = 0;
        int J = min(M, K / N);
        for (int j = 0; j <= J; ++j) {
            long long w1 = C(M, j, f, inv);
            long long w2 = C(K - j * N + M - 1, M - 1, f, inv);
            long long cur = w1 * w2 % MOD;
            if (j & 1) ans = (ans - cur + MOD) % MOD;
            else ans = (ans + cur) % MOD;
        }
        cout << ans << '\n';
    }
    return 0;
}
```

## Template 7 - Phân tích

```cpp
#include <bits/stdc++.h>
using namespace std;

static const int MAXA = 300000;
static const int MOD = 1000000007;

long long pw(long long a, long long e)
{
    long long r = 1;
    while (e)
    {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

long long C(int n, int k)
{
    if (n < k || k < 0) return 0;
    static long long fact[MAXA + 1], invfact[MAXA + 1];
    static bool built = false;
    if (!built)
    {
        fact[0] = 1;
        for (int i = 1; i <= MAXA; i++) fact[i] = fact[i - 1] * i % MOD;
        invfact[MAXA] = pw(fact[MAXA], MOD - 2);
        for (int i = MAXA; i > 0; i--) invfact[i - 1] = invfact[i] * i % MOD;
        built = true;
    }
    return fact[n] * invfact[k] % MOD * invfact[n - k] % MOD;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];

    vector<int> freq(MAXA + 1, 0);
    for (int x : a) freq[x]++;

    vector<int> cnt(MAXA + 1, 0);
    for (int i = 1; i <= MAXA; i++)
        for (int j = i; j <= MAXA; j += i)
            cnt[i] += freq[j];

    static long long dp[8][MAXA + 1];
    memset(dp, 0, sizeof(dp));

    for (int i = 1; i <= 7; i++)
    {
        for (int j = MAXA; j >= 1; j--)
        {
            long long val = C(cnt[j], i);
            for (int k = 2; k * j <= MAXA; k++)
                val = (val - dp[i][k * j] + MOD) % MOD;
            dp[i][j] = val;
        }
        if (dp[i][1] > 0)
        {
            cout << i;
            return 0;
        }
    }

    cout << -1;
    return 0;
}
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/algo/algebra/pie>)
- [Mở bản Markdown offline](<../../Tổ hợp và Xác suất/Bao hàm - Loại trừ (Principle of Inclusion-Exclusion).md>)

Các tên bài toán hoặc bộ bài tập được nhắc trong nội dung:

- `Để hiểu rõ hơn về các dạng bài này, ta tìm hiểu bài toán Chia kẹo Euler có chặn`
- `Với bài toán Chia kẹo Euler cơ bản, ta có $L i = 1$. Khi này, ta có thể biến`
- `Chia số kẹo còn lại theo bài toán Chia kẹo Euler cơ bản. Khi này, số kẹo`
- `tố, ta cùng tìm hiểu bài toán sau đây:`

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
