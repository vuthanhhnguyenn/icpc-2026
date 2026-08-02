# Template bổ sung: các hàm C++ thường gặp trong CP

Các file trong thư mục này là template độc lập, bổ sung cho những trường hợp bài Wiki chưa có một bản hàm/lớp dùng lại rõ ràng. Tất cả đều nằm trong namespace `vnoi_extra` để tránh đụng tên.

## Danh sách

| File | Nội dung | Độ phức tạp chính |
|---|---|---|
| `01_binary_exponentiation.hpp` | `mod_pow(a, e, mod)` | `O(log e)` |
| `02_matrix_power.hpp` | nhân ma trận, lũy thừa ma trận | `O(k^3 log e)` |
| `03_euler_trail.hpp` | chu trình Euler có hướng và vô hướng | `O(V + E)` |
| `04_dsu.hpp` | DSU, union by size, path compression | gần `O(1)` mỗi thao tác |
| `05_dijkstra.hpp` | đường đi ngắn nhất trọng số không âm | `O((V+E) log V)` |
| `06_topological_sort.hpp` | topo sort và phát hiện chu trình | `O(V + E)` |
| `07_lca_binary_lifting.hpp` | LCA bằng binary lifting | tiền xử lý `O(V log V)`, truy vấn `O(log V)` |
| `08_dinic_maxflow.hpp` | Dinic max flow | tùy cấu trúc mạng |
| `09_coordinate_compression.hpp` | nén tọa độ generic | `O(n log n)` |
| `10_number_theory.hpp` | Euclid mở rộng, nghịch đảo modulo | `O(log max(a,b))` |

## Cách dùng nhanh

```cpp
#include "bo-sung/01_binary_exponentiation.hpp"

long long answer = vnoi_extra::mod_pow(2, n, MOD);
```

```cpp
#include "bo-sung/03_euler_trail.hpp"

std::vector<std::pair<int, int>> edges = {{0, 1}, {1, 2}, {2, 0}};
std::vector<int> cycle = vnoi_extra::euler_directed(3, edges, 0);
```

## Liên hệ với bài Wiki

- Lũy thừa nhị phân: [a^b mod c](<../../Số học/a^b mod c - Lũy thừa nhị phân.md>)
- Nhân ma trận: [Nhân ma trận](<../../Đại số - Giải tích/Nhân ma trận.md>)
- Chu trình Euler: [Đường đi - Chu trình Euler](<../../Đồ thị chung/Đường đi - Chu trình Euler.md>)
- DSU: [Disjoint Set Union](<../../Đồ thị chung/Disjoint Set Union (DSU).md>)
- Dijkstra: [Phần 1: DFS trên DAG; thuật toán Dijkstra](<../../Đồ thị chung/Phần 1： DFS trên DAG; thuật toán Dijkstra.md>)
- LCA: [Lowest Common Ancestor](<../../Đồ thị dạng cây/Lowest Common Ancestor (LCA).md>)
- Max flow: [Bài toán Luồng cực đại trên mạng](<../../Đồ thị chung/Bài toán Luồng cực đại trên mạng.md>)
- Nén tọa độ: [Rời rạc hoá (nén số)](<../../Các kỹ thuật cơ bản/Rời rạc hoá (nén số).md>)
- Nghịch đảo modulo: [Nghịch đảo modulo](<../../Số học/Nghịch đảo modulo.md>)

Các file là hàm/lớp dùng lại, không có `main()`. Cần tự điều chỉnh kiểu số, chỉ số đỉnh và phép modulo theo đề bài.
