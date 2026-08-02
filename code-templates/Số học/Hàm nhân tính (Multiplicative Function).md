---
title: "Hàm nhân tính (Multiplicative Function)"
category: "Số học"
source: "https://wiki.vnoi.info/algo/math/multiplicative-function"
source_markdown: ../../Số học/Hàm nhân tính (Multiplicative Function).md
code_blocks: 2
---

# Hàm nhân tính (Multiplicative Function)

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - 2.2. Bước 3

```cpp
const int MN = 1e6 + 11;

int sieve[MN];         // Sàng số nguyên tố. Sau khi sàng:
                       // - sieve[i] = 0 nếu i là số nguyên tố
                       // - ngược lại sieve[i] = một ước bất kỳ của i.
pair<int,int> pk[MN];  // Nếu i có dạng p^k, pk[i] = {p, k}.
                       // Ngược lại, pk[i] = {-1, 0}
int ndiv[MN];          // ndiv[i] = Số ước của i.

int main() {
    // Sàng số nguyên tố
    for (int i = 2; i <= 1000; i++)  // số không nguyên tố có 1 ước <= 10^3.
        if (!sieve[i]) {
            for (int j = i*i; j <= 1000000; j += i)
                sieve[j] = i;
        }

    ndiv[1] = 1;

    for (int i = 2; i <= 1000000; i++) {
        if (!sieve[i]) {
            // i là số nguyên tố.
            pk[i] = make_pair(i, 1);
            ndiv[i] = 2;
        }
        else {
            int p = sieve[i];  // p là ước bất kỳ của i.

            if (pk[i/p].first == p) {  // i = p^k
                pk[i] = make_pair(p, pk[i/p].second + 1);
                ndiv[i] = pk[i].second + 1;  // ndiv[p^k] = k+1.
            }
            else {
                pk[i] = make_pair(-1, 0);
                // Phân tích i = u*v, với gcd(u, v) = 1.
                int u = i, v = 1;
                while (u % p == 0) {
                    u /= p;
                    v = v * p;
                }
                ndiv[i] = ndiv[u] * ndiv[v];
            }
        }
    }
}
```

## Template 2 - 3. Ứng dụng 2

```cpp
int n;
int res = 1;  // kết quả
for (int i = 2; i*i <= n; i++) {
  if (n % i == 0) {
    // i là ước nguyên tố của n
    // (nếu i không nguyên tố, và có ước p, thì ở bước trước đó,
    // ta đã chia n cho p đến khi n không chia hết cho p).
    int u = 1, k = 0;
    // u = i^k là luỹ thừa lớn nhất của i mà là ước của n.
    while (n % i == 0) {
      n /= i;
      u = u * i;
      k += 1;
    }
    res = res * (k + 1);
  }
}

if (n > 1) {  // giá trị hiện tại của n là số nguyên tố
  res = res * 2;
}
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/algo/math/multiplicative-function>)
- [Mở bản Markdown offline](<../../Số học/Hàm nhân tính (Multiplicative Function).md>)

Các tên bài toán hoặc bộ bài tập được nhắc trong nội dung:

- `Giờ ta xét bài toán sau:`
- `Ta xét bài toán sau:`
- `Chú ý ở bài toán trước ta cần tính nhiều giá trị của $f(N)$ với $N$ nhỏ, còn`

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
