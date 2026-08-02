---
title: "Trò chơi Nim & Định lý Sprague-Grundy"
category: "Lý thuyết trò chơi"
source: "https://wiki.vnoi.info/algo/math/game-theory.md"
source_markdown: ../../Lý thuyết trò chơi/Trò chơi Nim & Định lý Sprague-Grundy.md
code_blocks: 7
---

# Trò chơi Nim & Định lý Sprague-Grundy

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Ví dụ cài đặt thuật toán cho trò chơi bốc sỏi

```c++
#include<bits/stdc++.h>

using namespace std;

const int MAX_N = 100000; // số trạng thái tối đa
int dp[MAX_N];
```

## Template 2 - Ví dụ cài đặt thuật toán cho trò chơi bốc sỏi

```c++
bool isInP(int u) {
    if (dp[u] != -1) // nếu u đã được tính trước đó thì
        return dp[u];

    if (u == 0) { // u = 0 là trạng thái kết thúc nên thuộc P
        dp[u] = 1;
        return 1;
    }

    // Từ u chỉ có thể đi tới các v hợp lệ
    for (int v = u - 1; v >= max(u - 3, 0); v--)
        if (isInP(v)) {
            dp[u] = 0;
            return false;
        }

    // u không đi được trạng thái nào thuộc P
    dp[u] = 1;
    return true;
}
```

## Template 3 - Ví dụ cài đặt thuật toán cho trò chơi bốc sỏi

```c++
int main() {
    int n;

    cin >> n;

    fill(dp, dp + n + 1, -1);
    if (!isInP(n)) cout << "A win";
    else cout << "B win";

    return 0;
}
```

## Template 4 - Cài đặt

```c++
bool isInP(vector<int> v) {
    int g = 0;
    for (auto p: v)
        g ^= p;
    return (g == 0);
}
```

## Template 5 - Ví dụ

```c++
// khai báo các thông tin của trò chơi
const int MAXN = 100;
int N;
int g[MAXN + 1][MAXN + 1];
int di[] = {-2, -2, -1, 1};
int dj[] = {1, -1, -2, -2};

// hàm tính mex của một vector U
int mex(vector<int>& U) {
    int res = 0;
    sort(U.begin(), U.end());
    for (int x: U)
        if (res == x)
            ++res;
    return res;
}

int calculateGValue(int i, int j) {
    if (g[i][j] != -1)
        return g[i][j];

    int res = 0;
    vector<int> U;
    // lấy giá trị SP của các trạng thái mà (i,j) có thể đi tới
    for (int k = 0; k < 4; ++k) {
        int x = i + di[k];
        int y = j + dj[k];
        if (1 <= x && x <= N && 1 <= y && y <= N)
            U.push_back(calculateGValue(x, y));
    }
    // tính mex và trả về giá trị
    res = mex(U);
    g[i][j] = res;
    return res;
}
```

## Template 6 - Ví dụ

```c++
struct Cell {
  int row, col;
};
```

## Template 7 - Ví dụ

```c++
bool isFirstWin(vector<Cell> Q) {
    int res = 0;
    for (Cell x: Q)
        res ^= g[x.row][x.col];
    return (res > 0);
}
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/algo/math/game-theory.md>)
- [Mở bản Markdown offline](<../../Lý thuyết trò chơi/Trò chơi Nim & Định lý Sprague-Grundy.md>)

Các tên bài toán hoặc bộ bài tập được nhắc trong nội dung:

- `VNOI Parigame`

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
