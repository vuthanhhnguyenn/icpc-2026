---
title: "Nghịch đảo modulo"
category: "Số học"
difficulty: "⭐⭐"
source: "https://wiki.vnoi.info/algo/math/modular-inverse"
---

# Nghịch đảo modulo

* Tác giả: Võ Đức Đoàn - THPT Chuyên Nguyễn Tất Thành, Kon Tum
* Reviewer:
o Nguyễn Đức Kiên - Trường Đại học Công nghệ, ĐHQGHN
o Nguyễn Minh Hiển - Trường Đại học Công nghệ, ĐHQGHN
## Kiến thức cần biết
* Modulo_cơ_bản
* Thuật_toán_Euclid_mở_rộng
## Nghịch đảo modulo
Giả sử ta có $a, m$ là hai số nguyên tố cùng nhau ($\gcd(a, m) = 1$). Khi này,
tồn tại một số nguyên $x$ thoả mãn:
$$ ax \equiv 1 \pmod {m} $$
Số nguyên $x$ được gọi là nghịch đảo modulo (modular multiplicative inverse)
của $a$, kí hiệu là $a^{-1}$ hay $\frac{1}{a}$.
Với nghịch đảo modulo, ta có thể tính được giá trị của biểu thức $\frac{a}{b}
\bmod{m}$.
Ghi chú: bài viết giả sử $a < m$. Nếu $a \ge m$, ta có thể gán lại giá trị
của $a$ thành $a \bmod{m}$ và giá trị của $a^{-1}$ vẫn không đổi.
Ta có một số phương pháp để tính nghịch đảo modulo:
### Sử dụng định lí Euler
Đây là một trong những phương pháp đơn giản nhất để tính nghịch đảo modulo.
Theo định_lí_Euler, ta có:
$$ a^{\phi(p)} \equiv 1 \pmod {p} $$
Với $\phi(p)$ là phi_hàm_Euler của $p$. Từ đây, ta suy ra:
$$ a \times a^{\phi(p) - 1} \equiv 1 \pmod {p} $$
Vậy, nghịch đảo modulo sẽ bằng $a^{-1} = a^{\phi(p) - 1} \bmod{p}$.
Nếu $p$ là số nguyên tố, ta có thể áp dụng định_lí_Fermat_nhỏ, từ đó tính được
$a^{-1} = a^{p - 2} \bmod{p}$.


```cpp
int modInv(int a, int m){ // giả sử a, m nguyên tố cùng nhau
    int p = phi(m); // hàm `phi(n)` tính phi hàm Euler của n
    int x = Pow(a, p - 1, m); // hàm `Pow(a, b, c)` tính a^b mod c
    return x;
}
```


Việc tính phi hàm Euler với độ phức tạp $O(\sqrt{m})$, cộng thêm với việc tính
luỹ thừa với độ phức tạp $O(\log{p})$, làm độ phức tạp của thuật toán bằng $O
(\sqrt{m} + \log{p})$. Nếu $m$ là số nguyên tố thì việc tính phi hàm Euler sẽ
nhanh hơn (phi hàm Euler của một số nguyên số $p$ là $p - 1$), và độ phức tạp
của thuật toán sẽ bằng $O(\log{m})$.
### Sử dụng thuật toán Euclid mở rộng
Nhìn lại biểu thức tìm nghịch đảo modulo, ta thấy các giá trị của đồng dư thức
$ax \equiv 1 \pmod {m}$ có thể được viết thành đẳng thức $ax = 1 + m(-y)$ với
$y$ là một số nguyên bất kì. Ta viết lại đẳng thức này thành phương trình $ax +
my = 1$.
Phương trình $ax + my = 1$ là một phương trình Diophantine tuyến tính hai ẩn.
Phương trình chỉ có nghiệm khi hai số $a$ và $m$ nguyên tố cùng nhau. Điều kiện
này khớp với điều kiện để có nghịch đảo modulo.


```cpp
int modInv(int a, int m){
    int x, y;
    d = extEuclid(a, m, x, y); // hàm euclid mở rộng ở bài Thuật toán Euclid
    if (d != 1) return -1; // không tồn tại nghịch đảo modulo
    x = (x % m + m) % m; 
    return x; // nghịch đảo modulo
}
```


Độ phức tạp của thuật toán bằng $O(\log{a})$.
## Tính nhanh nghịch đảo modulo trong đoạn $[1; m - 1]$
Giả sử $m$ là số nguyên tố. Khi này, ta có thể tìm được nghịch đảo modulo của
các số $a$ trong khoảng từ $[1; m - 1]$ bằng công thức
$$ a^{-1} = -kr^{-1} \bmod {m} $$
Với $a$ là số cần tìm nghịch đảo modulo, $k, r$ là các số có giá trị sao cho
$ka + r = m$ ($k = \left \lfloor \frac{m}{a} \right \rfloor,\ r = m \bmod
{a}$).
Chứng minh
Với $m = ka + r (k = \left \lfloor \frac{m}{a} \right \rfloor,\ r = m \bmod
{a})$, ta có:
$$ \begin{align*} & & m & \equiv 0 & \pmod{m} \\ & \iff
& ka + r & \equiv 0 & \pmod{m} \\ & \iff & -ka & \equiv
r & \pmod{m} \\ & \iff & -kr^{-1} & \equiv a^{-1} & \pmod
{m} \\ \end{align*} $$
Nguyên nhân $m$ phải là số nguyên tố là bởi như đã nói ở trên: để tìm nghịch
đảo modulo của $a$ với modulo $m$ thì $a, m$ phải nguyên tố cùng nhau. Mặc dù
ta có thể đảm bảo $a$ với $m$ nguyên tố cùng nhau, nhưng chưa chắc ta có thể
đảm bảo $r$ và $m$ cũng nguyên tố cùng nhau.
Khi duyệt từ $[1; m - 1]$, các giá trị $r^{-1}$ đã được tính trước do $r \lt
a$.


```cpp
int inv[N];

void findInv(int m){
    inv[1] = 1;
    for(int i = 2; i < m; ++i){
        inv[i] = m - 1ll * (m / i) * inv[m % i] % m;
    }
}
```


Độ phức tạp của thuật toán này bằng $O(m)$.
## Tính nhanh nghịch đảo modulo của một mảng
Để tính nghịch đảo modulo của một mảng, ta có thể tính bằng cách tìm nghịch đảo
modulo của từng phần tử một (độ phức tạp $O(n \log{m})$) hoặc tính nhanh nghịch
đảo modulo trong đoạn $[1; m - 1]$ rồi tìm phần tử tương ứng (độ phức tạp $O
(m)$). Thay vì thế, ta chỉ cần thực hiện một lần tính nghịch đảo modulo của
tích tất cả các phần tử. Khi tìm nghịch đảo của một phần tử, ta chỉ cần nhân nó
với các phần tử còn lại trong mảng.
$$ \begin{align*} \frac{1}{x_i} &= \frac{x_1x_2\dots x_{i - 1} \times 1
\times x_{i + 1}\dots x_{n - 1}x_n}{x_1x_2\dots x_{n - 1}x_n} \\ &=
(x_1x_2\dots x_{i - 1}x_{i + 1}\dots x_{n - 1}x_n) \times (x_1x_2\dots x_{n -
1}x_n)^{-1} \end{align*} $$


```cpp
vector<int> arrInv (vector<int> &arr, int m){
    int n = arr.size();
    int v = 1; 
    vector<int> inv(n, 0);
    for(int i = 0; i < n; ++i){
        inv[i] = v;
        v = (1ll * v * arr[i]) % m;
    }
    v = modInv(v, m);
    for(int i = n - 1; i >= 0; --i){
        inv[i] = (1ll * inv[i] * v) % m;
        v = (1ll * v * arr[i]) % m;
    }
    return inv;
}
```


Độ phức tạp của thuật toán bằng $O(n + \log{m})$ với $n$ là kích thước mảng.
Ta cũng có thể làm điều tương tự để tính nghịch đảo modulo của $n$ giai thừa
đầu tiên: $a!^{-1} = (a + 1)!^{-1} \times a$.


```cpp
vector<int> facInv (int n, int m){
    int v = 1; 
    for(int x = 2; x <= n; ++x){
        v = (1ll * v * x) % m;
    }
    vector<int> inv(n + 1, 1);
    inv[n] = modInv(v, m);
    for(int i = n; i >= 1; --i){
        inv[i - 1] = (1ll * inv[i] * i) % m;
    }
    return inv;
}
```


Độ phức tạp của thuật toán này cũng bằng $O(n + \log{m})$.
## Luyện tập
* Tổ_hợp_chập_K_của_N (giải bài toán bằng cách sử dụng công thức $C_n^k =
\frac{n!}{k!(n - k)!}$)
* Modular_Arithmetic
* Tính_toán
