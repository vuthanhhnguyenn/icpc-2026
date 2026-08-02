---
title: "Phép toán bit"
category: "Các kỹ thuật cơ bản"
source: "https://wiki.vnoi.info/algo/basic/bitwise-operators.md"
source_markdown: ../../Các kỹ thuật cơ bản/Phép toán bit.md
code_blocks: 14
---

# Phép toán bit

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Toán tử Bitwise AND (&), OR (|) và XOR (^)

```c++
  0b11100010
& 0b10101111
= 0b10100010
```

## Template 2 - Toán tử Bitwise AND (&), OR (|) và XOR (^)

```c++
  0b11100010
| 0b10101111
= 0b11101111
```

## Template 3 - Toán tử Bitwise AND (&), OR (|) và XOR (^)

```c++
  0b11100010
^ 0b10101111
= 0b01001101
```

## Template 4 - Toán tử Bitwise NOT (~)

```c++
 ~0b10100100
= 0b01011011
```

## Template 5 - Truy cập Bit

```c++
  0b1010010
& 0b0010000
= 0b0010000
```

## Template 6 - Truy cập Bit

```c++
bool get_bit(unsigned long long mask, int pos){
    return mask & (1<<pos)
}
```

## Template 7 - Truy cập Bit

```c++
bool get_bit(unsigned long long mask, int pos){
    return mask & (1ULL << pos);
}
```

## Template 8 - Lặp qua mọi tập con của tập cho trước

```c++
void loop_subset(const vector<int> &s){
    for (int mask=0; mask<(1<<s.size()); mask++){
        vector<int> a;
        for (int i=0; i<s.size(); i++){
            if (mask & (1<<i))
                a.push_back(s[i]);
        }
        // Thực hiện thao tác gì đó với tập con A
    }
}
```

## Template 9 - Cài đặt

```c++
unsigned long long solve(const vector<unsigned long long> &a, unsigned long long n){
    unsigned long long result = 0;
    for (int i = 0; i < 1<<a.size(); i++){
        unsigned long long b = 1;
        for (int j=0; j<a.size(); j++){
            if (i & 1<<j) b *= a[j];
        }
        unsigned long long x = result / b + 1;
        if (__builtin_parity(i)) result -= x;
        else result += x;
    }
    return result;
}
```

## Template 10 - Lặp qua mọi tập con của một bitmask

```c++
void loop_mask_subset(int S){
    for (int mask=S; true; mask = (mask-1) & S){
        // Thực hiện thao tác nào đó với tập con mask của S
        if (mask == 0) break;
    }
}
```

## Template 11 - Lặp qua mọi tập con của một bitmask

```c++
void loop_subset_of_all_masks(int n){
    for (int S = 0; S < 1<<n; S++){
        // Thực hiện thao tác nào đó với tập con S
        for (int T=S; true; T = (T-1) & S){
            // Thực hiện thao tác nào đó với tập con T của S
        }
    }
}
```

## Template 12 - Trường hợp $x = 3$

```c++
void loop_triplets(int n){
    int S = (1<<n) - 1;
    for (int A = S; true; A = (A - 1) & S){
        int B = S ^ A;
        for (int C = A; true; C = (C - 1) & A){
            // In ra B, A^C, C
            if (C == 0) break;
        }
        if (A == 0) break;
    }
}
```

## Template 13 - Trường hợp tổng quát $x \in Z^+$

```c++
void generate_partitions(vector<int> &sets, int mask, int x){
    if (x == 1){
        sets.push_back(mask);
        // Hàm thực hiện thao tác gì đó đối với sets
        solve_for_sets(sets);
        sets.pop_back();
        return;
    }
    for (int s = mask; true; s = (s - 1) & mask){
        sets.push_back(s);
        generate_partitions(sets, mask ^ s, x-1);
        sets.pop_back();
        if (s == 0) break;
    }
}
int main(){
    int n = 10, parts = 5;
    vector<int> sets;
    generate_partitions(sets, (1<<n)-1, parts);
}
```

## Template 14 - Sử dụng Pragma

```c++
#pragma GCC target("popcnt,lzcnt,bmi,bmi2,abm")
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/algo/basic/bitwise-operators.md>)
- [Mở bản Markdown offline](<../../Các kỹ thuật cơ bản/Phép toán bit.md>)

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
