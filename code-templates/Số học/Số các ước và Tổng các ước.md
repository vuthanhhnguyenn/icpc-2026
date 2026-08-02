---
title: "Số các ước và Tổng các ước"
category: "Số học"
source: "https://wiki.vnoi.info/algo/math/divisors"
source_markdown: ../../Số học/Số các ước và Tổng các ước.md
code_blocks: 7
---

# Số các ước và Tổng các ước

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Cách 1: Duyệt để tìm ước

```cpp
int divCount(int n) {
    int ret = 0;
    for (int i = 1; i <= n; i ++)
        ret += (n % i == 0);
    return ret;
}
```

## Template 2 - Cách 1: Duyệt để tìm ước

```cpp
int divCount(long long n) {
    int ret = 0;
    for (int i = 1; 1ll * i * i <= n; i ++) {
        ret += 2 * (n % i == 0);
        if (1ll * i * i == n) ret --;
    }
    return ret;
}
```

## Template 3 - Cách 2: Sử dụng sàng nguyên tố

```cpp
const int MAXN = 1e6;

vector<int> primes;
vector<bool> isPrime;

void sieve() {
    isPrime.assign(MAXN + 1, 1);
    isPrime[0] = isPrime[1] = 0;
    for (int i = 2; i <= MAXN; i++) {
        if (!isPrime[i]) continue;
        primes.push_back(i);
        for (int j = i + i; j <= MAXN; j += i) {
            isPrime[j] = 0;
        }
    }
}

int countDiv(long long n) {
    if (n == 1) return 1;
    vector<int> powV;
    for (auto p : primes) {
        int cnt = 0;
        while (n % p == 0) {
            n /= p;
            ++cnt;
        }
        if (cnt) powV.push_back(cnt);
    }
    if (n != 1) powV.push_back(1);
    int ret = 1;
    for (auto i : powV) ret *= (i + 1);
    return ret;
}

void solution() {
    sieve();
    long long n;
    cin >> n;
    cout << countDiv(n);
}
```

## Template 4 - Cách 2: Sử dụng sàng nguyên tố

```cpp
const int MAXN = 1e6;

vector<int> primes;
vector<bool> isPrime;

void sieve() {
    isPrime.assign(MAXN + 1, 1);
    isPrime[0] = isPrime[1] = 0;
    for (int i = 2; i <= MAXN; i++) {
        if (!isPrime[i]) continue;
        primes.push_back(i);
        for (int j = i + i; j <= MAXN; j += i) {
            isPrime[j] = 0;
        }
    }
}

long long binaryPower(long long a, long long k, long long n) {
    a = a % n;
    long long res = 1;
    while (k) {
        if (k & 1)
            res = (res * a) % n;
        a = (a * a) % n;
        k /= 2;
    }
    return res;
}

bool test(long long a, long long n, long long k, long long m) {
    long long mod = binaryPower(a, m, n);
    if (mod == 1 || mod == n - 1)
            return 1;
    for (int l = 1; l < k; ++l) {
        mod = (mod * mod) % n;
        if (mod == n - 1)
            return 1;
    }
    return 0;
}

bool isPrimeRabinMiller(long long n) {
    vector<int> checkSet = {2, 3, 5, 7,
                            11, 13, 17, 19,
                            23, 29, 31, 37};
    if (n <= 37) {
        for (int i : checkSet) {
            if (i == n) return 1;
        }
        return 0;
    }

    long long k = 0, m = n - 1;
    while (m % 2 == 0) {
        m /= 2;
        k++;
    }

    for (auto a : checkSet)
        if (!test(a, n, k, m))
            return 0;
    return 1;
}

bool isSquare(long long n){
    long long c = sqrt(n + 4);
    return c * c == n || (c - 1) * (c - 1) == n;
}

int countDiv(long long n) {
    if (n == 1) return 1;
    vector<int> powV;
    for (auto p : primes) {
        int cnt = 0;
        while (n % p == 0) {
            n /= p;
            ++cnt;
        }
        if (cnt) powV.push_back(cnt);
    }
    if (n != 1) {
        if (isPrimeRabinMiller(n)) powV.push_back(1);
        else if (isSquare(n)) powV.push_back(2);
        else {
            powV.push_back(1);
            powV.push_back(1);
        }
    }
    int ret = 1;
    for (auto i : powV) ret *= (i + 1);
    return ret;
}

void solution() {
    sieve();
    long long n;
    cin >> n;
    cout << countDiv(n);
}
```

## Template 5 - Bài toán 2: Đếm số ước của nhiều số

```cpp
const int MAXN = 1e6;

vector<int> minPDiv;

void sieve() {
    minPDiv.resize(MAXN + 1);
    for (int i = 2; i <= MAXN; i++) {
        if (minPDiv[i]) continue;
        minPDiv[i] = i;
        for (int j = i + i; j <= MAXN; j += i) {
            minPDiv[j] = i;
        }
    }
}

int countDiv(int n) {
    if (n == 1) return 1;
    vector<int> powV;
    int lastDiv = 0;
    int cnt = 0;
    while (n != 1) {
        if (minPDiv[n] != lastDiv) {
            if (cnt) powV.push_back(cnt);
            cnt = 0;
        }
        ++cnt;
        lastDiv = minPDiv[n];
        n /= minPDiv[n];
    }
    if (cnt) powV.push_back(cnt);
    int ret = 1;
    for (auto i : powV) ret *= (i + 1);
    return ret;
}

void solution() {
    sieve();
    int q;
    cin >> q;
    while (q--) {
        int n;
        cin >> n;
        cout << countDiv(n) << "\n";
    }
}
```

## Template 6 - Bài toán 3: Đếm tổng số lượng ước trên một khoảng

```cpp
long long accCountDiv(long long n) {
    long long ret = 0;
    for (int i = 1; 1ll * i * i <= n; i ++)
        ret += n / i;
    for (int i = 1; i < n / (int)sqrt(n); i ++)
        ret += 1ll * (n / i - n / (i + 1)) * i;
    return ret;
}

void solution() {
    long long n;
    cin >> n;
    cout << accCountDiv(n);
}
```

## Template 7 - Bài toán tính tổng các ước

```cpp
int divSum(int n) {
    int ret = 0;
    for (int i = 1; i * i <= n; i ++) {
        ret += (i + n / i) * (n % i == 0);
        if (i * i == n) ret -= i;
    }
    return ret;
}
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/algo/math/divisors>)
- [Mở bản Markdown offline](<../../Số học/Số các ước và Tổng các ước.md>)

Các tên bài toán hoặc bộ bài tập được nhắc trong nội dung:

- `Với nhiều coder, đây là một trong những bài toán beginner không thể không làm`
- `qua. Đây là bài toán thường được sử dụng như một ví dụ về việc phải tìm cách để`
- `(N\sqrt[3]{N})$ và $O(N\text{log }N)$. Tuy vậy, bài toán này còn có một lời`
- `Do vậy, kết quả của bài toán sẽ trở thành:`
- `Một cách rất tự nhiên, ta có một lời giải đơn giản cho bài toán này giống như`
- `Tương ứng với cách thứ hai của bài toán trên, hàm tổng các ước cũng có một tính`
- `thừa số nguyên tố. Tuỳ vào bài toán mà độ phức tạp phù hợp sẽ là $O(\sqrt`
- `biết cụ thể các ước. Tuy nhiên, bài toán tính tổng các ước của một số duy nhất`
- `Codeforces - Divisions (Bài F)`
- `CSES - Counting Divisors`
- `CSES - Sum of Divisors`
- `CSES - Divisor Analysis`
- `VNOJ - Educational Backtracking: Số ước số`

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
