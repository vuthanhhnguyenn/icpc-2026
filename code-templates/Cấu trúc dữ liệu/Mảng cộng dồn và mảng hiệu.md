---
title: "Mảng cộng dồn và mảng hiệu"
category: "Cấu trúc dữ liệu"
source: "https://wiki.vnoi.info/algo/data-structures/prefix-sum-and-difference-array.md"
source_markdown: ../../Cấu trúc dữ liệu/Mảng cộng dồn và mảng hiệu.md
code_blocks: 10
---

# Mảng cộng dồn và mảng hiệu

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Mảng cộng dồn

```c++
vector<int> buildPrefixSum(const vector<int>& a, int C = 0) {
    int n = (int)a.size();
    vector<int> prefixSum(n + 1);

    prefixSum[0] = C;

    for (int i = 0; i < n; i++)
        prefixSum[i + 1] = prefixSum[i] + a[i];

    return prefixSum;
}
```

## Template 2 - Mảng cộng dồn

```c++
partial_sum(first, last, result, binary_op)
```

## Template 3 - Mảng cộng dồn

```cpp
void printArray(const vector<int>& arr) {
  for (int v : arr) cout << v << " ";
  cout << endl;
}

vector<int> a = {3, -1, -4, 1, 5, 9, -2, -6};
int n = (int)a.size();

// Dựng thủ công
vector<int> prefOne = buildPrefixSum(a);
printArray(prefOne); // 0 3 2 -2 -1 4 13 11 5

// Dựng bằng partial_sum
vector<int> prefTwo(n);
partial_sum(a.begin(), a.end(), prefTwo.begin());
printArray(prefTwo); // 3 2 -2 -1 4 13 11 5
```

## Template 4 - Mảng hiệu

```cpp
vector<int> buildDifferenceArray(const vector<int>& a) {
    int n = (int)a.size();

    vector<int> differenceArray(n - 1);

    for (int i = 0; i < n - 1; i++)
        differenceArray[i] = a[i + 1] - a[i];

    return differenceArray;
}
```

## Template 5 - Mảng hiệu

```cpp
adjacent_difference(first, last, result, binary_op)
```

## Template 6 - Mảng hiệu

```cpp
// Dựng thủ công
vector<int> diffOne = buildDifferenceArray(a);
printArray(diffOne);
// -4 -3 5 4 4 -11 -4

// Dựng bằng partial_sum
vector<int> diffTwo(n);
adjacent_difference(a.begin(), a.end(), diffTwo.begin());
printArray(diffTwo);
// 3 -4 -3 5 4 4 -11 -4
```

## Template 7 - Bài toán minh họa

```cpp
#include <bits/stdc++.h>

using namespace std;

const int MAXN = 200003;
const long long INF = 1e18;

int n, a[MAXN];
long long prefSum[MAXN], prefMin[MAXN], ans = -INF;

int main() {
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> a[i];
    prefSum[0] = prefMin[0] = 0;
    for (int i = 1; i <= n; i++)
      prefSum[i] = prefSum[i - 1] + a[i], prefMin[i] = min(prefMin[i - 1], prefSum[i]);
    for (int i = 1; i <= n; i++)
        ans = max(ans, prefSum[i] - prefMin[i - 1]);
    cout << ans;
}
```

## Template 8 - Bài toán minh họa

```cpp
#include <bits/stdc++.h>

using namespace std;

const int MAXN = 200003;

int n, k, q, d[MAXN], a[MAXN], s[MAXN];

void update(int l, int r) {
    ++d[l], --d[r + 1];
}

void buildPrefixSum() {
    a[0] = s[0] = 0;
    for (int i = 1; i < MAXN; i++) {
        a[i] = a[i - 1] + d[i];
        s[i] = s[i - 1] + (a[i] >= k);
    }
}

int query(int a, int b) {
    return s[b] - s[a - 1];
}

int main() {
    cin >> n >> k >> q;
    for (int i = 0; i < n; i++) {
        int l, r; cin >> l >> r;
        update(l, r);
    }
    buildPrefixSum();
    for (int i = 0; i < q; i++) {
        int a, b; cin >> a >> b;
        cout << query(a, b) << endl;
    }
}
```

## Template 9 - Mảng cộng dồn hai chiều

```cpp
vector< vector<int> > build2DPrefixSum(const vector< vector<int> >& a) {
    int m = (int)a.size(), n = (int)a[0].size();

    vector< vector<int> > prefixSum(m + 1, vector<int> (n + 1, 0));

    for (int i = 1; i <= m; i++)
        for (int j = 1; j <= n; j++)
            prefixSum[i][j] = prefixSum[i - 1][j] + prefixSum[i][j - 1] - prefixSum[i - 1][j - 1] + a[i - 1][j - 1]; // ta truy cập a(i - 1, j - 1) do mảng A là 0-indexed
    return prefixSum;
}
```

## Template 10 - Mảng hiệu hai chiều

```cpp
vector< vector<int> > build2DDifferenceArray(const vector< vector<int> >& a) {
    int m = (int)a.size(), n = (int)a[0].size();
    vector< vector<int> > differenceArray(m, vector<int>(n, 0));

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            differenceArray[i][j] = a[i][j];
            if (i > 0) differenceArray[i][j] -= a[i - 1][j];
            if (j > 0) differenceArray[i][j] -= a[i][j - 1];
            if (i > 0 && j > 0) differenceArray[i][j] += a[i - 1][j - 1];
        }
    }

    return differenceArray;
}
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/algo/data-structures/prefix-sum-and-difference-array.md>)
- [Mở bản Markdown offline](<../../Cấu trúc dữ liệu/Mảng cộng dồn và mảng hiệu.md>)

Các tên bài toán hoặc bộ bài tập được nhắc trong nội dung:

- `Trong đa số trường hợp, mảng cộng dồn thường được sử dụng nếu bài toán yêu cầu`
- `Nguồn: CSES - Maximum Subarray Sum`
- `khoảng $[l, r)$ đạt cực đại. Ta viết lại bài toán theo công thức sau:`
- `án của bài toán là $\displaystyle \max {r} ans r$ với $1 \le r \le n$.`
- `Bên cạnh cách giải đã đề cập, bài toán này cũng có thể giải bằng phương pháp`
- `Nguồn: Codeforces - Karen and Coffee`

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
