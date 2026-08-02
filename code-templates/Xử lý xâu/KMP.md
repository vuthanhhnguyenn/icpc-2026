---
title: "KMP"
category: "Xử lý xâu"
source: "https://wiki.vnoi.info/algo/string/kmp"
source_markdown: ../../Xử lý xâu/KMP.md
code_blocks: 8
---

# KMP

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Thuật toán ngây thơ

```cpp
vector<int> prefix_function(string s) {
    int n = (int)s.length();
    vector<int> pi(n, 0);
    for (int i = 0; i < n; i++)
        for (int k = 0; k <= i; k++)
            if (s.substr(0, k) == s.substr(i - k + 1, k))
                pi[i] = k;
    return pi;
}
```

## Template 2 - Phép tối ưu đầu tiên

```cpp
vector<int> prefix_function(string s) {
    int n = (int)s.length();
    vector<int> pi(n, 0);
    for (int i = 1; i < n; i++)
        int k = pi[i - 1] + 1;
        while (k && s.substr(0, k) != s.substr(i - k + 1, k))
            k--;
        pi[i] = k;
    return pi;
}
```

## Template 3 - Cài đặt

```cpp
vector<int> prefix_function(string s) {
    int n = (int)s.length();
    vector<int> pi(n);
    for (int i = 1; i < n; i++) {
        int j = pi[i - 1];
        while (j > 0 && s[i] != s[j])
            j = pi[j - 1];
        if (s[i] == s[j])
            j++;
        pi[i] = j;
    }
    return pi;
}
```

## Template 4 - Thuật toán Knuth-Morris-Pratt (KMP)

```cpp
vector<int> pi = prefix_function(s);
int ans = 0; // Số lần s xuất hiện trong t
int j = 0; // Hàm tiền tố ở vị trí đang xét của xâu t

for (int i = 0; i < m; i++) {
    while (j > 0 && t[i] != s[j])
        j = pi[j - 1];
    if (t[i] == s[j])
        j++;
    if (j == n)
        ans++;
}
```

## Template 5 - Đếm số lần xuất hiện của từng tiền tố

```cpp
vector<int> ans(n, 0);
for (int i = 0; i < n; i++) {
    for (int j = i; pi[j]; j = pi[j] - 1) {
        ans[j]++;
        if (!pi[j]) {
            break;
        }
    }
}
```

## Template 6 - Đếm số lần xuất hiện của từng tiền tố

```cpp
vector<int> ans(n, 1);
for (int i = n - 1; i > 0; i--)
    if (pi[i])
        ans[pi[i] - 1] += ans[i];
```

## Template 7 - Tạo automaton từ hàm tiền tố

```cpp
void compute_automaton(string s, vector<vector<int> >& aut) {
    s += '#';
    int n = s.size();
    vector<int> pi = prefix_function(s);
    aut.assign(n, vector<int>(26));
    for (int i = 0; i < n; i++) {
        for (int c = 0; c < 26; c++) {
            int j = i;
            while (j > 0 && 'a' + c != s[j])
                j = pi[j - 1];
            if ('a' + c == s[j])
                j++;
            aut[i][c] = j;
        }
    }
}
```

## Template 8 - Tạo automaton từ hàm tiền tố

```cpp
void compute_automaton(string s, vector<vector<int> >& aut) {
    s += '#';
    int n = s.size();
    vector<int> pi = prefix_function(s);
    aut.assign(n, vector<int>(26));
    for (int i = 0; i < n; i++) {
        for (int c = 0; c < 26; c++) {
            if (i > 0 && 'a' + c != s[i])
                aut[i][c] = aut[pi[i - 1]][c];
            else
                aut[i][c] = i + ('a' + c == s[i]);
        }
    }
}
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/algo/string/kmp>)
- [Mở bản Markdown offline](<../../Xử lý xâu/KMP.md>)

Các tên bài toán hoặc bộ bài tập được nhắc trong nội dung:

- `Test code KMP: VNOJ - SUBSTR`
- `Codeforces - Anthem of Berland`
- `Codeforces - MUH and Cube Walls`
- `Codeforces - Prefixes and Suffixes`
- `Codeforces - Password`
- `Codeforces - Lucky Common Subsequence`
- `AtCoder Beginner Contest 257 - Prefix Concatenation`

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
