---
title: "Hình học tính toán phần 3: Đa giác"
category: "Hình học"
source: "https://wiki.vnoi.info/algo/geometry/basic-geometry-3"
source_markdown: ../../Hình học/Hình học tính toán phần 3： Đa giác.md
code_blocks: 8
---

# Hình học tính toán phần 3: Đa giác

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - CTDL biểu diễn

```cpp
#include <vector>

using namespace std;

struct Point{
    int x;
    int y;

    // Khởi tạo mặc định
    Point();

    // Khởi tạo điểm từ toạ độ
    Point(int __x, int __y): x(__x), y(__y) {}
};

struct Vector {
    int x;
    int y;

    // Khởi tạo mặc định vector
    Vector();

    // Khởi tạo vector từ điểm đầu và điểm cuối
    Vector(Point p, Point q): x(q.x - p.x), y(q.y - p.y) {}
    
    // Tích có hướng của vector hiện tại và một vector khác
    long long operator ^ (const Vector &v2) const {
        return 1ll * x * v2.y - 1ll * y * v2.x;
    }
};

struct Polygon {
    // Số đỉnh thuộc đa giác
    int nVertices;
    
    // Danh sách các đỉnh thuộc đa giác
    vector <Point> vertices;

    // Khởi tạo mặc định
    Polygon();
    
    // Khởi tạo tam giác từ các đỉnh
    Polygon(Point A, Point B, Point C) : vertices({A, B, C}), nVertices(3) {}

    // Khởi tạo đa giác từ danh sách đỉnh
    Polygon(const vector <Point> &__vertices) : vertices(__vertices), nVertices(__vertices.size()) {}
    
    // Diện tích, được cài đặt tại phần Diện tích đa giác
    double area();

    // Hai lần diện tích, được cài đặt tại phần Diện tích đa giác
    long long area2();
};
```

## Template 2 - Cài đặt

```cpp
double Polygon::area() {
    long long s = 0;
    for (int i = 0; i < nVertices; i ++) {
        int i1 = (i + 1) % nVertices;
        s += 1ll * vertices[i].x * vertices[i1].y
            - 1ll * vertices[i].y * vertices[i1].x;
    }
    return abs(1.0 * s / 2);
}
```

## Template 3 - Cài đặt

```cpp
long long Polygon::area2() {
    long long s = 0;
    for (int i = 0; i < nVertices; i ++) {
        int i1 = (i + 1) % nVertices;
        s += 1ll * vertices[i].x * vertices[i1].y
            - 1ll * vertices[i].y * vertices[i1].x;
    }
    return abs(s);
}

int main() {
    Polygon plg;
    // ...
    auto s = plg.area2();
    cout << s / 2 << "." << 5 * (s % 2);
    return 0;
}
```

## Template 4 - Cài đặt

```cpp
long long Polygon::area2() {
    long long s = 0;
    Point o(0, 0);
    for (int i = 0; i < nVertices; i ++) {
        int i1 = (i + 1) % nVertices;
        Vector vi(o, vertices[i]);
        Vector vi1(o, vertices[i1]);
        s += (vi ^ vi1);
    }
    return abs(s);
}
```

## Template 5 - Vị trí tương đối của điểm và đa giác

```cpp
enum PointPolygonPosition {
    INSIDE,    // điểm nằm trong đa giác
    OUTSIDE,   // điểm nằm ngoài đa giác
    BOUNDARY   // điểm nằm trên cạnh đa giác
};
```

## Template 6 - Kiểm tra bằng diện tích

```cpp
PointPolygonPosition position(Polygon plg, Point p) {
    long long sSumTris = 0;
    for (int i = 0; i < plg.nVertices; i++) {
        int i1 = (i + 1) % plg.nVertices;
        Polygon tri(p, plg.vertices[i], plg.vertices[i1]);
        auto sTri = tri.area2();
        if (!sTri) {
            return BOUNDARY;
        }
        sSumTris += sTri;
    }
    return (sSumTris == plg.area2() ? INSIDE : OUTSIDE);
}
```

## Template 7 - Kiểm tra bằng cách chia nhị phân

```cpp
bool isCW(Point a, Point b, Point c) {
    return (Vector(a, b) ^ Vector(a, c)) < 0;
}

PointPolygonPosition position(Polygon plg, Point p) {
    // Kiểm tra P có thuộc A1An không
    Vector pa1(p, plg.vertices[0]);
    Vector pan(p, plg.vertices[plg.nVertices - 1]);
    if (pa1 ^ pan == 0) {
        if (1ll * pa1.x * pan.x <= 0) {
            return BOUNDARY;
        }
        return OUTSIDE;
    }

    // Tìm kiếm nhị phân điểm k
    int l = 1, r = plg.nVertices;
    while (r - l > 1) {
        int mid = (l + r) >> 1;
        if (isCW(plg.vertices[0], p, plg.vertices[mid])) {
            l = mid;
        } else {
            r = mid;
        }
    }
    int k = l;
    if (k == plg.nVertices - 1) {
        return OUTSIDE;
    }
    
    // Kiểm tra xem P có thuộc tam giác không
    if (Vector(p, plg.vertices[k]) ^ Vector(p, plg.vertices[k + 1]) == 0) {
        return BOUNDARY;
    }
    long long ss = 0;
    ss += Polygon(p, plg.vertices[0], plg.vertices[k]).area2();
    ss += Polygon(p, plg.vertices[k], plg.vertices[k + 1]).area2();
    ss += Polygon(p, plg.vertices[k + 1], plg.vertices[0]).area2();
    if (ss == Polygon(plg.vertices[0], plg.vertices[k], 
                      plg.vertices[k + 1]).area2()) {
        return INSIDE;
    }
    return OUTSIDE;
}
```

## Template 8 - Trường hợp đa giác không tự cắt bất kỳ

```cpp
PointPolygonPosition position(Polygon plg, Point p) {
    bool isIn = false;
    for (int i = 0; i < plg.nVertices; i++) {
        int i1 = (i + 1) % plg.nVertices;
        auto vpi = Vector(p, plg.vertices[i]);
        auto vpj = Vector(p, plg.vertices[i1]);
        
        // Trường hợp nằm trên cạnh
        if ((vpi ^ vpj) == 0) {
            int xl = min(plg.vertices[i].x, plg.vertices[i1].x);
            int xh = max(plg.vertices[i].x, plg.vertices[i1].x);
            int yl = min(plg.vertices[i].y, plg.vertices[i1].y);
            int yh = max(plg.vertices[i].y, plg.vertices[i1].y);
            if (p.x >= xl && p.x <= xh && p.y >= yl && p.y <= yh) {
                return BOUNDARY;
            }
        }
        
        // Trường hợp các đỉnh của đa giác ngược chiều kim đồng hồ
        // Chú ý rằng chỉ có một bên của bất đẳng thức có dấu bằng
        isIn ^= (plg.vertices[i].y <= p.y 
                 && p.y < plg.vertices[i1].y && (vpi ^ vpj) > 0);
        
        // Trường hợp các đỉnh của đa giác cùng chiều kim đồng hồ
        isIn ^= (plg.vertices[i1].y <= p.y 
                 && p.y < plg.vertices[i].y && (vpj ^ vpi) > 0);
    }
    if (isIn) {
        return INSIDE;
    }
    return OUTSIDE;
}
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/algo/geometry/basic-geometry-3>)
- [Mở bản Markdown offline](<../../Hình học/Hình học tính toán phần 3： Đa giác.md>)

Các tên bài toán hoặc bộ bài tập được nhắc trong nội dung:

- `CSES - Polygon Area`
- `Codeforces - Very simple problem`
- `VNOJ - Growing Carrot`
- `VNOJ - Maximum Triangle Area`
- `VNOJ - Câu chuyện người lính`

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
