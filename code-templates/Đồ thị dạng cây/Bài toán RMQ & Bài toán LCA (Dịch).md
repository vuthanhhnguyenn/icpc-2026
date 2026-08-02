---
title: "Bài toán RMQ & Bài toán LCA (Dịch)"
category: "Đồ thị dạng cây"
source: "https://wiki.vnoi.info/translate/topcoder/Range-Minimum-Query-and-Lowest-Common-Ancestor"
source_markdown: ../../Đồ thị dạng cây/Bài toán RMQ & Bài toán LCA (Dịch).md
code_blocks: 7
---

# Bài toán RMQ & Bài toán LCA (Dịch)

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Sparse Table (ST)

```cpp
void process2(int M[MAXN][LOGMAXN], int A[MAXN], int N)
{
  int i, j;

  // Khởi tạo M với các khoảng độ dài 1
  for (i = 0; i < N; i++)
    M[i][0] = i;

  // Tính M với các khoảng dài 2^j
  for (j = 1; 1 << j <= N; j++)
    for (i = 0; i + (1 << j) - 1 < N; i++)
      if (A[M[i][j - 1]] < A[M[i + (1 << (j - 1))][j - 1]])
        M[i][j] = M[i][j - 1];
      else
        M[i][j] = M[i + (1 << (j - 1))][j - 1];
}
```

## Template 2 - Cây phân đoạn (segment tree, interval tree, range tree)

```cpp
void initialize(intnode, int b, int e, int M[MAXIND], int A[MAXN], int N)
{
  if (b == e)
    M[node] = b;
  else
  {
    // Khởi tạo nút con trái và nút con phải
    initialize(2 * node, b, (b + e) / 2, M, A, N);
    initialize(2 * node + 1, (b + e) / 2 + 1, e, M, A, N);

    // Tính giá trị nhỏ nhất dựa trên 2 nút con
    if (A[M[2 * node]] <= A[M[2 * node + 1]])
      M[node] = M[2 * node];
    else
      M[node] = M[2 * node + 1];
  }
}
```

## Template 3 - Cây phân đoạn (segment tree, interval tree, range tree)

```cpp
int query(int node, int b, int e, int M[MAXIND], int A[MAXN], int i, int j)
{
  int p1, p2;

  // Đoạn cần tính không giao với đoạn của nút hiện tại
  // --> return -1
  if (i > e || j < b)
    return -1;

  // Đoạn cần tính nằm trong hoàn toàn trong đoạn của nút hiện tại
  // --> return M[node]
  if (b >= i && e <= j)
    return M[node];

  // Tìm giá trị nhỏ nhất trong 2 cây con trái và cây con phải
  p1 = query(2 * node, b, (b + e) / 2, M, A, i, j);
  p2 = query(2 * node + 1, (b + e) / 2 + 1, e, M, A, i, j);

  // Tìm giá trị nhỏ nhất trong các cây con
  if (p1 == -1)
    return M[node] = p2;
  if (p2 == -1)
    return M[node] = p1;
  if (A[p1] <= A[p2])
    return M[node] = p1;
  return M[node] = p2;
}
```

## Template 4 - Thuật toán $< O(N),O(\sqrt N) >$

```cpp
void dfs(int node, int T[MAXN], int N, int P[MAXN], int L[MAXN], int nr)  {
      int k;

  // Nếu nút ở phần đầu tiên, thì P[node] = 1
  // Nếu nút ở đầu của 1 phần, thì P[node] = T[node]
  // Trường hợp còn lại, P[node] = P[T[node]]
  if (L[node] < nr)
    P[node] = 1;
  else
    if(!(L[node] % nr))
      P[node] = T[node];
    else
      P[node] = P[T[node]];

  // DFS xuống các con
  for each son k of node
    dfs(k, T, N, P, L, nr);
}
```

## Template 5 - Thuật toán $< O(N),O(\sqrt N) >$

```cpp
int LCA(int T[MAXN], int P[MAXN], int L[MAXN], int x, int y)
{
  // Nếu còn nút ở phần tiếp theo không phải là tổ tiên của cả x và y,
  // ta nhảy lên phần tiếp theo. Đoạn này cũng tương tự như thuật toán
  // <O(1), O(N)> nhưng thay vì nhảy từng nút, ta nhảy từng đoạn.
  while (P[x] != P[y])
    if (L[x] > L[y])
      x = P[x];
    else
      y = P[y];

  // Giờ x và y ở cùng phần. Ta tìm LCA giống như thuật <O(1), O(N)>
  while (x != y)
    if (L[x] > L[y])
      x = T[x];
    else
      y = T[y];
    return x;
}
```

## Template 6 - Thuật toán $< O(NlogN),O(logN) >$

```cpp
void process3(int N, int T[MAXN], int P[MAXN][LOGMAXN])
{
  int i, j;

  // Khởi tạo
  for (i = 0; i < N; i++)
    for (j = 0; 1 << j < N; j++)
      P[i][j] = -1;

  // Khởi tạo cha thứ 2^0 = 1 của mỗi nút
  for (i = 0; i < N; i++)
    P[i][0] = T[i];

  // Quy hoạch động
  for (j = 1; 1 << j < N; j++)
    for (i = 0; i < N; i++)
      if (P[i][j - 1] != -1)
        P[i][j] = P[P[i][j - 1]][j - 1];
}
```

## Template 7 - Từ RMQ đến LCA

```cpp
void computeTree(int A[MAXN], int N, int T[MAXN])  {
      int st[MAXN], i, k, top = -1;

  // Bắt đầu với stack rỗng
  // Ở bước thứ i ta đẩy i và stack
  for (i = 0; i < N; i++)
  {
    //Tìm vị trí của phần tử đầu tiên nhỏ hơn hoặc bằng A[i] trong stack
    k = top;
    while (k >= 0 && A[st[k]] > A[i])
      k--;

    // Chỉnh sửa cây theo mô tả ở trên
    if (k != -1)
      T[i] = st[k];
    if (k < top)
      T[st[k + 1]] = i;

    // Đẩy i vào stack rồi xóa các phần tử lớn hơn A[i]
    st[++k] = i;
    top = k;
  }
  // Phần tử đầu tiên trong stack là gốc cây nên nó không có cha
  T[st[0]] = -1;
}
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/translate/topcoder/Range-Minimum-Query-and-Lowest-Common-Ancestor>)
- [Mở bản Markdown offline](<../../Đồ thị dạng cây/Bài toán RMQ & Bài toán LCA (Dịch).md>)

Các tên bài toán hoặc bộ bài tập được nhắc trong nội dung:

- `Trong bài viết này, tác giả sẽ giới thiệu với bạn 2 bài toán cơ bản: Bài toán`
- `RMQ và bài toán LCA, cũng như mối liên hệ giữa 2 bài toán này.`
- `Bài toán $RMQ$ phát sinh khi giải bài toán LCA chỉ là trường hợp đặc biệt của`
- `bài toán RMQ tổng quát, do ta có điều kiện $\|A[i]-A[i-1]\|=1$ với mọi $i\in`
- `toán $RMQ$ này là bài toán RMQ thu hẹp. Trong 1 số tài liệu còn được gọi là bài`
- `tốt hơn cho bài toán RMQ thu hẹp.`

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
