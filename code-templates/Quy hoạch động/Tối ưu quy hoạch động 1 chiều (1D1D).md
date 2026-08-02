---
title: "Tối ưu quy hoạch động 1 chiều (1D1D)"
category: "Quy hoạch động"
source: "https://wiki.vnoi.info/vnoi-magazine/2023/1d1d-dp-optimization"
source_markdown: ../../Quy hoạch động/Tối ưu quy hoạch động 1 chiều (1D1D).md
code_blocks: 4
---

# Tối ưu quy hoạch động 1 chiều (1D1D)

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Ý tưởng "ngây thơ"

```cpp
const int N = 1e5 + 3;
int n, h[N];
long long f[N];

long long w(int j, int i) {
  // một hàm cost bất kì thỏa mãn
  // bất đẳng thức tứ giác
}

void solve() {
  for (int i = 1; i <= n; ++i) {
    // cập nhật f[i]
    f[i] = f[h[i]] + w(h[i], i);

    for (int j = i + 1; j <= n; ++j) {
      // cập nhật lại h[i + 1..n]
      if (
        f[i] + w(i, j) < f[h[j]] + w(h[j], j)
      ) {
        h[j] = i;
      }
    }
  }
}
```

## Template 2 - Cài đặt mẫu

```cpp
struct item {
  int l, r, p;
};

const int N = 1e5 + 3;
int n;
long long f[N];

long long w(int j, int i) {
  // một hàm cost bất kì thỏa mãn
  // bất đẳng thức tứ giác
}

void solve() {
  deque<item> dq;
  dq.push_back({1, n, 0});
  for (int i = 1; i <= n; ++i) {
    f[i]=f[dq.front().p]+w(dq.front().p,i);
    // deque chỉ lưu giá trị từ h[i + 1]
    // tới h[n]
    ++dq.front().l;

    // nếu l > r, ta loại đoạn này khỏi deque
    if (dq.front().l > dq.front().r) {
      dq.pop_front();
    }

    while (!dq.empty()) {
      auto [l, r, p] = dq.back();
      if (f[i] + w(i, l) < f[p] + w(p, l)) {
        dq.pop_back();
        // p không còn là giá trị của
        // h[l], h[l + 1], ..., h[r]
        // lúc này, h[l]=h[l+1]=...=h[r]=i.
      }
      else break;
    }

    if (dq.empty()) {
      dq.push_back({i + 1, n, i});
      // h[i+1]=h[i+2]=...=h[n]=i
    }
    else {
      // tìm nhị phân vị trí pos nhỏ nhất
      // thỏa mãn h[pos] = i
      auto& [l, r, p] = dq.back();
      int low = l, high = r;
      int pos = r + 1, mid;
      while (low <= high) {
        mid = (low + high) / 2;
        if (f[i] + w(i, mid) < f[p] + w(p, mid)) {
          pos = mid, high = mid - 1;
        }
        else {
          low = mid + 1;
        }
      }

      // cập nhật đoạn (l,r,p) thành (l,pos-1,p)
      r = pos - 1;
      if (pos <= n) {
        dq.push_back({pos, n, i});
        // h[pos]=h[pos+1]=...=h[n]=i
      }
    }
  }
}
```

## Template 3 - Cài đặt mẫu

```cpp
#include <bits/stdc++.h>
using namespace std;

struct item {
  int l, r, p;
};

const int N = 1e5 + 3;
int n, a[N], b[N];
long long f[N];

long long w(int j, int i) {
  return 1LL * b[j] * a[i];
}

void solve() {
  deque<item> dq;
  dq.push_back({2, n, 1});
  for (int i = 2; i <= n; ++i) {
    f[i] = f[dq.front().p] + w(dq.front().p, i);
    ++dq.front().l;
    if (dq.front().l > dq.front().r) {
      dq.pop_front();
    }

    while (!dq.empty()) {
      auto [l, r, p] = dq.back();
      if (f[i] + w(i, l) < f[p] + w(p, l)) {
        dq.pop_back();
      }
      else break;
    }

    if (dq.empty()) {
      dq.push_back({i + 1, n, i});
    }
    else {
      auto& [l, r, p] = dq.back();
      int low = l, high = r, pos = r + 1, mid;
      while (low <= high) {
        mid = (low + high) / 2;
        if (f[i] + w(i, mid) < f[p] + w(p, mid)) {
          pos = mid, high = mid - 1;
        }
        else {
          low = mid + 1;
        }
      }

      r = pos - 1;
      if (pos <= n) {
        dq.push_back({pos, n, i});
      }
    }
  }
}

int main() {
  cin >> n;
  for (int i = 1; i <= n; ++i) {
    cin >> a[i];
  }
  for (int i = 1; i <= n; ++i) {
    cin >> b[i];
  }
  solve();
  cout << f[n];
}
```

## Template 4 - Cài đặt mẫu

```cpp
#include <bits/stdc++.h>
using namespace std;

struct item {
  int l, r, p;
};

const int N = 2e5 + 3;
int n, k, a[N];
long long p[N], f[N];

long long w(int l, int r) {
  int t = (r - l) / 2;
  return (p[r] - p[r - t]) - (p[l + t] - p[l]);
}

void solve() {
  deque<item> dq;
  dq.push_back({1, n, 0});
  for (int i = 1; i <= n; ++i) {
    f[i] = k + f[dq.front().p] + w(dq.front().p, i);
    ++dq.front().l;
    if (dq.front().l > dq.front().r) {
      dq.pop_front();
    }

    while (!dq.empty()) {
      auto [l, r, p] = dq.back();
      if (f[i] + w(i, l) < f[p] + w(p, l)) {
        dq.pop_back();
      }
      else break;
    }

    if (dq.empty()) {
      dq.push_back({i + 1, n, i});
    }
    else {
      auto& [l, r, p] = dq.back();
      int low = l, high = r, pos = r + 1, mid;
      while (low <= high) {
        mid = (low + high) / 2;
        if (f[i] + w(i, mid) < f[p] + w(p, mid)) {
          pos = mid, high = mid - 1;
        }
        else {
          low = mid + 1;
        }
      }

      r = pos - 1;
      if (pos <= n) {
        dq.push_back({pos, n, i});
      }
    }
  }
}

int main() {
  cin >> n >> k;
  for (int i = 1; i <= n; ++i) {
    cin >> a[i];
    p[i] = p[i - 1] + a[i];
  }
  solve();
  cout << f[n];
}
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/vnoi-magazine/2023/1d1d-dp-optimization>)
- [Mở bản Markdown offline](<../../Quy hoạch động/Tối ưu quy hoạch động 1 chiều (1D1D).md>)

Các tên bài toán hoặc bộ bài tập được nhắc trong nội dung:

- `Codeforces - 319C`
- `VNOJ - Lễ hội`
- `xuất hiện trong đề thi IOI 2016. Ngoài ra, hầu hết các bài toán có thể giải`
- `Codeforces - 321E`

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
