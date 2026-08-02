#pragma once
#include <cstdlib>

namespace vnoi_extra {

long long extended_gcd(long long a, long long b, long long& x, long long& y) {
    if (!b) { x = 1; y = 0; return a; }
    long long x1, y1;
    long long g = extended_gcd(b, a % b, x1, y1);
    x = y1; y = x1 - (a / b) * y1;
    return g;
}

long long mod_inverse(long long a, long long mod) {
    long long x, y;
    long long g = extended_gcd(a, mod, x, y);
    if (std::llabs(g) != 1) return -1;
    x %= mod; if (x < 0) x += mod;
    return x;
}

}  // namespace vnoi_extra
