---
title: "Chia để trị"
category: "Tối ưu hoá"
source: "https://wiki.vnoi.info/algo/basic/divide-and-conquer"
source_markdown: ../../Tối ưu hoá/Chia để trị.md
code_blocks: 4
---

# Chia để trị

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Định lý Thợ (Master theorem)

```cpp
void P(<input kích thước n>)
{
    if (n < k)  //k là một hằng số
    {
        <giải bài toán trực tiếp (base case)>
    }
    else
    {
        for (int i = 1; i <= a; i ++)
        {
            P(<input kích thước n/b>);
        }
        <kết hợp kết quả các bước trên>
    }
}
```

## Template 2 - Cài đặt

```cpp
//Ghép hai đoạn [l1, r1], [l2, r2] thành một đoạn bắt đầu từ l1
void merge(int a[], int l1, int r1, int l2, int r2)
{
    int cur = l2;
    vector <int> newArr;
    for (int i = l1; i <= r1; i++)
    {
        while (cur <= r2 && a[cur] < a[i])
        {
            newArr.push_back(a[cur]);
            cur++;
        }
        newArr.push_back(a[i]);
    }
    for (int j = cur; j <= r2; j ++) newArr.push_back(a[j]);
    for (int i = 0; i < newArr.size(); i ++) a[l1 + i] = newArr[i];
}

void mergeSort(int a[], int l, int r)
{
    if (l == r) return;
    int mid = (l + r) / 2;
    mergeSort(a, l, mid);
    mergeSort(a, mid + 1, r);
    merge(a, l, mid, mid + 1, r);
}
```

## Template 3 - Cài đặt

```cpp
#include <bits/stdc++.h>

using namespace std;

const int MAXN = 1e5 + 5;
const long long INF = LLONG_MAX;

struct Point
{
    double x, y;

    void inp()
    {
        cin >> x >> y;
    }

    bool operator < (Point other)
    {
        if (x == other.x) return (y < other.y);
        return (x < other.x);
    }
}a[MAXN], middleArea[MAXN];

bool ascendingY(Point p1, Point p2) {return make_pair(p1.y, p1.x) < make_pair(p2.y, p2.x);}

double dist(Point p1, Point p2)
{
    return hypot(1.0 * p1.x - p2.x, 1.0 * p1.y - p2.y);
}

//Tìm cặp điểm gần nhất trong các điểm thuộc middleAreaa
double nearestMiddle(int middleAreaSize, double d)
{
    double ret = INT_MAX;
    for (int i = 1; i <= middleAreaSize; i++)
        for (int j = i + 1; j <= middleAreaSize; j++)
        {
            if (middleArea[j].y - middleArea[i].y >= d) break;
            ret = min(ret, dist(middleArea[i], middleArea[j]));
        }
    return ret;
}

//Tìm cặp điểm gần nhất trong các điểm thuộc mảng a độ dài n
double nearest(Point a[], int n)
{
    if (n <= 3)
    {
        sort(a + 1, a + n + 1, ascendingY);
        double ret = INF;
        for (int i = 1; i <= n; i++)
            for (int j = i + 1; j <= n; j++)
                ret = min(ret, dist(a[i], a[j]));
        return ret;
    }

    int mid = n / 2;
    auto midPoint = a[mid];
    double dL = nearest(a, mid);
    double dR = nearest(a + mid, n - mid);
    double d = min(dL, dR);

    int middleAreaSize = 0;
    merge(a + 1, a + mid + 1, a + mid + 1, a + n + 1, middleArea + 1, ascendingY);
    for (int i = 1; i <= n; i ++)
    {
        a[i] = middleArea[i];
        if (abs(middleArea[i].x - midPoint.x) < d) middleArea[++middleAreaSize] = middleArea[i];
    }
    return min(d, nearestMiddle(middleAreaSize, d));
}

int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; i ++) a[i].inp();
    sort(a + 1, a + n + 1);
    cout << fixed << setprecision(3) << nearest(a, n);

    return 0;
}
```

## Template 4 - Cài đặt

```cpp
const int MAXN = 1e6;

int n, a[MAXN], b[MAXN], mod, acc[21][MAXN], mask[MAXN];

/// Khởi tạo acc
void calc(int l, int r, int level)
{
    if (l == r) return;
    int mid = (l + r) / 2;
    calc(l, mid, level + 1);
    calc(mid + 1, r, level + 1);

    acc[level][mid] = a[mid];
    for (int i = mid - 1; i >= l; i --)
        acc[level][i] = 1ll * acc[level][i + 1] * a[i] % mod;
    acc[level][mid + 1] = a[mid + 1];
    for (int i = mid + 2; i <= r; i ++)
        acc[level][i] = 1ll * acc[level][i - 1] * a[i] % mod;

    for (int i = mid + 1; i <= r; i ++) mask[i] |= (1 << level);
}

/// Giải quyết 1 truy vấn
void solve()
{
    int q;
    cin >> n >> mod >> q;
    for (int i = 0; i < n; i++) cin >> a[i];

    for (int i = 0; i < n; i++)
        for (int l = 0; (1 << l) < n; l++)
            acc[l][i] = 1;
    for (int i = 0; i < n; i ++) mask[i] = 0;
    calc(0, n - 1, 0);

    int res = 0;
    for (int i = 0; i < q / 64 + 2; i++)
    {
        cin >> b[i];
    }
    for (int i = 0, lq = 0, rq = 0; i < q; i++)
    {
        // Nhận truy vấn tiếp theo theo cách đề bài mô tả
        if (i % 64 == 0)
        {
            lq = (b[i / 64] + res) % n;
            rq = (b[i / 64 + 1] + res) % n;
        }
        else
        {
            lq = (lq + res) % n;
            rq = (rq + res) % n;
        }
        if (lq > rq) swap(lq, rq);

        // Tìm kết quả cho đoạn [lq, rq] vừa tìm được
        if (lq == rq) res = a[lq];
        else
        {
            int lvl = __builtin_ctz(mask[lq] ^ mask[rq]);
            res = 1ll * acc[lvl][lq] * acc[lvl][rq] % mod;
        }
        (res += 1) %= mod;
    }
    cout << res << "\n";
}
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/algo/basic/divide-and-conquer>)
- [Mở bản Markdown offline](<../../Tối ưu hoá/Chia để trị.md>)

Các tên bài toán hoặc bộ bài tập được nhắc trong nội dung:

- `Bài toán Truy vấn trên mảng cố định (SRQ - Static Array Queries) được mô tả như`
- `VNOJ - NORMA`
- `VNOJ - LIS2VN`
- `Các bài toán SRQ:`
- `VNOJ - XORSHIFT`
- `Codeforces - Destiny`
- `Codeforces - Timofey and our friends animals`

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
