---
title: "Sum-constrained convex optimization"
category: "Hình học"
source: "https://wiki.vnoi.info/algo/trick/convex_greedy"
source_markdown: ../../Hình học/Sum-constrained convex optimization.md
code_blocks: 4
---

# Sum-constrained convex optimization

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Cài đặt

```cpp
int n; // Số lượng hàm f_i
int f(int i, int x){
    // Trả về f_i(x)
}
long long cost_greedy(int k) {
    vector<int> x(n, 0);
    long long ans = 0;
    priority_queue<pair<int, int>> pq;
    // lưu cặp {f_i(x_i) - f_i(x_i + 1), i} vì priority_queue lấy phần tử lớn nhất
    for (int i = 0; i < n; i++) {
        pq.push({f(i, 0) - f(i, 1), i});
    }
    while (k--) {
        int cost = pq.top().first, i = pq.top().second;
        pq.pop();
        ans -= cost; // cost = f_i(x_i) - f_i(x_i + 1)
        x[i]++;
        pq.push({f(i, x[i]) - f(i, x[i] + 1), i});
    }
    return ans;
}
```

## Template 2 - Cài đặt

```cpp
#include <bits/stdc++.h>
using namespace std;

struct carrot {
    int a, b;

    carrot(int _a, int _b) : a(_a), b(_b) {}

    long long value() const {
        // tính f_i(b). mỗi phần có độ dài là a / b hoặc là a / b + 1, và có a % b phần có độ dài là a / b + 1
        int cnt = a / b, ov = a % b;
        return 1LL * cnt * cnt * (b - ov) + 1LL * (cnt + 1) * (cnt + 1) * ov;
    }

    long long next() const {
        return carrot(a, b).value() - carrot(a, b + 1).value();
    }

    long long operator<(const carrot& oth) const {
        return next() < oth.next();
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k; cin >> n >> k;
    long long ans = 0;
    priority_queue<carrot> pq;
    for (int i = 0; i < n; i++) {
        int a; cin >> a;
        carrot cur(a, 1);
        ans += cur.value();
        pq.push(cur);
    }
    // để ý rằng x_1 = x_2 = ... = x_n = 1; ta tiếp tục từ đây
    // ta cũng không cần phải quan tâm trường hợp ta cắt một củ cà rốt thành nhiều hơn a[i] phần, vì lúc đó .next() sẽ bằng 0 thay vì là một số âm
    for (int i = n; i < k; i++) {
        carrot u = pq.top(); pq.pop();
        ans -= u.next();
        pq.push({u.a, u.b + 1});
    }
    cout << ans << "\n";
}
```

## Template 3 - Cài đặt

```cpp
#include <bits/stdc++.h>
using namespace std;

const long long INF = 4E18;

// chi phí tăng từ b lên b + 1 với a
long long cost(long long a, long long b) {
    return a - 3 * b * b - 3 * b - 1;
}

// chặt nhị phân tìm b lớn nhất sao cho cost(a, b) >= t
int get_last(long long a, long long t) {
    int l = 0, r = a + 1;
    while (l + 1 < r) {
        int m = (l + r) / 2;
        (cost(a, m) >= t ? l : r) = m;
    }
    return l;
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int n; cin >> n;
    long long k; cin >> k;
    vector<int> a(n);
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }
    // chặt nhị phân tìm giá trị ri nhỏ nhất sao cho số lượng chi phí tăng >= ri là không quá k
    long long le = -INF, ri = INF;
    while (le + 1 < ri) {
        long long mi = (le + ri) / 2;
        long long cnt = 0;
        for (int i = 0; i < n; i++) {
            cnt += get_last(a[i], mi);
        }
        (cnt <= k ? ri : le) = mi;
    }
    // có thể xảy ra trường hợp số lượng chi phí tăng >= ri bé hơn k, nhưng số lượng chi phí tăng >= ri - 1 thì lớn hơn k
    // ở đây sau khi dựng đáp án với chi phí tăng >= ri, ta chạy thêm 1 lần để chọn thêm một số chi phí tăng
    // sao cho tổng b đúng bằng k
    long long tot = 0;
    vector<int> b(n);
    vector<pair<long long, int>> nxt;
    for (int i = 0; i < n; i++) {
        b[i] = get_last(a[i], ri);
        tot += b[i];
        if (b[i] < a[i]) {
            nxt.push_back({cost(a[i], b[i]), i});
        }
    }
    sort(nxt.begin(), nxt.end(), greater<pair<long long, int>>());
    // tăng từ tot lên k
    for (int i = 0; i < k - tot; i++) {
        b[nxt[i].second]++;
    }
    for (int i = 0; i < n; i++) {
        cout << b[i] << " ";
    }
}
```

## Template 4 - Cài đặt

```cpp
#include <bits/stdc++.h>
using namespace std;

long double log_prob(long double c, long double b) {
    return log(c) - log(b);
}

long double cost(long double c, long double b, long double add) {
    return log_prob(c + add + 1, b + add + 1) - log_prob(c + add, b + add);
}

// giải phương trình d/dx(log(c + x) - log(b + x)) = t
long double solve(long double c, long double b, long double t) {
    if (t * b >= (b - c) / c) {
        return 0.0;
    } else {
        return 0.5 * (sqrt(4 * (b - c) / t + (c - b) * (c - b)) - c - b);
    }
}

int main() {
    int n, x; cin >> n >> x;
    vector<int> c(n);
    vector<vector<int>> adj(n);
    for (int i = 0; i < n; i++) {
        cin >> c[i];
    }
    for (int i = 1; i < n; i++) {
        int u, v; cin >> u >> v; u--; v--;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    vector<tuple<int, int, int>> pat;
    {
        // khởi tạo đường đi từ 1 tới n
        function<bool(int, int)> DFS;
        DFS = [&](int u, int p) {
            if (u == n - 1) {
                return true;
            } else {
                int nod = -1, tot = 0;
                for (int v : adj[u]) {
                    if (v != p) {
                        tot += c[v];
                        if (DFS(v, u)) {
                            nod = v;
                        }
                    }
                }
                // ta chỉ thêm đỉnh vào pat nếu đỉnh này thỏa mãn b_u != c_u
                if (nod != -1 && c[nod] != tot) {
                    pat.push_back({c[nod], tot, nod});
                }
                return nod != -1;
            }
        };
        DFS(0, -1);
    }
    // chặt nhị phân đạo hàm
    long double le = 0, ri = 1;
    while (true) {
        long double mi = (le + ri) / 2, cur = 0;
        for (auto [c, b, i] : pat) {
            cur += solve(c, b, mi);
        }
        (cur <= x ? ri : le) = mi;
        // điều kiện thoát: x - n <= tổng \hat{x}_i <= x
        if (cur <= x && cur + n >= x) {
            break;
        }
    }
    vector<int> ans(n);
    int tot = 0;
    // khởi tạo nghiệm nguyên là phần nguyên của nghiệm thực
    priority_queue<tuple<long double, int, int, int>> pq;
    for (auto [c, b, i] : pat) {
        int add = solve(c, b, ri);
        ans[i] = add;
        tot += ans[i];
        pq.push({cost(c, b, ans[i]), c, b, i});
    }
    // chạy thêm bài bước tham chi phí tăng
    while (tot < x && !pq.empty()) {
        auto [ignore, c, b, i] = pq.top(); pq.pop();
        ans[i]++;
        tot++;
        pq.push({cost(c, b, ans[i]), c, b, i});
    }
    for (int i = 0; i < n; i++) {
        cout << ans[i] << " ";
    }
}
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/algo/trick/convex_greedy>)
- [Mở bản Markdown offline](<../../Hình học/Sum-constrained convex optimization.md>)

Các tên bài toán hoặc bộ bài tập được nhắc trong nội dung:

- `Ta xét bài toán tổng quát sau.`

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
