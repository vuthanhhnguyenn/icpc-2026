---
title: "Phi hàm Euler"
category: "Số học"
source: "https://wiki.vnoi.info/algo/algebra/phi-ham-euler"
source_markdown: ../../Số học/Phi hàm Euler.md
code_blocks: 5
---

# Phi hàm Euler

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Cách tính

```cpp
int phi(int n){
    int totient = n;
    for(int i = 2; 1ll * i * i <= n; ++i){
        if(n % i == 0){ // i là số nguyên tố
            while(n % i == 0) n /= i;
            totient -= totient / i; // tương đương totient * (1 - 1/i)
        }
    }
    if(n != 1) totient -= totient / n;

    return totient;
}
```

## Template 2 - Sàng phi hàm Euler

```cpp
int phi[N];

void sievePhi(int n){
    for(int i = 1; i <= n; ++i) phi[i] = i;
    for(int i = 2; i <= n; ++i){
        if(phi[i] == i){ // i là số nguyên tố
            for(int j = i; j <= n; j += i){
               phi[j] -= phi[j] / i;  // tương đương phi[j] * (1 - 1/i)
            }
        }
    }
}
```

## Template 3 - Sàng phi hàm Euler

```cpp
int phi[N];

void sievePhi(int n){
    for(int i = 1; i <= n; ++i) phi[i] = i;
    for(int i = 1; i <= n; ++i){
        for(int j = i + i; j <= n; j += i){
           phi[j] -= phi[i];
        }
    }
}
```

## Template 4 - ICPC_2023_miền_Bắc_-_L:_Euler

```cpp
#include <bits/stdc++.h>
using namespace std;
const int N = 5e6 + 10;
const int MOD = 998'244'353;
int phi[N];

int calcPhi(int n); // tính phi hàm Euler của n
void sievePhi(int n); // sàng phi hàm Euler từ 1 đến n
int mul(int a, int b); // tính (a * b) % MOD

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    int a, b; cin >> a >> b;
    sievePhi(b);
    int phiA = calcPhi(a); 
    long long sum = 0;
    for(int i = 1; i <= b; ++i){ 
        int g = __gcd(a, i);
        // phi(ab) = phi(a) * phi(b) * d / phi(d), g = UCLN(a, b)
        sum = sum + ((1ll * phi[i] * phiA / phi[g] * g) % MOD);
        sum %= MOD;
    }
    cout << sum;
    return 0;
}

int calcPhi(int n){
    int totient = n;
    for(int i = 2; 1ll * i * i <= n; ++i){
        if(n % i == 0){
            while(n % i == 0) n /= i;
            totient -= totient / i;
        }
    }
    if(n != 1) totient -= totient / n;

    return totient;
}


void sievePhi(int n) {
    for (int i = 0; i <= n; ++i) phi[i] = i;
    for (int i = 2; i <= n; ++i) {
        if (phi[i] == i) {
            for (int j = i; j <= n; j += i) {
                phi[j] -= phi[j] / i; 
            }
        }
    }
}

int mul(int a, int b){
    return (1ll * a * b) % MOD;
}
```

## Template 5 - Tổng_các_ước_chung_lớn_nhất

```cpp
#include <bits/stdc++.h>
#define ll long long
using namespace std;
const int N = 1e6 + 10;
ll phi[N];
ll sum[N];

void init();

int main () {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    init();
    int n;
    while(cin >> n, n){
        cout << sum[n] << '\n';
    }
    
    return 0;
}
void init(){
    for (int i = 0; i < N; ++i) phi[i] = i;
    for (int i = 2; i < N; ++i) {
        if (phi[i] == i) {
            for (int j = i; j < N; j += i) phi[j] -= phi[j] / i;
        }
    }
    for(int i = 1; i < N; ++i){
        for(int j = 2; i * j < N; ++j){
            sum[i * j] += i * phi[j];
        }
        sum[i] += sum[i - 1];
    }
}
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/algo/algebra/phi-ham-euler>)
- [Mở bản Markdown offline](<../../Số học/Phi hàm Euler.md>)

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
