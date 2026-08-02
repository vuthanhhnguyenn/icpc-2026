---
title: "Quy hoạch động chữ số"
category: "Quy hoạch động"
source: "https://wiki.vnoi.info/algo/dp/digit-dp"
source_markdown: ../../Quy hoạch động/Quy hoạch động chữ số.md
code_blocks: 7
---

# Quy hoạch động chữ số

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Bài 1: Free_Contest_Testing_Round_3_-_DIGITSUM

```cpp
#include <bits/stdc++.h>
using namespace std;
long long dp[2][20][200];
int x[20];

long long f(int idx, bool smaller, int sum);
long long G(long long X);

int main () {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    long long a, b; cin >> a >> b;
    cout << G(b) - G(a - 1);

    return 0;
}

long long f(int idx, bool smaller, int sum){
    if(idx < 0) return sum;
    long long &memo = dp[smaller][idx][sum];
    if(memo != -1) return memo;
    // tìm limit
    int lim = smaller ? 9 : x[idx]; 
    memo = 0;
    // điền chữ số
    for(int digit = 0; digit <= lim; ++digit){
        // chuyển trạng thái
        memo += f(idx - 1, smaller || (digit < lim), sum + digit);
    }	
    return memo;
}

long long G(long long X){
    // phân tích X thành các chữ số
    int n = 0; x[n] = 0;
    while(X > 0){
        x[n++] = X % 10;
        X /= 10;
    }

    memset(dp, -1, sizeof(dp));  
    // chưa điền số nào => sum = 0
    return f(n - 1, 0, 0);    
}
```

## Template 2 - Bài 2: Atcoder_Educational_DP_Contest_S_-_Digit_Sum

```cpp
#include <bits/stdc++.h>
using namespace std;
const int N = 1e4 + 10;
const int MOD = 1e9 + 7;
long long dp[2][110][N];
int x[N];
int D;
string K;

long long f(int idx, bool smaller, int sum);
long long G(string &X);

int main () {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cin >> K >> D;
    cout << G(K);		
    
    return 0;
}
long long f(int idx, bool smaller, int sum){
    if(idx < 0) return sum == 0;
    long long &memo = dp[smaller][sum][idx];
    if(memo != -1) return memo;
    memo = 0;
    int lim = smaller ? 9 : x[idx];
    for(int i = 0; i <= lim; ++i){
        memo += f(idx - 1, smaller || (i < lim), (sum + i) % D);
        memo %= MOD;
    }
    return memo;
}
long long G(string &X){
    int n = 0; x[n] = 0;
    for(int i = X.length() - 1; i >= 0; --i){
        x[n++] = X[i] - '0';
    }
    memset(dp, -1, sizeof dp);
    return (f(n - 1, 0, 0) -1 + MOD) % MOD;
}
```

## Template 3 - Bài 3: Số_lượng_số

```cpp
#include <bits/stdc++.h>
using namespace std;
long long dp[2][20][180];
int x[20];
long long l, r; 
long long s;

long long f(int idx, bool smaller, int sum);
long long G(long long X);

int main () {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    int t; cin >> t;
    while(t--){
        cin >> l >> r;
        --l;
        long long sum = 0;
        for(s = 1; s <= 171; ++s){
            sum += G(r / s) - G(l / s);
        }
        cout << sum << '\n';
    }
    return 0;
}
long long f(int idx, bool smaller, int sum){
    if(idx < 0) return sum == s;
    long long &memo = dp[smaller][idx][sum];
    if(memo != -1) return memo;
    int lim = smaller ? 9 : x[idx];
    memo = 0;
    for(int digit = 0; digit <= lim; ++digit){
        memo += f(idx - 1, smaller || (digit < lim), sum + digit);
    }	
    return memo;
}
long long G(long long X){
    if(X <= 0) return 0;
    int n = 0; x[n] = 0;
    for(; X > 0; ++n){
        x[n] = X % 10;
        X /= 10;
    }
    memset(dp, -1, sizeof(dp));
    return f(n - 1, 0, 0);
}
```

## Template 4 - Tối ưu QHĐ chữ số

```cpp
#include <bits/stdc++.h>
using namespace std;
const int N = 20;
int x[N];
long long dp[N][172];

long long f(int idx, bool smaller, int sum);
long long G(long long X, long long sum);

int main () {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    memset(dp, -1, sizeof(dp));	
    int t; cin >> t;
    while(t--){
        long long x, y; cin >> x >> y;
        --x;
        long long cnt = 0;
        for(int i = 1; i < 172; ++i){
            cnt += G(y / i, i) - G(x / i, i);
        }
        cout << cnt << '\n';
    }


    
    return 0;
}
long long f(int idx, bool smaller, int sum){
    if(sum < 0) return 0;
    if(idx < 0) return !sum;
    long long &memo = dp[idx][sum];
    if(smaller && memo != -1) return memo;
    int lim = smaller ? 9 : x[idx];
    long long ans = 0;
    for(int i = 0; i <= lim; ++i){
        ans += f(idx - 1, smaller || (i < lim), sum - i);
    }

    if(smaller) return memo = ans;
    return ans;
}
long long G(long long X, long long sum){
    int n = 0;
    while(X){
        x[n++] = X % 10;
        X /= 10;
    }
    return f(n - 1, 0, sum);
}
```

## Template 5 - Bài 4: NUMTSN_-_369_Numbers

```cpp
#include <bits/stdc++.h>
using namespace std;
const int MOD = 1e9 + 7;
long long dp[51][51][51][51];
int x[51];

long long f(int idx, bool smaller, int three, int six, int nine);
long long G(string &X);
bool g(string &X);
int main (int argc, char const *argv[]) {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    memset(dp, -1, sizeof(dp));
    int t; cin >> t;
    while(t--){
        string a, b; cin >> a >> b;
        cout << (G(b) - G(a) + g(a) + MOD) % MOD << '\n';
    }	



    
    return 0;
}
long long f(int idx, bool smaller, int three, int six, int nine){
    if(idx < 0) return three > 0 && three == six && three == nine;
    long long &memo = dp[idx][three][six][nine];
    if(smaller && memo != -1) return memo;
    long long ans = 0;
    int lim = smaller ? 9 : x[idx];
    for(int i = 0; i <= lim; ++i){
        ans += f(idx - 1, smaller || (i < lim), three + (i == 3), six + (i == 6), nine + (i == 9));
        ans %= MOD;
    }

    if(smaller) memo = ans;
    return ans;
}

long long G(string &X){
    int n = 0; x[n] = 0;
    for(int i = X.length() - 1; i >= 0; --i){
        x[n++] = X[i] - '0';
    }
    return f(n - 1, 0, 0, 0, 0);
}
bool g(string &X){
    int three = 0, six = 0, nine = 0;
    for(char c : X){
        three += c == '3';
        six += c == '6';
        nine += c == '9';
    }
    return three > 0 && three == six && three == nine;
}
```

## Template 6 - Bài 5: Số_đặc_biệt

```cpp
#include <bits/stdc++.h>
using namespace std;
const int N = 1459;
long long dp[20][N];
int x[20];
vector<int> adj[N];
bitset<N> special;

void dfs(int u);
long long f(int idx, int smaller, int sum);
long long G(long long X);

int main () {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    memset(dp, -1, sizeof(dp));
    for(int i = 1; i < N; ++i){
        // xây dựng đồ thị với các cung: f(x) -> x
        int x = i;
        long long sum = 0;
        while(x > 0){
            int digit = x % 10;
            x /= 10;
            sum += digit * digit;
        }
        adj[sum].push_back(i);
    }
    
    // tìm các số đặc biệt <= 1458
    dfs(1);

    int t; cin >> t;
    while(t--){
        long long l, r; cin >> l >> r;
        cout << G(r) - G(l - 1) << '\n';
    }	
    
    return 0;
}

void dfs(int u){
    if(special[u]) return;
    special[u] = 1;
    for(int v : adj[u]) dfs(v);
}

long long f(int idx, int smaller, int sum){
    if(idx < 0) return !special[sum];
    long long &memo = dp[idx][sum];
    if(smaller && memo != -1) return memo;
    int lim = smaller ? 9 : x[idx];
    long long ans = 0;
    for(int i = 0; i <= lim; ++i){
        ans += f(idx - 1, smaller || (i < lim), sum + i * i);
    }

    if(smaller) return memo = ans;
    return ans;
}

long long G(long long X){
    int n = 0; x[n] = 0;
    for(; X > 0; ++n){
        x[n] = X % 10;
        X /= 10;
    }
    return f(n - 1, 0, 0);
}
```

## Template 7 - Bài 6: LUCKY13

```cpp
#include <bits/stdc++.h>
using namespace std;
long long dp[2][20];
int x[20];
long long f(int idx, bool one, bool smaller);
long long G(long long X);
int main () {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    memset(dp, -1, sizeof(dp));
    long long a, b;
    while(cin >> a >> b){
        cout << G(b) - G(a - 1) << '\n';
    }

    return 0;
}
long long f(int idx, bool one, bool smaller){
    if(idx < 0) return 1;
    long long &memo = dp[one][idx];
    if(smaller && memo != -1) return memo;
    int lim = smaller ? 9 : x[idx];
    long long sum = 0;
    for(int digit = 0; digit <= lim; ++digit){
        if(digit == 3 && one == 1) continue;
        sum += f(idx - 1, digit == 1, smaller || (digit < lim));
    }	
    if(smaller) memo = sum;
    return sum;
}
long long G(long long X){
    if(X < 0) return 0;
    int n = 0; x[n] = 0;
    for(; X > 0; ++n){
        x[n] = X % 10;
        X /= 10;
    }
    return f(n - 1, 0, 0);
}
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/algo/dp/digit-dp>)
- [Mở bản Markdown offline](<../../Quy hoạch động/Quy hoạch động chữ số.md>)

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
