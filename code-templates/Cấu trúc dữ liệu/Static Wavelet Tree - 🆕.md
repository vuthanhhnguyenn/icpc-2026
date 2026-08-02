---
title: "Static Wavelet Tree - 🆕"
category: "Cấu trúc dữ liệu"
source: "https://wiki.vnoi.info/algo/data-structures/static-wavelet-tree"
source_markdown: ../../Cấu trúc dữ liệu/Static Wavelet Tree - 🆕.md
code_blocks: 18
---

# Static Wavelet Tree - 🆕

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Cài đặt

```cpp
struct Node {
    Node *lpt, *rpt;
    vector<int> B;

    // constructor tạo cây rỗng
    Node() : lpt(nullptr), rpt(nullptr) {}
    
    // constructor xây dựng cây từ mảng được cho bởi hai con trỏ from và to
    // ứng với đoạn [from; to) với miền giá trị [x; y].
    Node (int* from, int* to, int low, int high) {
        if (low == high || from >= to) return;
        int mid = (low + high) / 2;
        function<bool(int)> f = [mid] (int x) {
            return x <= mid;
        };

        // xây dựng mảng prefix sum B
        B.reserve(to - from + 1);
        B.push_back(0);
        for (auto it = from; it != to; it++)
            B.push_back(B.back() + f(*it));
        
        // phân chia mảng thành 2 phần theo điều kiện x <= mid
        auto pivot = stable_partition(from, to, f);

        // tiếp tục xây dựng cây con
        if (from < pivot) lpt = new Node(from, pivot, low, mid);
        if (pivot < to) rpt = new Node(pivot, to, mid + 1, high);
    }
};
```

## Template 2 - Cài đặt

```cpp
template <int MIN, int MAX>
struct WaveletTree {
    Node* root;

    WaveletTree() : root(nullptr) {}
    WaveletTree (int* from, int* to) : root(new Node(from, to, MIN, MAX)) {}
};
```

## Template 3 - Cài đặt

```cpp
WaveletTree<0, 1'000'000'000> tree(a + 1, a + N + 1);
```

## Template 4 - Đếm số phần tử có giá trị bằng $K$ trong đoạn

```cpp
int countEqualK (int l, int r, int K, int low, int high) {
    if (l > r || K < low || K > high) return 0;
    if (low == high) return r - l + 1;
    int mid = (low + high) / 2;
    if (K <= mid) return (lpt ? lpt->countEqualK(B[l - 1] + 1, B[r], K, low, mid) : 0);
    return (rpt ? rpt->countEqualK(l - B[l - 1], r - B[r], K, mid + 1, high) : 0);
}
```

## Template 5 - Tìm phần tử nhỏ thứ $k$ trong đoạn

```cpp
int kthSmallest (int l, int r, int k, int low, int high) {
    if (l > r) return 0;
    if (low == high) return low;
    int cntLeft = B[r] - B[l - 1], mid = (low + high) / 2;
    if (k <= cntLeft)
        return lpt->kthSmallest(B[l - 1] + 1, B[r], k, low, mid);
    return rpt->kthSmallest(l - B[l - 1], r - B[r], k - cntLeft, mid + 1, high);
}
```

## Template 6 - Đếm số phần tử có giá trị không quá $K$ trong đoạn

```cpp
int countLEQ (int l, int r, int K, int low, int high) {
    if (l > r || K < low) return 0;
    if (high <= K) return r - l + 1;
    int cntLeft = B[r] - B[l - 1], mid = (low + high) / 2;
    if (K <= mid) return (lpt ? lpt->countLEQ(B[l - 1] + 1, B[r], K, low, mid) : 0);
    return cntLeft + (rpt ? rpt->countLEQ(l - B[l - 1], r - B[r], K, mid + 1, high) : 0);
}
```

## Template 7 - Nén Bitvector

```cpp
int n = to - from;
int num_blocks = (n / 64) + 1;

// Khởi tạo mảng nén
b.assign(num_blocks, 0);
c.assign(num_blocks + 1, 0);

// Xây dựng các khối 64-bit và đếm số lượng bit 1 cho từng khối
for (int i = 0; i < n; i++) {
    if (f(from[i])) {
        // Bật bit thứ (i % 64) trong khối thứ (i / 64)
        b[i / 64] |= (1ULL << (i % 64));
        // Tạm thời đếm số bit 1 nội bộ trong khối này
        c[i / 64 + 1]++; 
    }
}

// Biến mảng c thành mảng cộng dồn thưa (lưu các cột mốc)
for (int i = 1; i <= num_blocks; i++) {
    c[i] += c[i - 1];
}
```

## Template 8 - Nén Bitvector

```cpp
// Hàm truy cập O(1): Trả về số lượng phần tử rẽ trái trong tiền tố độ dài i
int rank1(int i) {
    if (i == 0) return 0;
    int block_idx = i / 64;
    int rem = i % 64;

    // 1. Lấy phần chẵn (tổng từ các khối hoàn chỉnh đứng trước)
    int res = c[block_idx];

    // 2. Lấy phần lẻ (các bit dư trong khối hiện tại)
    if (rem > 0) {
        unsigned long long mask = (1ULL << rem) - 1;
        res += __builtin_popcountll(b[block_idx] & mask);
    }

    return res;
}
```

## Template 9 - Ý tưởng

```cpp
vector<int> offlineWaveletTree (vector<int> A, vector<tuple<int,int,int,int>> queries) {
    // tiền xử lý các truy vấn
    for (auto &[l, r, k, id] : queries) k--; // chuyển thành dạng đánh số từ 0
    sort(all(queries));

    // khai báo các mảng phụ
    int N = A.size(), Q = queries.size();
    vector<int> B(N);
    vector<bool> cutpoint(N + 1);
    cutpoint[0] = cutpoint[N] = true;

    for (int b = 29; b >= 0; b--) {
        function<bool(int)> f = [b] (int x) {
            // việc so sánh với mid trong Wavelet Tree tương đương
            // với việc xét bit thứ b của giá trị cần so sánh
            return (x >> b & 1) ^ 1;
        };
        
        int lastStart = 0, queryIterator = 0;
        for (int i = 1; i <= N; i++) {
            if (!cutpoint[i]) continue;
            
            // xử lý đoạn [lastStart; i) ứng với một nút của Wavelet Tree
            for (int j = lastStart; j < i; j++) B[j] = f(A[j]);
            partial_sum(B.begin() + lastStart, B.begin() + i, B.begin() + lastStart);
            int pivot = stable_partition(A.begin() + lastStart, A.begin() + i, f) - A.begin();

            // xử lý các truy vấn trong phạm vi quản lý của nút hiện tại
            int cntLeft = B[i - 1], lastQuery = queryIterator;
            while (queryIterator < Q && get<0>(queries[queryIterator]) < i) {
                int l, r, k, id, offset; tie(l, r, k, id) = queries[queryIterator];
                int toLeft = B[r] - (l > lastStart ? B[l - 1] : 0);
                if (k < toLeft) // đi sang cây con trái
                    l = (l > lastStart ? B[l - 1] : 0), r = B[r] - 1, offset = lastStart;
                else // đi sang cây con phải
                    l -= (l > lastStart ? B[l - 1] : 0), r -= B[r], k -= toLeft, offset = cntLeft;
                l += offset, r += offset;
                queries[queryIterator++] = make_tuple(l, r, k, id);
            }
            
            // xử lý các truy vấn trong đoạn [lastQuery; queryIterator) và sắp xếp lại thứ tự
            if (lastQuery < queryIterator) {
                function<bool(tuple<int,int,int,int>)> pred = [pivot] (tuple<int,int,int,int> e) {
                    return get<0>(e) < pivot;
                };
                stable_partition(queries.begin() + lastQuery, queries.begin() + queryIterator, pred);
            }
            
            // tách nút hiện tại thành 2 nút con bằng cách đánh dấu thêm điểm cách
            cutpoint[pivot] = true, lastStart = i;
        }
    }

    // sau khi thực hiện Offline Wavelet Tree, các giá trị của mảng A cũng chính là các
    // giá trị của các nút lá, do đó, ta chỉ cần truy cập vào đúng phần tử để lấy đáp án
    vector<int> ans(Q);
    for (auto [l, r, k, id] : queries) ans[id] = A[l];
    return ans;
}
```

## Template 10 - Tối ưu hằng số

```cpp
vector<int> offlineWaveletTree (vector<int> A, vector<tuple<int,int,int>> queries) {
    // tiền xử lý các truy vấn
    for (auto &[l, r, k] : queries) k--;

    // khai báo mảng phụ
    int N = A.size(), Q = queries.size();
    vector<int> B(N);
    
    for (int b = 29; b >= 0; b--) {
        // thực hiện phân tách cả tầng chia để trị thứ b
        for (int i = 0; i < N; i++) B[i] = bool((A[i] >> b & 1) ^ 1);
        partial_sum(B.begin(), B.end(), B.begin());
        stable_partition(A.begin(), A.end(), [b] (int x) { return (x >> b) & 1 ^ 1; });

        // xử lý các truy vấn trên tầng chia để trị thứ b
        int cntLeft = B.back();
        for (auto &[l, r, k] : queries) {
            int toLeft = B[r] - (l ? B[l - 1] : 0);
            if (k < toLeft) l = (l ? B[l - 1] : 0), r = B[r] - 1; // đi sang cây con trái
            else l += cntLeft - (l ? B[l - 1] : 0), r += cntLeft - B[r], k -= toLeft; // đi sang cây con phải
        }
    }

    // lấy đáp án tương tự như trên
    vector<int> ans(Q);
    for (int i = 0; i < Q; i++) ans[i] = A[get<0>(queries[i])];
    return ans;
}
```

## Template 11 - Lời giải

```cpp
#include "bits/stdc++.h"

using namespace std;

struct Wavelet_Tree
{
    int low, high;
    Wavelet_Tree *L = NULL, *R = NULL;
    vector <int> B;

    Wavelet_Tree() {}
    Wavelet_Tree(int *From, int *To, int x, int y)
    {
        low = x, high = y;
        if (low == high || From >= To) return;
        int mid = (low + high) / 2;
        auto F = [mid](int x)
        {
            return x <= mid;
        };
        B.reserve(To - From + 1);
        B.push_back(0);
        for (auto it = From; it != To; ++it)
            B.push_back(B.back() + F(*it));
        auto pivot = stable_partition(From, To, F);
        L = new Wavelet_Tree(From, pivot, low, mid);
        R = new Wavelet_Tree(pivot, To, mid + 1, high);
    }

    // Phần tử nhỏ thứ k trong [l; r]
    int kthSmallest(int l, int r, int K)
    {
        if (l > r) return 0;
        if (low == high) return low;
        int cnt_left = B[r] - B[l - 1];
        if (K <= cnt_left) return L->kthSmallest(B[l - 1] + 1, B[r], K);
        return R->kthSmallest(l - B[l - 1], r - B[r], K - cnt_left);
    }

    // số lượng phần tử trong [l; r] = K
    int countEqualK (int l, int r, int K)
    {
        if (l > r || K < low || K > high) return 0;
        if (low == high) return r - l + 1;
        int mid = (low + high) / 2;
        if (K <= mid) return L->countEqualK(B[l - 1] + 1, B[r], K);
        return R->countEqualK(l - B[l - 1], r - B[r], K);
    }

    // số lượng phần tử trong [l; r] <= K
    int countLEQ(int l, int r, int K)
    {
        if (l > r || K < low) return 0;
        if (high <= K) return r - l + 1;
        return L->countLEQ(B[l - 1] + 1, B[r], K) + R->countLEQ(l - B[l - 1], r - B[r], K);
    }

}wvl;


const int N = 6e4 + 4;
int n, a[N], MAX, q, B[N];

signed main()
{

    ios_base::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);

    cin >> n;
    for (int i = 1; i <= n; ++i) cin >> a[i], B[i] = a[i];
    MAX = *max_element(a + 1, a + 1 + n);

    wvl = Wavelet_Tree(a + 1, a + n + 1, 1, MAX);


    long long ans = 0;
    for (int i = 1; i < n; ++i) if (1 <= B[i] - 1)
        ans += wvl.countLEQ(i + 1, n, B[i] - 1);

    cout << ans << '\n';

    return 0;
}
```

## Template 12 - Lời giải

```cpp
const int N = 1e5 + 2;
int n, MAX, MIN, ID[N];
long long K, sum[N], MAX2, MIN2;
vector <long long> C;

bool Check(long long mid)
{
    long long cnt = 0;
    for (int j = 1; j <= n; ++j)
    {

        cnt += wvl.countLEQ(1, j, upper_bound(C.begin() , C.end(), sum[j] - mid) - C.begin());
    }

    return cnt >= K;
}

long long sum2[N];

int main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);

    cin >> n >> K; sum[0] = 0;
    for (int i = 1; i <= n; ++i)
    {
        int a;
        cin >> a;
        MAX = max(MAX, a);
        MIN  = min(MIN, a);
        sum[i] = sum[i - 1] + a;
    }

    long long l = (long long) MIN * n, r = (long long) MAX * n, ans = r;

    C.push_back(0);
    for (int i = 1; i <= n; ++i) C.push_back(sum[i]);

    sort(C.begin() , C.end());
    C.erase(unique(C.begin() , C.end()), C.end());

    for (int i = 1; i <= n + 1; ++i)
        ID[i] = lower_bound(C.begin() , C.end(), sum[i - 1]) - C.begin() + 1;

    wvl = Wavelet_Tree(ID + 1, ID + n + 2, 1, C.size());

    while (l <= r)
    {
        long long mid = l + (r - l) / 2;
        if (Check(mid)) ans = mid, l = mid + 1;
        else r = mid - 1;
    }
    cout << ans;

    return 0;
}
```

## Template 13 - Lời giải

```cpp
const int N = 1e5 + 2;
int n, q, a[N], MAX , B[N];

int main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);

    cin >> n >> q;
    for (int i = 1; i <= n; ++i) cin >> a[i];

    MAX = *max_element(a + 1, a + 1 + n);
    for (int i = 1; i <= n; ++i) B[i] = a[i];
        wvl = Wavelet_Tree(B + 1, B + 1 + n, 1, MAX);
        while (q--)
        {
            int L, R;
            cin >> L >> R;
            cout << wvl.kthSmallest(L, R, (R - L + 2) / 2) << '\n';
        }

    return 0;
}
```

## Template 14 - Lời giải

```cpp
const int N = 2e5 + 4;
int n, a[N], MAX, q;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> q;
    for (int i = 1; i <= n; ++i) cin >> a[i];
    MAX = *max_element(a + 1, a + 1 + n);
    wvl = Wavelet_Tree(a + 1, a + n + 1, 1, MAX);

    while (q--)
    {
        int l, r;
        cin >> l >> r;
        int len = r - l + 1;
        int low = 0, high = len, ans = 0;
        while (low <= high)
        {
            int mid = (low + high) / 2;
            int cnt = len - wvl.countLEQ(l , r , mid - 1);
            if (cnt >= mid)
            {
                ans = mid;
                low = mid + 1;
            }
            else
                high = mid - 1;
        }
        cout << ans << "\n";
    }
}
```

## Template 15 - Lời giải

```cpp
const int N = 1e5 + 2;
int n, q, a[N], ID[N];
vector <int> C;

int main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);

    cin >> n >> q;
    for (int i = 0; i < n; ++i) cin >> a[i];

    for (int i = 0; i < n; ++i) C.push_back(a[i]);

    sort(C.begin(), C.end());
    C.erase(unique(C.begin(), C.end()), C.end());

    for (int i = 0; i < n; ++i)
        ID[i] = lower_bound(C.begin(), C.end(), a[i]) - C.begin();

    vector<vector<int>> pos(C.size());
    for (int i = 0; i < n; ++i) pos[ID[i]].push_back(i);

    wvl = Wavelet_Tree(ID, ID + n, 0, C.size() - 1);

    while (q--)
    {
        int k, i, l;
        cin >> k >> i >> l;
        int d = wvl.kthSmallest(1, i + 1, k);
        if (d < 0 || d >= C.size())
        {
            cout << -1 << '\n';
            continue;
        }
        if (pos[d].size() < l) cout << -1 << '\n';
        else cout << pos[d][l - 1] << '\n';
    }
    return 0;
}
```

## Template 16 - Lời giải

```cpp
#include <bits/stdc++.h>
using namespace std;

struct BIT {
    vector<int> tr;
    BIT (int sz = 0) : tr(sz + 1) {}

    int p (int k) const { return k & -k; }

    void add (int i, int v) {
        for (; i < tr.size(); i += p(i)) tr[i] += v;
    }

    int sum (int i) const {
        int ans = 0;
        for (; i > 0; i -= p(i)) ans += tr[i];
        return ans;
    }

    int range (int l, int r) const {
        if (l > r) return 0;
        return sum(r) - sum(l - 1);
    }
};

struct WaveletTree {
    int lo, hi, mid, len;
    WaveletTree *L = nullptr, *R = nullptr;
    vector<int> leftCnt;
    BIT active;

    // xây dựng Wavelet Tree
    WaveletTree (vector<pair<int, int>>::iterator b,
                 vector<pair<int, int>>::iterator e, int mn, int mx) :
                 lo(mn), hi(mx), L(nullptr), R(nullptr), len(0) {

        if (b >= e) {
            mid = lo;
            return;
        }
        mid = lo + ((hi - lo) >> 1);
        len = int(e - b);
        leftCnt.reserve(len + 1);
        leftCnt.push_back(0);
        for (auto it = b; it != e; ++it)
            leftCnt.push_back(leftCnt.back() + (it->first <= mid));
        auto mpos = stable_partition(b, e,
            [&](const pair<int, int> &p) { return p.first <= mid; }
        );
        active = BIT(len);
        for (int i = 1; i <= len; ++i) active.add(i, 1);
        if (lo == hi) return;
        L = new WaveletTree(b, mpos, lo, mid);
        R = new WaveletTree(mpos, e, mid + 1, hi);
    }

    // thay đổi (lật bit) trạng thái của phần tử thứ pos (0: tăng 1, 1: giảm 1)
    void toggle(int pos, const int &val, const int &state) {
        active.add(pos, state == 0 ? +1 : -1);
        if (lo == hi) return;
        if (val <= mid) {
            int childPos = leftCnt[pos];
            L->toggle(childPos, val, state);
        }
        else {
            int childPos = pos - leftCnt[pos];
            R->toggle(childPos, val, state);
        }
    }

    // đếm số phần tử được bật có giá trị bằng x trong đoạn [l; r]
    int query (int l, int r, int x) const {
        if (l > r || x < lo || x > hi) return 0;
        if (lo == hi) return active.range(l, r);
        if (x <= mid) {
            int nl = leftCnt[l - 1] + 1, nr = leftCnt[r];
            return L ? L->query(nl, nr, x) : 0;
        }
        else {
            int nl = (l - 1) - leftCnt[l - 1] + 1, nr = r - leftCnt[r];
            return R ? R->query(nl, nr, x) : 0;
        }
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int N, Q;
    if (!(cin >> N >> Q)) return 0;
    vector<int> A(N);
    for (int i = 0; i < N; ++i) cin >> A[i];

    vector<pair<int, int>> vp(N); // mảng lưu các cặp (giá trị, vị trí ban đầu)
    int mn = INT_MAX, mx = INT_MIN;
    for (int i = 0; i < N; ++i) {
        vp[i] = {A[i], i};
        mn = min(mn, A[i]);
        mx = max(mx, A[i]);
    }

    // xây dựng Wavelet Tree
    WaveletTree wt(vp.begin(), vp.end(), mn, mx);

    // trạng thái bật tắt của các phần tử
    vector<int> state(N, 1);

    while (Q--) {
        int t; cin >> t;
        if (t == 0) {
            int l, r, k; cin >> l >> r >> k;
            int ans = 0;
            if (l <= r) ans = wt.query(l + 1, r + 1, k);
            cout << ans << '\n';
        }
        else {
            int i; cin >> i;
            int pos = i + 1;
            int val = A[i];
            int st = state[i] ? 1 : 0; 
            wt.toggle(pos, val, st);
            state[i] ^= 1;
        }
    }
    return 0;
}
```

## Template 17 - Lời giải

```cpp
void swap_adj(int i) {
    if (lo == hi) return;
    int a = leftCnt[i] - leftCnt[i - 1], b = leftCnt[i + 1] - leftCnt[i];
    if (a != b) pref[i] += (a == 0 ? 1 : -1);
    else {
        if (a == 1) L->swap_adj(pref[i]);
        else R->swap_adj(i - pref[i]);
    }
}
```

## Template 18 - Lời giải

```cpp
#include <bits/stdc++.h>
using namespace std;

struct WaveletTree {
  int lo, hi, mid;
  WaveletTree *L = 0, *R = 0;
  vector<int> pref;

  template <class It>
  WaveletTree(It b, It e, int lo, int hi) : lo(lo), hi(hi) {
    if (b >= e) return;
    mid = (lo + hi) >> 1;
    pref.reserve((int)(e - b) + 1);
    pref.push_back(0);
    for (auto it = b; it != e; ++it) pref.push_back(pref.back() + (*it <= mid));
    if (lo == hi) return;
    auto pivot = stable_partition(b, e, [&](int x) { return x <= mid; });
    L = new WaveletTree(b, pivot, lo, mid);
    R = new WaveletTree(pivot, e, mid + 1, hi);
  }

  int quantile(int r, int k) {
    if (lo == hi) return lo;
    int inLeft = pref[r];
    if (k <= inLeft) return L->quantile(inLeft, k);
    return R->quantile(r - inLeft, k - inLeft);
  }

  int rank(int r, int x) {
    if (r == 0) return 0;
    if (lo == hi) return r;
    if (x <= mid) return L->rank(pref[r], x);
    return R->rank(r - pref[r], x);
  }

  int select(int x, int j) {
    if (lo == hi) return j;
    if (x <= mid) {
      int pos = L->select(x, j);
      return (int)(lower_bound(pref.begin(), pref.end(), pos) - pref.begin());
    } else {
      int pos = R->select(x, j);
      int l = 0, r = (int)pref.size() - 1;
      while (l < r) {
        int m = (l + r) >> 1;
        if (m - pref[m] >= pos)
          r = m;
        else
          l = m + 1;
      }
      return l;
    }
  }

  void swap_adj(int i) {
    if (lo == hi) return;
    int a = pref[i] - pref[i - 1], b = pref[i + 1] - pref[i];
    if (a != b) {
      pref[i] += (a == 0 ? 1 : -1);
    } else {
      if (a == 1)
        L->swap_adj(pref[i]);
      else
        R->swap_adj(i - pref[i]);
    }
  }
};

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int N, Q;
  cin >> N >> Q;
  vector<int> A(N);
  for (auto &x : A) cin >> x;

  // compress
  vector<int> vals = A;
  sort(vals.begin(), vals.end());
  vals.erase(unique(vals.begin(), vals.end()), vals.end());
  for (auto &x : A)
    x = int(lower_bound(vals.begin(), vals.end(), x) - vals.begin());

  WaveletTree wt(A.begin(), A.end(), 0, (int)vals.size() - 1);

  while (Q--) {
    int t;
    cin >> t;
    if (t == 1) {
      int i;
      cin >> i;
      if (i + 1 < N) {
        wt.swap_adj(i + 1);
        swap(A[i], A[i + 1]);
      }
    } else {
      int i, l, k;
      cin >> i >> l >> k;
      int d = wt.quantile(i + 1, k);
      int occ = wt.rank(N, d);
      if (l > occ)
        cout << -1 << "\n";
      else
        cout << wt.select(d, l) - 1 << "\n";
    }
  }
}
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/algo/data-structures/static-wavelet-tree>)
- [Mở bản Markdown offline](<../../Cấu trúc dữ liệu/Static Wavelet Tree - 🆕.md>)

Các tên bài toán hoặc bộ bài tập được nhắc trong nội dung:

- `Wavelet Tree giúp giải quyết bài toán này với độ phức tạp $\mathcal{O}((n+q)`

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
