---
title: "Tìm kiếm nhị phân"
category: "Các kỹ thuật cơ bản"
source: "https://wiki.vnoi.info/algo/basic/Binary-Search"
source_markdown: ../../Các kỹ thuật cơ bản/Tìm kiếm nhị phân.md
code_blocks: 6
---

# Tìm kiếm nhị phân

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Tổng quát hóa bài toán

```cpp
int binary_search(int A[], int sizeA, int target) {
    int lo = 1, hi = sizeA;
    while (lo <= hi) {
        int mid = lo + (hi - lo)/2;
        if (A[mid] == target)
            return mid;
        else if (A[mid] < target)
            lo = mid+1;
        else
            hi = mid-1;
    }
    // không tìm thấy giá trị target trong mảng A
    return -1;
}
```

## Template 2 - Cài đặt thuật toán tổng quát

```cpp
bool P(int x) {
    // Logic của hàm P ở đây
    return true;  // thay giá trị này bằng giá trị đúng logic.
}

int binary_search(int lo, int hi) {
    while (lo < hi) {
        int mid = lo + (hi-lo)/2;
        if (P(mid) == true)
            hi = mid;
        else
            lo = mid+1;
    }

    if (P(lo) == false)
        return -1; // P(x) = false với mọi x thuộc S, bài toán vô nghiệm.

   return lo; // lo là giá trị x nhỏ nhất mà P(x) = true
}
```

## Template 3 - Cài đặt thuật toán tổng quát

```cpp
bool P(int x) {
    // Logic của hàm P ở đây
    return true;  // thay giá trị này bằng giá trị đúng logic.
}

int binary_search(int lo, int hi) {
    while (lo < hi) {
        int mid = lo + (hi-lo+1)/2;
        if (P(mid) == true)
            hi = mid - 1;
        else
            lo = mid;
    }

    if (P(lo) == true)
        return -1; // P(x) = true với mọi x thuộc S, bài toán vô nghiệm.

   return lo; // lo là giá trị x lớn nhất mà P(x) = false
}
```

## Template 4 - Cài đặt thuật toán với nửa khoảng

```cpp
bool P(int x) {
    // Logic của hàm P ở đây
    return true;  // thay giá trị này bằng giá trị đúng logic.
}

// nhớ rằng ta phải truyền hi lớn hơn một đơn vị
// so với đoạn tìm kiếm thực sự
int binary_search(int lo, int hi) {
    while (lo < hi) {
        int mid = lo + (hi-lo)/2;
        if (P(mid) == true)
            hi = mid;
        else
            lo = mid+1;
    }

   return lo; // lo là giá trị x nhỏ nhất mà P(x) = true
}
```

## Template 5 - Ví dụ

```cpp
// hàm kiểm tra P
 bool check(int capacity, const vector<int>& weights, int days) {
    int current_weight = 0; --days;
    for(int i = 0; i < weights.size(); ++i) {
        if (current_weight + weights[i] <= capacity)
            current_weight += weights[i];
        else {
            --days;
            current_weight = weights[i];
        }
    }
    return days >= 0;
}

// hàm tìm kiếm nhị phân
int shipWithinDays(const vector<int>& weights, int days) {
    int lo = 0, hi = 0;
    for (int i = 0; i < weights.size(); ++i) {
        lo = max(lo, weights[i]);
        hi += weights[i];
    }

    while (lo < hi) {
        int mid = lo + (hi - lo)/2;
        if (check(mid, weights, days))
            hi = mid;
        else
            lo = mid + 1;
    }

    return lo;
}
```

## Template 6 - Tìm kiếm nhị phân trên số thực

```cpp
bool P(double x) {
    // Logic của hàm P ở đây
    return true;  // thay giá trị này bằng giá trị đúng logic.
}

bool isTerminated(double lo, double hi) {
    // trả về kết quả của việc kiểm tra
    // lo và hi có thỏa điều kiện dừng chưa
}

double binary_search(double lo, double hi) {
    while (isTerminated(lo, hi) == false) {
        double mid = lo + (hi-lo)/2;
        if (P(mid) == true)
            hi = mid;
        else
            lo = mid;
    }
    // trung bình cộng lo và hi xấp xỉ
    // ranh giới giữa false và true
    return lo + (hi-lo)/2;
}
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/algo/basic/Binary-Search>)
- [Mở bản Markdown offline](<../../Các kỹ thuật cơ bản/Tìm kiếm nhị phân.md>)

Các tên bài toán hoặc bộ bài tập được nhắc trong nội dung:

- `Mở đầu, ta sẽ đến với bài toán sử dụng tìm kiếm nhị phân đơn giản nhất. Đề bài`
- `nghiệm của bài toán, nếu không thì bài toán vô nghiệm.`

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
