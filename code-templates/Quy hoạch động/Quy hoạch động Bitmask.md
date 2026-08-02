---
title: "Quy hoạch động Bitmask"
category: "Quy hoạch động"
source: "https://wiki.vnoi.info/algo/dp/dp-bitmask"
source_markdown: ../../Quy hoạch động/Quy hoạch động Bitmask.md
code_blocks: 1
---

# Quy hoạch động Bitmask

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Cài đặt

```cpp
const int MAXN = (1 << 15) + 1;

int n, k;
long long dp[MAXN][16];

//Lấy bit thứ k của số x
int getBit(int x, int k)
{
    return (x >> k) & 1;
}

int solve(int n, int k)
{
    for (int mask = 0; mask < (1 << n); mask++)
        for (int k = 0; k <= n; k++)
            dp[mask][k] = 0;
    
    //base case
    dp[0][0] = 1;
    
    for (int mask = 0; mask < (1 << n); mask++)
        for (int q = 1; q <= n; q++)
        {
            //check q nằm trong tập hợp (biểu diễn bằng mask)
            if (getBit(mask, q - 1)) continue;
            for (int p = 0; p <= n; p++)
            {
                //check chênh lệch của q và p
                if (p != 0 && abs(q - p) > k) continue;
                
                //thêm q vào tập hợp
                int newMask = mask | (1 << (q - 1));
                
                dp[newMask][q] += dp[mask][p];
            }
        }
    
    long long res = 0;
    int fullMask = (1 << n) - 1;
    for (int k = 1; k <= n; k++)
        res += dp[fullMask][k];
    return res;
}
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/algo/dp/dp-bitmask>)
- [Mở bản Markdown offline](<../../Quy hoạch động/Quy hoạch động Bitmask.md>)

Các tên bài toán hoặc bộ bài tập được nhắc trong nội dung:

- `Đề bài: Codeforces - 100589G`
- `CSES - Counting Tilings`
- `VNOJ - Atcoder Educational DP Contest U - Grouping`
- `Codeforces 453B - Little Pony and Harmony Chest`
- `Codeforces 165E - Compatible Numbers`

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
