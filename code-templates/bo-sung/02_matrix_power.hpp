#pragma once
#include <cassert>
#include <vector>

namespace vnoi_extra {

using Matrix = std::vector<std::vector<long long>>;

Matrix matrix_multiply(const Matrix& a, const Matrix& b, long long mod) {
    assert(!a.empty() && !b.empty() && a[0].size() == b.size());
    Matrix c(a.size(), std::vector<long long>(b[0].size(), 0));
    for (size_t i = 0; i < a.size(); ++i)
        for (size_t k = 0; k < b.size(); ++k)
            for (size_t j = 0; j < b[0].size(); ++j)
                c[i][j] = (c[i][j] + (__int128)a[i][k] * b[k][j]) % mod;
    return c;
}

Matrix matrix_power(Matrix base, long long exponent, long long mod) {
    assert(base.size() == base[0].size() && exponent >= 0);
    Matrix result(base.size(), std::vector<long long>(base.size(), 0));
    for (size_t i = 0; i < result.size(); ++i) result[i][i] = 1 % mod;
    while (exponent > 0) {
        if (exponent & 1) result = matrix_multiply(result, base, mod);
        base = matrix_multiply(base, base, mod);
        exponent >>= 1;
    }
    return result;
}

}  // namespace vnoi_extra
