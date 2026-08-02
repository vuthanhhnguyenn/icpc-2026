---
title: "Tham lam"
category: "Tham lam"
source: "https://wiki.vnoi.info/algo/greedy-new"
source_markdown: ../../Tham lam/Tham lam.md
code_blocks: 7
---

# Tham lam

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Ví dụ: ARC120D_-_Bracket_Score_2

```cpp
#include <bits/stdc++.h>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    cin >> n;

    // Lưu giá trị và chỉ số ban đầu để sort
    vector<pair<int, int>> a(2 * n);
    for (int i = 0; i < 2 * n; ++i) {
        cin >> a[i].first;
        a[i].second = i;
    }

    // Sắp xếp để phân loại N số nhỏ và N số lớn
    sort(a.begin(), a.end());

    // type[i] = 0 nếu a[i] thuộc nhóm nhỏ, 1 nếu thuộc nhóm lớn
    vector<int> type(2 * n);
    for (int i = 0; i < n; ++i) type[a[i].second] = 0;     // N số nhỏ nhất
    for (int i = n; i < 2 * n; ++i) type[a[i].second] = 1; // N số lớn nhất

    stack<int> st; // Lưu loại (0 hoặc 1) của ngoặc mở chưa được ghép
    string ans = "";

    for (int i = 0; i < 2 * n; ++i) {
        // Nếu stack không rỗng và phần tử hiện tại khác loại với đỉnh stack
        // => Ghép được cặp |nhỏ - lớn| => Đóng ngoặc
        if (!st.empty() && st.top() != type[i]) {
            ans += ')';
            st.pop();
        } 
        // Ngược lại: Cùng loại hoặc stack rỗng => Phải mở ngoặc mới
        else {
            ans += '(';
            st.push(type[i]);
        }
    }

    cout << ans << endl;

    return 0;
}
```

## Template 2 - Bài tập: ABC366F_-_Maximum_Composition

```cpp
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const long long INF = 2e18;

struct Func {
    int a, b;
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, k;
    cin >> n >> k;

    vector<Func> funcs(n);
    for (int i = 0; i < n; ++i) {
        cin >> funcs[i].a >> funcs[i].b;
    }

    // Sắp xếp theo Exchange Argument
    // Hàm nào có độ ưu tiên cao hơn (B/(A-1) lớn hơn) sẽ được xét trước
    sort(funcs.begin(), funcs.end(), [](const Func& x, const Func& y) {
        // So sánh: x.b / (x.a - 1) > y.b / (y.a - 1)
        // Chuyển vế nhân để tránh chia cho 0 và sai số số thực
        return (long long)x.b * (y.a - 1) > (long long)y.b * (x.a - 1);
    });

    // DP: dp[j] = Giá trị lớn nhất của hàm hợp đã có j hàm số
    vector<long long> dp(k + 1, -INF);
    dp[0] = 1; // Giá trị khởi đầu đề bài cho là 1

    // Với mỗi hàm, ta xem xét thêm nó vào hợp của j - 1 hàm đã áp dụng trước đó
    for (const auto& f : funcs) {
        // Duyệt ngược để đảm bảo mỗi hàm chỉ dùng 1 lần cho mỗi trạng thái
        for (int j = k; j >= 1; --j) {
            if (dp[j - 1] > -INF) {
                // Thử áp dụng hàm f vào kết quả của chuỗi j-1 hàm trước đó
                long long next_val = f.a * dp[j - 1] + f.b;
                if (next_val > dp[j]) {
                    dp[j] = next_val;
                }
            }
        }
    }

    cout << dp[k] << "\n";

    return 0;
}
```

## Template 3 - Bài tập: CF865D_-_Buy_Low_Sell_High

```cpp
#include <iostream>
#include <vector>
#include <queue>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    cin >> n;

    // Min-Priority Queue để lưu giá các quyền mua (cũng như để sửa lại lựa chọn)
    priority_queue<long long, vector<long long>, greater<long long>> pq;
    long long total_profit = 0;

    for (int i = 0; i < n; ++i) {
        long long current_price;
        cin >> current_price;

        // Luôn luôn push giá hiện tại vào PQ.
        // Ý nghĩa: Ta luôn có quyền mua cổ phiếu này tại ngày hôm nay.
        pq.push(current_price);

        // Kiểm tra xem có thể bán (hoặc sửa lại lựa chọn) để có lời không
        if (pq.top() < current_price) {
            // Giá thấp nhất trong quá khứ 
            long long buy_price = pq.top();
            
            // Cộng lợi nhuận giả định vào tổng
            total_profit += current_price - buy_price;
            
            // Xóa giá mua đó đi (vì đã được dùng để khớp với lệnh bán này)
            pq.pop();
            
            // Cơ chế sửa lại lựa chọn: Push giá cổ phiếu hiện tại vào lại PQ
            // Ý nghĩa: Ta vừa bán ở 'current_price', nhưng ta trao cho tương lai quyền 
            // "mua lại" chính cổ phiếu này với giá 'current_price' để bán ở mức cao hơn.
            // Về toán học: (p_new - p_old) + (p_future - p_new) = p_future - p_old.
            pq.push(current_price);
        }
    }

    cout << total_profit << endl;

    return 0;
}
```

## Template 4 - Sắp xếp

```cpp
// ví dụ, với vector s
sort(s.begin(), s.end(), func) // sort không giảm
sort(s.rbegin(), s.rend(), func) // sort không tăng
```

## Template 5 - Sắp xếp

```cpp
struct Info {
  int a, b;
  bool operator<(const Info &x) const {
    return max(x.b, a * b) < max(b, x.a * x.b);
  } // so sánh phần tử này với một phần tử khác (gọi là x)
};
```

## Template 6 - Sử dụng STL

```cpp
auto cmp = [](int a, int b) { return ... };
std::set<int, decltype(cmp)> s;
std::priority_queue<int, vector<int>, decltype(cmp)> pq;
```

## Template 7 - Bài tập: ICPC_2024_Regional_Hanoi_bài_K:_Kangokutou_Exodus

```cpp
#include <bits/stdc++.h>

using namespace std;

// Hàm tính thời gian đi qua hành lang độ dài len với bước nhảy m
// Công thức: ceil(len/m) + (1 nếu len không chia hết cho m)
int calculate_cost(int len, int m) {
  if (len % m == 0) {
    return len / m;
  } else {
    return (len / m) + 2;  // 1 bước cuối + 1 giây choáng
  }
}

void solve() {
  int n;
  cin >> n;
  vector<int> a(n);
  for (int i = 0; i < n; ++i) {
    cin >> a[i];
  }

  // Sắp xếp để gom nhóm các hành lang có cùng độ dài
  // và dễ dàng xử lý các phần tử nhỏ hơn/lớn hơn.
  sort(a.begin(), a.end());

  // Khởi tạo kết quả ban đầu: trường hợp tệ nhất mỗi hành lang tốn 2s
  // (ví dụ chọn m > max(a_i), tất cả đều nhảy quá đà và bị choáng)
  long long min_total_time = 2LL * n;

  for (int i = 0; i < n;) {
    int m = a[i];  // Chọn độ dài bước nhảy m bằng độ dài hành lang hiện tại

    // Tìm vị trí cuối cùng có giá trị bằng a[i]
    // Đoạn [i, j] là các hành lang có độ dài bằng m (tốn 1s)
    int j = i;
    while (j < n && a[j] == m) {
      j++;
    }
    // j lúc này là chỉ số của phần tử đầu tiên > m (hoặc n)

    // Tính chi phí cơ sở cho lần chọn m này:
    // 1. Các hành lang < m: tốn 2s (nhảy quá đà ngay bước 1)
    // 2. Các hành lang = m (từ i đến j-1): tốn 1s
    // 3. Các hành lang > m (từ j đến n-1): giả sử tạm tính tối thiểu là 2s
    //    (Thực tế sẽ >= 2s. Ta sẽ cộng phần chênh lệch sau)
    long long current_time = i * 2 + (j - i) * 1 + (n - j) * 2;

    // Tối ưu: Duyệt các phần tử lớn hơn m từ lớn về bé.
    // Cộng thêm chi phí thực tế chênh lệch so với giả định (2s).
    // Nếu tổng vượt quá kết quả tốt nhất hiện có thì dừng ngay.
    for (int k = n - 1; k >= j; --k) {
      int actual_cost = calculate_cost(a[k], m);
      current_time += (actual_cost - 2);
      if (current_time >= min_total_time) {
        break;
      }
    }

    min_total_time = min(min_total_time, current_time);

    // Chuyển sang nhóm độ dài tiếp theo
    i = j;
  }

  cout << min_total_time << "\n";
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int tc;
  cin >> tc;
  while (tc--) solve();
  return 0;
}
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/algo/greedy-new>)
- [Mở bản Markdown offline](<../../Tham lam/Tham lam.md>)

Các tên bài toán hoặc bộ bài tập được nhắc trong nội dung:

- `Trong thực tế, có nhiều bài toán phổ biến tồn tại cấu trúc con tham lam, và lời`
- `giải cho các bài toán đó là những thuật toán đẹp mà chúng ta đang sử dụng hằng`
- `thuật toán luồng như Ford-Fulkerson, Dinic. Cũng có những bài toán mà chúng ta`
- `khác nhau của cùng một bài toán.`
- `giả thiết cho bài toán (từ các bộ $K$ bất kì thành các bộ $K$ có chỉ số tăng`
- `Đây là bài toán kinh điển của kĩ thuật Quản lý đồ thị hàm Quy hoạch động (hay`
- `còn gọi là Slope Trick). Tuy nhiên bài toán này lại có 1 góc nhìn khác, một`
- `Trong bài toán này, chúng ta sẽ "thử" giao dịch nếu thấy có lãi, nhưng sẽ lưu`
- `quát hoá bằng việc mô hình hoá bài toán thành dạng luồng cực đại chi phí cực`
- `tiểu. Ngược lại, trong bài toán mà đồ thị luồng min-cost dựng ra có dạng đặc`
- `xét quan trọng nhất của bài toán:`
- `Mấu chốt của bài toán là tính phần 3 đủ nhanh khi 2 phần trước ta có thể tính`

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
