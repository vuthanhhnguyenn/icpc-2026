#pragma once
#include <cassert>
#include <cstdint>

namespace vnoi_extra {

// Tính a^e mod mod trong O(log e). Dùng __int128 để tránh tràn khi mod gần 1e18.
long long mod_pow(long long a, long long e, long long mod) {
    assert(mod > 0 && e >= 0);
    a %= mod;
    long long result = 1 % mod;
    while (e > 0) {
        if (e & 1) result = static_cast<long long>((__int128)result * a % mod);
        a = static_cast<long long>((__int128)a * a % mod);
        e >>= 1;
    }
    return result;
}

}  // namespace vnoi_extra
