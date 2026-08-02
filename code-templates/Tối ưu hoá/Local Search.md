---
title: "Local Search"
category: "Tối ưu hoá"
source: "https://wiki.vnoi.info/algo/search/Local-Search"
source_markdown: ../../Tối ưu hoá/Local Search.md
code_blocks: 2
---

# Local Search

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Tham Lam

```cpp
struct Point {
    double x, y;
    Point(double x = 0, double y = 0) : x(x), y(y) {}

    Point operator - (Point a) { return Point(x-a.x, y-a.y); }
    double len() { return sqrt(x*x + y*y); }
} a[MAXN];

bool used[MAXN];  // Đánh dấu điểm đã được đi qua.
int id[MAXN];  // Lưu chỉ số của các điểm trong kết quả tìm được.

void solve() {
    memset(used, false, sizeof used);
    used[1] = true;
    id[1] = 1;

    for(int i = 2; i <= n; ++i) {
        double bestDist = 1e6;
        int save = -1;

        for(int j = 1; j <= n; ++j) {
            double curDist = (a[current.id[i-1]] - a[j]).len();
            if (!used[j] && curDist < bestDist) {
                bestDist = curDist;
                save = j;
            }
        }
        id[i] = save;
        used[save] = true;
    }
}
```

## Template 2 - Local Search

```cpp
void optimize() {
    while (true) {
        bool stop = true;
        for(int u = 2; u <= n; ++u) {
            for(int v = n-1; v > u; --v) {
                // t1 = (cạnh (u-1) --> u) + (cạnh (v --> (v+1))
                double t1 = (a[id[u-1]] - a[id[u]]).len()
                        + (a[id[v]] - a[id[v+1]]).len();
                // t2 = (cạnh (u-1) --> v) + (cạnh (u --> (v+1))
                double t2 = (a[id[u-1]] - a[id[v]]).len()
                        + (a[id[u]] - a[id[v+1]]).len();
                if (t1 > t2) {  // Nếu đổi chu trình cho kết quả tốt hơn
                    for(int i = u, j = v; i <= j; ++i, --j) {
                        swap(id[i], id[j]);
                    }
                    stop = false;
                }
            }
        }
        if (stop) break;
    }
}
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/algo/search/Local-Search>)
- [Mở bản Markdown offline](<../../Tối ưu hoá/Local Search.md>)

Các tên bài toán hoặc bộ bài tập được nhắc trong nội dung:

- `Bài toán này là NP, không có thuật toán tối ưu với độ phức tạp đa thức. Tên gọi`
- `Bạn có thể nộp thử bài này ở VNOJ.`
- `o Đây là một bài tập điển hình về áp dụng Local Search trong lập`

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
