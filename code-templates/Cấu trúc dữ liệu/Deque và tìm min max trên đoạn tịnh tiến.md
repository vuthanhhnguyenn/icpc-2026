---
title: "Deque và tìm min max trên đoạn tịnh tiến"
category: "Cấu trúc dữ liệu"
source: "https://wiki.vnoi.info/algo/data-structures/deque-min-max"
source_markdown: ../../Cấu trúc dữ liệu/Deque và tìm min max trên đoạn tịnh tiến.md
code_blocks: 9
---

# Deque và tìm min max trên đoạn tịnh tiến

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Phân tích

```cpp
const int MAXN = 1e5 + 105;
const int  INF = 1e9 + 7;
for (int i = K; i <= N; ++i) {
    int minRange = +INF;
    for (int j = i; j >= i - K + 1; --j)
        minRange = min(minRange, A[j]);
    cout << minRange << '\n';
}
```

## Template 2 - Cài đặt

```cpp
deque <int> dq;

/* Làm rỗng deque */
while (dq.size()) dq.pop_front();

/* Duyệt lần lượt các phần tử từ 1 đến N */
for (int i = 1; i <= N; ++i) {
    /* Loại bỏ các phần tử có giá trị lớn hơn hoặc bằng A[i] */
    while (dq.size() && A[dq.back()] >= A[i]) dq.pop_back();

    /* Đẩy phần tử i vào queue */
    dq.push_back(i);

    /* Nếu phần tử đầu tiên trong deque nằm ngoài khoảng tính
       thì ta sẽ loại bỏ ra khỏi deque */
    if (dq.front() + k <= i) dq.pop_front();

    /* minRange[i] là giá trị nhỏ nhất trong đoạn [i – k + 1 … i] */
    if (i >= k) minRange[i] = A[dq.front()];
}
```

## Template 3 - Phân tích

```cpp
dp[0] = 0;
for (int i = 1; i <= N + 1; ++i) dp[i] = +INF;
ans = 0;
for (int i = 1; i <= N; ++i) ans += A[i];
for (int i = 1; i <= N + 1; ++i)
    for (int j = max(0, i - K); j <= i - 1; ++j)
        dp[i] = min(dp[i], dp[j] + A[i]);
cout << ans - dp[N + 1] << '\n';
```

## Template 4 - Cài đặt

```cpp
int ans = 0;
dq.push_back(0);
for (int i = 1; i <= N + 1; ++i) {
    while (dq.size() && dq.front() < i - K) dq.pop_front();
    dp[i] = dp[dq.front()] + A[i];
    ans += A[i];
    while (dq.size() && dp[dq.back()] >= dp[i]) dq.pop_back();
    dq.push_back(i);
}
cout << ans - dp[N + 1] << '\n';
```

## Template 5 - Cài đặt

```cpp
/* L[k]: Xa nhất về bên trái nhận H[k] là max */
dq.clear();
for (int k = 1; k <= N; ++k) {
    while (dq.size() && H[dq.front()] <= H[k]) dq.pop_front();
    if (dq.size()) L[k] = dq.front() + 1;
    else L[k] = k;
    dq.push_front(k);
}
```

## Template 6 - Cài đặt

```cpp
/* R[k]: Xa nhất về bên phải nhận H[k] là max */
dq.clear();
for (int k = N; k >= 1; --k) {
    while (dq.size() && H[dq.front()] <= H[k]) dq.pop_front();
    if (dq.size()) R[k] = dq.front() - 1;
    else R[k] = k;
    dq.push_front(k);
}
```

## Template 7 - Cài đặt

```cpp
/* l[k]: Xa nhất về bên trái nhận H[k] là min*/
dq.clear();
for (int k = 1; k <= N; ++k) {
    while (dq.size() && H[dq.front()] >= H[k]) dq.pop_front();
    if (dq.size()) l[k] = dq.front() + 1;
    else l[k] = k;
    dq.push_front(k);
}
```

## Template 8 - Cài đặt

```cpp
    /* r[k]: Xa nhất về bên phải nhận H[k] là min */
    dq.clear();
    for (int k = N; k >= 1; --k) {
        while (dq.size() && H[dq.front()] >= H[k]) dq.pop_front();
        if (dq.size()) r[k] = dq.front() - 1;
        else r[k] = k;
        dq.push_front(k);
    }
```

## Template 9 - Cài đặt

```cpp
for (int i = 1; i <= N; ++i) G[i].push_back(i + 1);
for (int k = 1; k <= N; ++k) {
    if (H[k] < min(H[L[k] - 1], H[R[k] + 1])) {
        G[L[k] - 1].push_back(R[k] + 1);
    }
}
for (int k = 1; k <= N; ++k) {
    if (max(H[l[k] - 1], H[r[k] + 1]) < H[k]) {
        G[l[k] - 1].push_back(r[k] + 1);
    }
}
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/algo/data-structures/deque-min-max>)
- [Mở bản Markdown offline](<../../Cấu trúc dữ liệu/Deque và tìm min max trên đoạn tịnh tiến.md>)

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
