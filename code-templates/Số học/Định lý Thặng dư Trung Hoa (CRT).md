---
title: "Định lý Thặng dư Trung Hoa (CRT)"
category: "Số học"
source: "https://wiki.vnoi.info/algo/math/crt"
source_markdown: ../../Số học/Định lý Thặng dư Trung Hoa (CRT).md
code_blocks: 3
---

# Định lý Thặng dư Trung Hoa (CRT)

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Cài đặt

```cpp
const int MAXN = 8;
const pair <long long, long long> 
    INVALID_ROOT = {LLONG_MAX, LLONG_MAX};

// CTDL biểu diễn đồng dư thức, gồm số dư và modulo
struct Congruence {
    long long rem;
    long long mod;

    Congruence(long long __rem, long long __mod) {
        rem = __rem;
        mod = __mod;
        if (mod) {
            rem %= mod;
            if (rem < 0) {
                rem += mod;
            }
        }
    }
};

// Hàm trả về ƯCLN của a và b, biến đổi x, y thoả mãn ax + by = gcd(a, b)
long long extEuclid(long long a, long long b, 
                    long long &x, long long& y) {
    if (b == 0) {
        x = 1;
        y = 0;
        return a;
    }
    long long q = a / b;
    long long r = a - b * q;
    long long x1 = 0, y1 = 0;
    long long d = extEuclid(b, r, x1, y1);
    x = y1;
    y = x1 - q * y1;
    return d;
}

// Tính nghịch đảo modulo bằng cách giải phương trình Diophantus
long long invMod(long long num, long long mod) {
    long long inv = 0;
    long long y = 0;
    extEuclid(num, mod, inv, y);
    inv %= mod;
    if (inv < 0) {
        inv += mod;
    }
    return inv;
}

// Nghiệm của phương trình là một đồng dư thức mà, đúng không?
Congruence solveCongruenceEqSet(vector <Congruence>& eqSet) {
    Congruence sol(0, 1);

    for (int i = 0; i < (int)eqSet.size(); i++) {
        sol.mod *= eqSet[i].mod;
    }

    vector <long long> p;
    vector <long long> pInv;
    for (int i = 0; i < (int)eqSet.size(); i++) {
        p.push_back(sol.mod / eqSet[i].mod);
        pInv.push_back(invMod(p[i], eqSet[i].mod));
    }

    for (int i = 0; i < (int)eqSet.size(); i++) {
        long long prod = 1;
        prod = prod * p[i] % sol.mod;
        prod = prod * pInv[i] % sol.mod;
        prod = prod * eqSet[i].rem % sol.mod;
        sol.rem += prod;
    }
    sol.rem %= sol.mod;

    return sol;
}
```

## Template 2 - Trường hợp modulo không nguyên tố cùng nhau

```cpp
const int MAXX = 1e6 + 1;

int minPDiv[MAXX];

// Sàng nguyên tố (nhớ gọi hàm này trước khi làm bất cứ việc gì)
void sieve() {
    for (int i = 2; i < MAXX; i ++) {
        if (minPDiv[i]) {
            continue;
        }
        minPDiv[i] = i;
        for (int j = i + i; j < MAXX; j += i) {
            minPDiv[j] = (minPDiv[j] ? minPDiv[j] : i);
        }
    }
}

// Phân tích một số ra TSNT dưới dạng tích của các luỹ thừa
vector<int> poweredPrimeDivisors(int x) {
    vector<int> ret;
    int pp = 1;
    int curPDiv = minPDiv[x];
    while (x != 1) {
        if (minPDiv[x] != curPDiv) {
            ret.push_back(pp);
            curPDiv = minPDiv[x];
            pp = curPDiv;
        } else {
            pp *= minPDiv[x];
        }
        x /= minPDiv[x];
    }
    ret.push_back(pp);
    return ret;
}

// Hàm sắp xếp các phương trình theo cơ số của modulo,
// dùng trong sort
bool compCongruenceByModuloBase(
    Congruence eq1, Congruence eq2) {
    if (minPDiv[eq1.mod] == minPDiv[eq2.mod]) {
        return eq1.mod < eq2.mod;
    }
    return minPDiv[eq1.mod] < minPDiv[eq2.mod];
}

// Tách các phương trình thành các phương trình nhỏ hơn với modulo
// nguyên tố cùng nhau
bool factor(vector<Congruence>& eqSet) {
    // Phân tích các modulo ra thừa số nguyên tố
    vector<Congruence> pEqSet;
    for (auto eq : eqSet) {
        vector<int> ppDivs = poweredPrimeDivisors(eq.mod);
        for (auto d : ppDivs) {
            pEqSet.push_back(Congruence(eq.rem, d));
        }
    }
    
    // Sắp xếp các phương trình theo cơ số của modulo
    sort(pEqSet.begin(), pEqSet.end(),
         compCongruenceByModuloBase);
    
    // Kiểm tra hệ phương trình vô nghiệm
    for (int i = 1; i < (int)pEqSet.size(); i++) {
        auto eq1 = pEqSet[i - 1];
        auto eq2 = pEqSet[i];
        if (minPDiv[eq1.mod] == minPDiv[eq2.mod]) {
            if (eq2.rem % eq1.mod != eq1.rem) {
                return 0;
            }
        }
    }
    
    // Loại bỏ các modulo nhỏ
    eqSet.clear();
    for (int i = pEqSet.size() - 1; i >= 0; i--) {
        if (eqSet.empty() || minPDiv[pEqSet[i].mod] 
            != minPDiv[eqSet.back().mod]) {
            eqSet.push_back(pEqSet[i]);
        }
    }
    return 1;
}

Congruence solveCongruenceEqSet(vector<Congruence>& eqSet) {
    if (!factor(eqSet)) {
        return Congruence(0, 0);
    }

    Congruence sol(0, 1);

    for (int i = 0; i < (int)eqSet.size(); i++) {
        sol.mod *= eqSet[i].mod;
    }

    vector <long long> p;
    vector <long long> pInv;
    for (int i = 0; i < (int)eqSet.size(); i++) {
        p.push_back(sol.mod / eqSet[i].mod);
        pInv.push_back(invMod(p[i], eqSet[i].mod));
    }

    for (int i = 0; i < (int)eqSet.size(); i++) {
        long long prod = 1;
        prod = prod * p[i] % sol.mod;
        prod = prod * pInv[i] % sol.mod;
        prod = prod * eqSet[i].rem % sol.mod;
        sol.rem += prod;
    }
    sol.rem %= sol.mod;

    return sol;
}
```

## Template 3 - Cách tiếp cận khác

```cpp
const pair <long long, long long> 
    INVALID_ROOT = {LLONG_MAX, LLONG_MAX};

Congruence solveInduction(vector <Congruence>& eqSet, int solved) {
    Congruence sol(0, 1), lastSol(0, 1);
    if (solved == 1) {
        lastSol = eqSet[0];
    } else {
        lastSol = solveInduction(eqSet, solved - 1);
    }
    if (!lastSol.mod) {
        return Congruence(0, 0);
    }
    
    // Tìm cặp số x, y để ax + by = gcd(a, b)
    pair<long long, long long> p = {0, 0};
    long long d = extEuclid(lastSol.mod, eqSet[solved].mod, 
                            p.first, p.second);
    
    // Điều kiện vô nghiệm của phương trình Diophantus
    if ((eqSet[solved].rem - lastSol.rem) % d) {
        return Congruence(0, 0);
    }

    // Đưa ra nghiệm đúng của phương trình Diophantus và
    // tìm nghiệm của hệ đến phương trình hiện tại
    sol.rem = p.first * (eqSet[solved].rem - lastSol.rem) / d 
        % (eqSet[solved].mod / d) * lastSol.mod 
        + lastSol.rem;
    sol.mod = lastSol.mod * eqSet[solved].mod / d;
    sol.rem %= sol.mod;
    if (sol.rem < 0) {
        sol.rem += sol.mod;
    }
    return sol;
}

Congruence solveCongruenceEqSet(vector <Congruence>& eqSet) {
    if (eqSet.size() == 1) {
        return eqSet.front();
    }
    return solveInduction(eqSet, eqSet.size() - 1);
}
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/algo/math/crt>)
- [Mở bản Markdown offline](<../../Số học/Định lý Thặng dư Trung Hoa (CRT).md>)

Các tên bài toán hoặc bộ bài tập được nhắc trong nội dung:

- `Đề bài: LQDOJ - Hàn Tín điểm binh`
- `(m 1, m 2, ..., m n)$ cũng là nghiệm của (*). Vì vậy, thông thường các bài toán`
- `Codeforces - Billards`
- `Codeforces - Remainders Game`

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
