#include <bits/stdc++.h>
using namespace std;

// ============================================================
// 8.1 Big Integer bằng string: +, -, *, /, %, modulo
// ============================================================
// Không dùng boost::multiprecision; phù hợp khi đề bắt tự xử lý số rất lớn.
//
// Với A có n chữ số, B có m chữ số:
// - add/sub: O(max(n,m)) time, O(max(n,m)) space.
// - multiply: O(n*m) time, O(n+m) space (schoolbook multiplication).
// - divide: O(n*m) time về thực tế với mỗi chữ số quotient thử 0..9
//           (binary search 0..9 chỉ là hằng số nhỏ), O(n+m) space.
// - mod với long long: O(n) time, O(1) auxiliary space.
//
// Quy ước:
// - Các hàm add/sub/mul/divide/remainder hỗ trợ dấu '+'/'-'.
// - divide/remainder dùng quy tắc giống C++: thương truncate về 0,
//   remainder cùng dấu với số bị chia.
// - modPositive(a, m) trả modulo toán học trong [0, |m|-1].
namespace BigIntString {

struct Num {
    int sign;      // +1 hoặc -1
    string mag;    // trị tuyệt đối, không có leading zero; "0" nếu bằng 0
};

// Xóa leading zero của số KHÔNG dấu.
inline string stripZeros(string s) {
    size_t p = s.find_first_not_of('0');
    return (p == string::npos ? "0" : s.substr(p));
}

// Chuẩn hóa chuỗi có dấu thành {sign, magnitude}.
inline Num parse(const string& s) {
    if (s.empty()) return {+1, "0"};

    int sign = +1;
    size_t pos = 0;

    if (s[0] == '+' || s[0] == '-') {
        sign = (s[0] == '-' ? -1 : +1);
        pos = 1;
    }

    string mag = stripZeros(s.substr(pos));
    if (mag == "0") sign = +1; // tránh biểu diễn "-0"

    return {sign, mag};
}

// Ghép sign + magnitude về string chuẩn.
inline string format(int sign, string mag) {
    mag = stripZeros(mag);
    if (mag == "0") return "0";
    return (sign < 0 ? "-" + mag : mag);
}

// So sánh |a| và |b|, a/b đều KHÔNG dấu và đã/hoặc chưa chuẩn hóa.
// Return: -1 nếu |a|<|b|, 0 nếu bằng, +1 nếu lớn hơn.
inline int cmpAbs(string a, string b) {
    a = stripZeros(a);
    b = stripZeros(b);

    if (a.size() != b.size())
        return (a.size() < b.size() ? -1 : +1);
    if (a == b) return 0;
    return (a < b ? -1 : +1);
}

// |a| + |b|, a/b KHÔNG dấu.
inline string addAbs(string a, string b) {
    reverse(a.begin(), a.end());
    reverse(b.begin(), b.end());

    string res;
    int carry = 0;
    int n = max(a.size(), b.size());

    for (int i = 0; i < n || carry; ++i) {
        int x = (i < (int)a.size() ? a[i] - '0' : 0);
        int y = (i < (int)b.size() ? b[i] - '0' : 0);
        int sum = x + y + carry;

        res.push_back(char('0' + sum % 10));
        carry = sum / 10;
    }

    reverse(res.begin(), res.end());
    return stripZeros(res);
}

// |a| - |b|, YÊU CẦU |a| >= |b|, a/b KHÔNG dấu.
inline string subAbs(string a, string b) {
    reverse(a.begin(), a.end());
    reverse(b.begin(), b.end());

    string res;
    int borrow = 0;

    for (int i = 0; i < (int)a.size(); ++i) {
        int x = (a[i] - '0') - borrow;
        int y = (i < (int)b.size() ? b[i] - '0' : 0);

        if (x < y) {
            x += 10;
            borrow = 1;
        } else {
            borrow = 0;
        }

        res.push_back(char('0' + (x - y)));
    }

    while (res.size() > 1 && res.back() == '0') res.pop_back();
    reverse(res.begin(), res.end());
    return stripZeros(res);
}

// Cộng 2 số nguyên lớn có dấu.
inline string add(const string& A, const string& B) {
    Num a = parse(A), b = parse(B);

    if (a.sign == b.sign)
        return format(a.sign, addAbs(a.mag, b.mag));

    int cmp = cmpAbs(a.mag, b.mag);
    if (cmp == 0) return "0";
    if (cmp > 0) return format(a.sign, subAbs(a.mag, b.mag));
    return format(b.sign, subAbs(b.mag, a.mag));
}

// Đổi dấu số nguyên lớn.
inline string negate(const string& A) {
    Num a = parse(A);
    return format(-a.sign, a.mag);
}

// A - B.
inline string sub(const string& A, const string& B) {
    return add(A, negate(B));
}

// Nhân magnitude a với 1 chữ số digit trong [0,9].
// KEY: dùng trong long division.
inline string mulAbsDigit(const string& a, int digit) {
    if (digit == 0 || stripZeros(a) == "0") return "0";

    string res;
    int carry = 0;

    for (int i = (int)a.size() - 1; i >= 0; --i) {
        int cur = (a[i] - '0') * digit + carry;
        res.push_back(char('0' + cur % 10));
        carry = cur / 10;
    }

    while (carry) {
        res.push_back(char('0' + carry % 10));
        carry /= 10;
    }

    reverse(res.begin(), res.end());
    return stripZeros(res);
}

// Nhân 2 số nguyên lớn bằng schoolbook multiplication.
inline string mul(const string& A, const string& B) {
    Num a = parse(A), b = parse(B);
    if (a.mag == "0" || b.mag == "0") return "0";

    int n = a.mag.size(), m = b.mag.size();
    vector<int> d(n + m, 0); // d[i] giữ digit/carry trung gian

    for (int i = n - 1; i >= 0; --i) {
        for (int j = m - 1; j >= 0; --j) {
            d[i + j + 1] += (a.mag[i] - '0') * (b.mag[j] - '0');
        }
    }

    // KEY: d[k] có thể > 9, normalize carry từ phải sang trái.
    for (int k = n + m - 1; k > 0; --k) {
        d[k - 1] += d[k] / 10;
        d[k] %= 10;
    }

    string res;
    int i = 0;
    while (i < n + m - 1 && d[i] == 0) ++i;
    for (; i < n + m; ++i) res.push_back(char('0' + d[i]));

    return format(a.sign * b.sign, res);
}

// Chia 2 magnitude dương/0: trả {quotient, remainder}.
// YÊU CẦU b != 0, a/b KHÔNG dấu.
inline pair<string,string> divmodAbs(string a, string b) {
    a = stripZeros(a);
    b = stripZeros(b);
    if (b == "0") throw domain_error("BigIntString: division by zero");

    if (cmpAbs(a, b) < 0) return {"0", a};

    string q;
    string cur = "0"; // phần dư hiện tại khi long division

    for (char digitChar : a) {
        // cur = cur * 10 + digitChar
        if (cur == "0") cur = string(1, digitChar);
        else cur.push_back(digitChar);
        cur = stripZeros(cur);

        // Tìm chữ số quotient lớn nhất x in [0,9] sao cho b*x <= cur.
        int lo = 0, hi = 9, best = 0;
        while (lo <= hi) {
            int mid = (lo + hi) / 2;
            string prod = mulAbsDigit(b, mid);

            if (cmpAbs(prod, cur) <= 0) {
                best = mid;
                lo = mid + 1;
            } else {
                hi = mid - 1;
            }
        }

        q.push_back(char('0' + best));
        if (best != 0)
            cur = subAbs(cur, mulAbsDigit(b, best));
    }

    return {stripZeros(q), stripZeros(cur)};
}

// Chia nguyên có dấu giống C++: quotient truncate về 0.
// Trả {quotient, remainder}; remainder cùng dấu với A.
inline pair<string,string> divmod(const string& A, const string& B) {
    Num a = parse(A), b = parse(B);
    if (b.mag == "0") throw domain_error("BigIntString: division by zero");

    auto [qMag, rMag] = divmodAbs(a.mag, b.mag);
    string q = format(a.sign * b.sign, qMag);
    string r = format(a.sign, rMag);
    return {q, r};
}

// A / B (chia nguyên, truncate về 0).
inline string divide(const string& A, const string& B) {
    return divmod(A, B).first;
}

// A % B theo semantics C++: remainder có thể âm nếu A âm.
inline string remainder(const string& A, const string& B) {
    return divmod(A, B).second;
}

// Modulo toán học: kết quả luôn thuộc [0, |M|-1].
// M có thể là Big Integer dạng string.
inline string modPositive(const string& A, const string& M) {
    Num m = parse(M);
    if (m.mag == "0") throw domain_error("BigIntString: modulo by zero");

    string r = remainder(A, m.mag);
    if (!r.empty() && r[0] == '-') r = add(r, m.mag);
    return stripZeros(r);
}

// -------------------------
// Modulo với mod kiểu long long
// -------------------------

// A % mod, nhưng trả kết quả chuẩn trong [0, mod-1].
// Dùng khi A có hàng nghìn/hàng triệu chữ số nhưng mod vừa long long.
inline long long modLL(const string& A, long long mod) {
    if (mod <= 0) throw invalid_argument("BigIntString: mod must be > 0");

    Num a = parse(A);
    long long r = 0;

    for (char c : a.mag) {
        // __int128 tránh overflow tại r*10 khi mod gần 1e18.
        r = (long long)(((__int128)r * 10 + (c - '0')) % mod);
    }

    if (a.sign < 0 && r != 0) r = mod - r;
    return r;
}

inline long long addMod(const string& A, const string& B, long long mod) {
    long long a = modLL(A, mod), b = modLL(B, mod);
    return (long long)(((__int128)a + b) % mod);
}

inline long long subMod(const string& A, const string& B, long long mod) {
    long long a = modLL(A, mod), b = modLL(B, mod);
    return (long long)((((__int128)a - b) % mod + mod) % mod);
}

inline long long mulMod(const string& A, const string& B, long long mod) {
    long long a = modLL(A, mod), b = modLL(B, mod);
    return (long long)((__int128)a * b % mod);
}

// Extended GCD dùng __int128 để giảm nguy cơ overflow hệ số trung gian.
inline tuple<__int128,__int128,__int128> extGcd128(__int128 a, __int128 b) {
    if (b == 0) return {a, 1, 0};
    auto [g, x1, y1] = extGcd128(b, a % b);
    return {g, y1, x1 - (a / b) * y1};
}

// Nghịch đảo a^{-1} mod m. Chỉ tồn tại khi gcd(a,m)=1.
inline long long invModLL(long long a, long long mod) {
    a %= mod;
    if (a < 0) a += mod;

    auto [g, x, y] = extGcd128(a, mod);
    if (g != 1) throw domain_error("BigIntString: modular inverse does not exist");

    x %= mod;
    if (x < 0) x += mod;
    return (long long)x;
}

// A / B (mod mod) = A * inverse(B) (mod mod).
// KEY: KHÔNG phải chia nguyên rồi mới lấy mod.
// Điều kiện: gcd(B, mod) = 1.
inline long long divMod(const string& A, const string& B, long long mod) {
    long long a = modLL(A, mod);
    long long b = modLL(B, mod);
    long long invB = invModLL(b, mod);
    return (long long)((__int128)a * invB % mod);
}

} // namespace BigIntString


// ============================================================
// USAGE DEMO
// Khi thi: giữ module BigIntString ở trên và viết lời giải trong main().
// ============================================================
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    using namespace BigIntString;

    string A, B;
    cin >> A >> B;

    cout << "A + B = " << add(A, B) << '\n';
    cout << "A - B = " << sub(A, B) << '\n';
    cout << "A * B = " << mul(A, B) << '\n';

    // B phải khác 0 cho phép chia nguyên / lấy dư.
    if (parse(B).mag != "0") {
        cout << "A / B = " << divide(A, B) << '\n';
        cout << "A % B = " << remainder(A, B) << '\n';
    }

    const long long MOD = 1'000'000'007LL;
    cout << "A mod MOD = " << modLL(A, MOD) << '\n';
    cout << "(A+B) mod MOD = " << addMod(A, B, MOD) << '\n';
    cout << "(A-B) mod MOD = " << subMod(A, B, MOD) << '\n';
    cout << "(A*B) mod MOD = " << mulMod(A, B, MOD) << '\n';

    // Chia modulo chỉ dùng khi gcd(B, MOD) = 1:
    // cout << divMod(A, B, MOD) << '\n';

    return 0;
}
