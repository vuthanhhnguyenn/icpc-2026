---
title: "Quy hoạch động cái túi (DP Knapsack), phần 2"
category: "Quy hoạch động"
source: "https://wiki.vnoi.info/algo/dp/dp-knapsack-2"
source_markdown: ../../Quy hoạch động/Quy hoạch động cái túi (DP Knapsack), phần 2.md
code_blocks: 6
---

# Quy hoạch động cái túi (DP Knapsack), phần 2

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Độ phức tạp

```cpp
const int MOD = 1e9 + 7;

int add (int a, int b) {
    return a + b - (a + b < MOD ? 0 : MOD);
}

bool validState (int sigma, int len) {
    return 1LL * len * len <= 2 * sigma;
}
```

## Template 2 - Độ phức tạp

```cpp
int C; cin >> C;
vector<vector<int>> dp(C + 1);

dp[1] = {0, 1};
for (int sigma = 2; sigma <= C; sigma++) {
    dp[sigma].push_back(0); // phần tử đệm
    for (int len = 1; validState(sigma, len); len++) {
        int cur = 0;
        if (validState(sigma - len, len))
            cur = add(cur, dp[sigma - len][len]);
        if (validState(sigma - len, len - 1))
            cur = add(cur, dp[sigma - len][len - 1]);
        dp[sigma].push_back(cur);
    }
}

int ans = 0;
for (int len = 1; validState(C, len); len++) ans = add(ans, dp[C][len]);
cout << ans;
```

## Template 3 - Ý tưởng

```cpp
int sub (int a, int b) {
        return a - b + (a - b >= 0 ? 0 : MOD);
}
```

## Template 4 - Ý tưởng

```cpp
int C, n; cin >> C >> n;
vector<vector<int>> dp(C + 1);

dp[0] = {1}, dp[1] = {0, 1};
for (int sigma = 2; sigma <= C; sigma++) {
    dp[sigma].push_back(0); // phần tử đệm
    for (int len = 1; validState(sigma, len); len++) {
        int cur = 0;
        if (validState(sigma - len, len))
            cur = add(cur, dp[sigma - len][len]);
        if (validState(sigma - len, len - 1))
            cur = add(cur, dp[sigma - len][len - 1]);
        if (sigma > n && validState(sigma - n - 1, len - 1))
            cur = sub(cur, dp[sigma - n - 1][len - 1]);
        dp[sigma].push_back(cur);
    }
}

int ans = 0;
for (int len = 1; validState(C, len); len++) ans = add(ans, dp[C][len]);
cout << ans;
```

## Template 5 - Quy hoạch động $\mathcal{O}(n^2W)$

```cpp
/// tìm điểm cắt
int breakPoint = 0, curSum = 0;
for (int i = 1; i <= n && curSum + w[i] <= C; i++)
    curSum += w[i], breakPoint = i;

/// chuẩn bị các tham số liên quan & trường hơp cơ sở
int W = *max_element(w + 1, w + 1 + n), offset = C - W;
exist[0][0][curSum - offset] = 1;

/// thực hiện QHĐ
for (int i = 0; i <= breakPoint; i++) {
    for (int j = 0; j <= n - breakPoint; j++) {
        for (int sigma = C - W; sigma <= C + W; sigma++) {
            int cur = sigma - offset;
            if (!exist[i][j][cur]) continue;
            if (i < breakPoint) {
                exist[i + 1][j][cur] = 1;
                if (sigma > C) exist[i + 1][j][cur - w[i + 1]] = 1;
            }
            if (j < n - breakPoint) {
                exist[i][j + 1][cur] = 1;
                if (sigma <= C) exist[i][j + 1][cur + w[breakPoint + j + 1]] = 1;
            }
        }
    }
}
cout << exist[breakPoint][n - breakPoint][C - offset];
```

## Template 6 - Cài đặt

```cpp
// tìm điểm cắt
int breakPoint = 0, curSum = 0;
for (int i = 1; i <= n && curSum + w[i] <= C; i++)
    curSum += w[i], breakPoint = i;

// chuẩn bị các tham số liên quan & trường hơp cơ sở
int W = *max_element(w + 1, w + 1 + n), offset = C - W;
for (int i = 0; i <= n; i++)
    fill(change[i], change[i] + 2 * W + 1, INT_MAX);
change[0][curSum - offset] = 0;

// thực hiện QHĐ
for (int i = 0; i <= breakPoint; i++) {
    for (int sigma = C - W; sigma <= C + W; sigma++) {
        int cur = sigma - offset, delta = change[i][cur];
        if (delta == INT_MAX) continue;

        if (i < breakPoint) // bước 1
            change[i + 1][cur] = min(change[i + 1][cur], delta);
        if (sigma > C && i < breakPoint) // bước 2
            change[i + 1][cur - w[i + 1]] = min(change[i + 1][cur - w[i + 1]], delta);
        if (sigma <= C) { // bước 3
            int dlt = min(n - breakPoint, (i ? change[i - 1][cur] : INT_MAX));
            for (int j = delta + 1; j <= dlt; j++)
                change[i][cur + w[breakPoint + j]] = min(change[i][cur + w[breakPoint + j]], j);
        }
    }
}
cout << (change[breakPoint][C - offset] < INT_MAX);
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/algo/dp/dp-knapsack-2>)
- [Mở bản Markdown offline](<../../Quy hoạch động/Quy hoạch động cái túi (DP Knapsack), phần 2.md>)

Các tên bài toán hoặc bộ bài tập được nhắc trong nội dung:

- `Khi xử lý bài toán kiểm tra sự tồn tại của một tập con có tổng $C$ trên tập số`
- `$\mathcal{O}(1)$. Do đó, trong phần này, ta chỉ tập trung vào bài toán đếm số`
- `của Pisinger chỉ phát huy hiệu quả với bài toán Subset Sum.`

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
