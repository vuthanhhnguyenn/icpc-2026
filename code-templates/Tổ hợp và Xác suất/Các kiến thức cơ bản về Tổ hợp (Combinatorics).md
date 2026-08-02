---
title: "Các kiến thức cơ bản về Tổ hợp (Combinatorics)"
category: "Tổ hợp và Xác suất"
source: "https://wiki.vnoi.info/translate/he/Number-Theory-5"
source_markdown: ../../Tổ hợp và Xác suất/Các kiến thức cơ bản về Tổ hợp (Combinatorics).md
code_blocks: 2
---

# Các kiến thức cơ bản về Tổ hợp (Combinatorics)

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Đếm số đường đi trên lưới (Paths Across a Grid)

```cpp
/*
Sử dụng công thức truy hồi:
    nCr = (n-1)Cr + (n-1)C(r-1)

ta dễ dàng khởi tạo tất cả các giá trị nCr trong O(N^2).

Code có thể chạy được với n <= 5000 và mod bất kỳ (không cần nguyên tố).
*/
//by Tanmay Chaudhari
#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;
long long ncr[5005][5005];

void precompute()
{
    int k;
    for (int i = 0; i < 5001; i++)
    {
        ncr[i][0] = ncr[i][i] = 1;
        k = i >> 1;
        for (int j = 1; j < k + 1; j++)
            ncr[i][j] = ncr[i][i - j] = (ncr[i - 1][j] + ncr[i - 1][j - 1]) % MOD;
    }
}

int main()
{
    precompute();
    cout << ncr[4892][231] << endl;
    return 0;
}
```

## Template 2 - Đếm số đường đi trên lưới (Paths Across a Grid)

```cpp
/*
Tính nCr trong O(N) với mod P nguyên tố.

Ta sử dụng công thức nCr = n! / r! / (n-r)!

Khởi tạo trước fac[i] = i! mod P
Khởi tạo trước ifac[i] = i!^-1 mod P (nghịch đảo modulo P của i!).

Từ đó dễ dàng tính được nCr trong O(1).
*/
//by Tanmay Chaudhari
#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;
#define N 2123456
#define LL long long

LL fac[N], ifac[N];

LL PowerMod(LL a, LL n){
    LL ret = 1;
    while (n){
        if (n & 1){
            ret *= a;
            ret %= MOD;
        }
        a *= a;
        a %= MOD;
        n /= 2;
    }
    return ret;
}

inline void precompute(){
    int i;
    fac[0] = 1;
    for (i = 1; i < N; i++){
        fac[i] = (i * fac[i - 1]) % MOD;
    }
    ifac[N - 1] = PowerMod(fac[N - 1], MOD - 2);
    for (i = N - 2; i >= 0; i--){
        ifac[i] = ((i + 1) * ifac[i + 1]) % MOD;
    }
}

LL com(int n, int r){
    LL ret = fac[n];
    ret *= ifac[r];
    ret %= MOD;
    ret *= ifac[n - r];
    ret %= MOD;
    return ret;
}

int main()
{
    precompute();
    cout << com(4892,231) << endl;
    return 0;
}
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/translate/he/Number-Theory-5>)
- [Mở bản Markdown offline](<../../Tổ hợp và Xác suất/Các kiến thức cơ bản về Tổ hợp (Combinatorics).md>)

Các tên bài toán hoặc bộ bài tập được nhắc trong nội dung:

- `Ta xét bài toán sau:`
- `VNOJ - TREELINE`

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
