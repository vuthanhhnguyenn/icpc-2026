---
title: "Nhân nhanh đa thức - FFT"
category: "Đại số - Giải tích"
source: "https://wiki.vnoi.info/algo/trick/FFT"
source_markdown: ../../Đại số - Giải tích/Nhân nhanh đa thức - FFT.md
code_blocks: 8
---

# Nhân nhanh đa thức - FFT

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Biến đổi ngược

```cpp
using cd = complex<long double>;

void fft(vector<cd> &a, bool invert) {
    /// invert = true tương ứng với biến đổi ngược
    int n = a.size();
    if (n == 1) return;
    vector<cd> a0, a1;
    for (int i = 0; i < n / 2; i++) {
        a0.push_back(a[2 * i]);
        a1.push_back(a[2 * i + 1]);
    }
    fft(a0, invert); fft(a1, invert);
    cd w = 1, wn = polar(1.0L, acos(-1.0L) / n * (invert ? -2 : 2));
    /// polar(r, t) = r * exp(it) và acos(-1.0L) = pi
    /// thay wn = wn^-1 ở biến đổi ngược
    for (int i = 0; i < n / 2; i++) {
        a[i] = a0[i] + w * a1[i];
        a[i + n / 2] = a0[i] - w * a1[i];
        /// Ta sẽ chia 2 ở mỗi tầng đệ quy thay cho việc chia n ở cuối
        if (invert) {
            a[i] /= 2; a[i + n / 2] /= 2;
        }
        w *= wn;
    }
}
```

## Template 2 - Biến đổi ngược

```cpp
vector<int> conv(const vector<int> &a, const vector<int> &b) {
    if (a.empty() || b.empty()) return {};
    vector<cd> fa(a.begin(), a.end());
    vector<cd> fb(b.begin(), b.end());
    int n = 1;
    while (n < int(a.size() + b.size()) - 1) n <<= 1;
    fa.resize(n); fb.resize(n);
    fft(fa, false); fft(fb, false);
    for (int i = 0; i < n; i++)
        fa[i] *= fb[i];
    fft(fa, true);
    vector<int> res(n);
    for (int i = 0; i < n; i++)
        res[i] = int(real(fa[i]) + 0.5);
    return res;
}
```

## Template 3 - Cài đặt khử đệ quy

```cpp
void fft(vector<cd> &a, bool invert) {
    int n = a.size(), L = __builtin_ctz(n);
    vector<int> rev(n);
    for (int i = 0; i < n; i++) {
        rev[i] = (rev[i >> 1] | (i & 1) << L) >> 1;
        if (i < rev[i]) swap(a[i], a[rev[i]]);
    }
    for (int len = 2; len <= n; len <<= 1) {
        cd wlen = polar(1.0L, acos(-1.0L) / len * (invert ? -2 : 2));
        for (int i = 0; i < n; i += len) {
            cd w = 1;
            for (int j = 0; j < len / 2; j++) {
                cd u = a[i + j];
                cd v = a[i + j + len / 2] * w;
                a[i + j] = u + v;
                a[i + j + len / 2] = u - v;
                w *= wlen;
            }
        }
    }
    if (invert) {
        for (auto &x : a) x /= n;
    }
}
```

## Template 4 - Vấn đề về độ chính xác

```cpp
vector<cd> root(n);
root[1] = 1;
for (int k = 2; k < n; k *= 2) {
    cd z = polar(1.0l, acos(-1.0l) / k * (invert ? 1 : -1));
    for (int j = k / 2; j < k; j++) {
        root[2 * j] = root[j];
        root[2 * j + 1] = root[j] * z;
    }
}
```

## Template 5 - Vấn đề về độ chính xác

```cpp
for (int k = 1; k < n; k *= 2)
    for (int i = 0; i < n; i += 2 * k)
        for (int j = 0; j < k; j++) {
            cd z = root[j + k] * a[i + j + k];
            a[i + j + k] = a[i + j] - z;
            a[i + j] += z;
        }
```

## Template 6 - FFT hai dãy cùng một lúc

```cpp
vector<int> conv(const vector<int> &a, const vector<int> &b) {
    if (a.empty() || b.empty()) return {};
    int n = 1;
    while (n < int(a.size() + b.size()) - 1) n <<= 1;
    vector<cd> in(n), out(n);
    for (int i = 0; i < int(a.size()); i++)
        in[i].real(a[i]);
    for (int i = 0; i < int(b.size()); i++)
        in[i].image(b[i]);
    fft(in, false);
    for (int i = 0; i < n; i++)
        in[i] *= in[i];
    for (int i = 0; i < n; i++) {
        /// (n - i) mod n
        int j = -i & (n - 1);
        out[i] = in[i] - conj(in[j]);
    }
    fft(out, true)
    vector<int> res(n);
    /// ở trên ta không chia cho 4i nên kết quả sẽ nằm trong phần ảo
    for (int i = 0; i < n; i++)
        res[i] = int(imag(out[i]) / 4 + 0.5);
    return res;
}
```

## Template 7 - 3. Thuật toán NTT

```cpp
const int mod = 998244353;
const int root = 15311432;
const int root_1 = 469870224;
const int root_pw = 1 << 23;

void fft(vector<int> & a, bool invert) {
    int n = a.size(), L = __builtin_ctz(n);
    
    vector<int> rev(n);
    for (int i = 0; i < n; i++) {
        rev[i] = (rev[i >> 1] | (i & 1) << L) >> 1;
        if (i < rev[i]) swap(a[i], a[rev[i]]);
    }

    for (int len = 2; len <= n; len <<= 1) {
        int wlen = invert ? root_1 : root;
        for (int i = len; i < root_pw; i <<= 1)
            wlen = (int)(1LL * wlen * wlen % mod);

        for (int i = 0; i < n; i += len) {
            int w = 1;
            for (int j = 0; j < len / 2; j++) {
                int u = a[i + j];
                int v = 1ll * a[i + j + len / 2] * w % mod;
                a[i + j] = u + v < mod ? u + v : u + v - mod;
                a[i + j + len / 2] = u - v >= 0 ? u - v : u - v + mod;
                w = 1ll * w * wlen % mod;
            }
        }
    }

    if (invert) {
        int n_1 = inverse(n, mod);
        for (int & x : a)
            x = 1ll * x * n_1 % mod;
    }
}
```

## Template 8 - Chia nhỏ đa thức

```cpp
using ll = long long;

vector<int> convMod(const vector<int> &a, const vector<int> &b, int M) {
    if (a.empty() || b.empty()) return {};
    vector<int> res(a.size() + b.size() - 1);
    int B = 32 - __builtin_clz(res.size());
    int n = 1 << B, cut = sqrt(M);
    
    vector<cd> L(n), R(n), outs(n), outl(n);
    
    for (int i = 0; i < int(a.size()); i++)
        L[i] = cd(a[i] / cut, a[i] % cut);
    for (int i = 0; i < int(b.size()); i++)
        R[i] = cd(b[i] / cut, b[i] % cut);
    fft(L, false); fft(R, false);

    for (int i = 0; i < n; i++) {
        /// j = (n - i) % n
        int j = -i & (n - 1);
        outl[i] = (L[i] + conj(L[j])) * R[i] / 2.0l;
        outs[i] = (L[i] - conj(L[j])) * R[i] / 2il;
    }
    fft(outl, true), fft(outs, true);

    for (int i = 0; i < int(res.size()); i++) {
        ll av = ll(real(outl[i]) + 0.5);
        ll cv = ll(imag(outs[i]) + 0.5);
        ll bv = ll(imag(outl[i]) + 0.5) + ll(real(outs[i]) + 0.5);
        res[i] = ((av % M * cut + bv) % M * cut + cv) % M;
    }
    return res;
}
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/algo/trick/FFT>)
- [Mở bản Markdown offline](<../../Đại số - Giải tích/Nhân nhanh đa thức - FFT.md>)

Các tên bài toán hoặc bộ bài tập được nhắc trong nội dung:

- `Codeforces - Nikita and Order Statistics`
- `AtCoder - Product Modulo`
- `Codeforces - Rusty String`

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
