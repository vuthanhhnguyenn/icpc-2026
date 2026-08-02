---
title: "Chia để trị Chen Danqi"
category: "Tối ưu hoá"
source: "https://wiki.vnoi.info/algo/basic/chen-danqi-dnc"
source_markdown: ../../Tối ưu hoá/Chia để trị Chen Danqi.md
code_blocks: 10
---

# Chia để trị Chen Danqi

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Cài Đặt

```cpp
struct point {
    int x, y, z, i;
    // Ta lưu lại i là vị trí cập nhật các điểm
};

struct cmp {
    bool operator() (point a, point b) {
        if (a.x != b.x) return a.x > b.x;
        if (a.y != b.y) return a.y < b.y;
        if (a.z != b.z) return a.z < b.z;
        return a.i < b.i;
    }
};
```

## Template 2 - Cài Đặt

```cpp
vector<point> v;

void dnc(int l, int r) {
    if (l == r) return;

    int m = (l + r) >> 1; 
    int lptr = l, rptr = m + 1;
    
    dnc(l, m); dnc(m + 1, r); // Thực hiện trên 2 khoảng
    
    vector<point> tmp; // Mảng lưu lại đoạn [l..r] sau khi sort theo y
    vector<int> revert; // Mảng lưu lại những vị trí đã cập nhật để đảo ngược sau khi kết thúc phần Kết hợp

    while (lptr <= m && rptr <= r) {
        if (v[lptr].y > v[rptr].y) {
            // Cập nhật ctdl
            revert.push_back(v[lptr].z); 
            tmp.push_back(v[lptr++]);
        }
        else {
            // Truy vấn ctdl
            tmp.push_back(v[rptr++]);
        }
    }

    while (lptr <= m) {
        tmp.push_back(v[lptr++]);
    }

    while (rptr <= r) {
        // Truy vấn ctdl 
        tmp.push_back(v[rptr++]);
    }

    // Cập nhật lại phần vừa sort
    for (int i = l; i <= r; i++) v[i] = tmp[i-l]; 

    // Đảo ngược phần đã cập nhật để reset lại ctdl
    for (int i : revert) {
        // ...
    }
}
```

## Template 3 - Cài Đặt

```cpp
void dnc(int l, int r) {
    if (l == r) return;

    int m = (l + r) >> 1;
    int lptr = l, rptr = m + 1;

    dnc(l, m); dnc(m + 1, r); // Thực hiện trên 2 khoảng

    vector<point> tmp; // Mảng lưu lại đoạn [l..r] sau khi sort theo y
    vector<int> revert; // Mảng lưu lại những vị trí đã cập nhật để đảo ngược sau khi kết thúc phần Kết hợp

    for (int rptr = m+1; rptr <= r; rptr++) {
        for (; lptr <= m && v[lptr].y <= a[rptr].y; lptr++) {
            // Cập nhật ctdl
            revert.push_back(v[lptr].z);
            tmp.push_back(v[lptr]);
        }
        // Truy vấn ctdl
        tmp.push_back(v[rptr]);
    }
    
    // lptr có thể khác m, nhưng ta không cần cập nhật nữa vì không còn truy vấn
    for (; lptr <= m; lptr++) {
        tmp.push_back(v[lptr]); // Không cần cập nhật ctdl do không còn truy vấn
    }
    
    // Đảo ngược phần đã cập nhật để reset lại ctdl
    for (int i : revert) {
        // ...
    }
}
```

## Template 4 - Lời Giải

```cpp
struct point { int x, y, z, i; };

struct cmp {
    bool operator() (point a, point b) {
        return a.x > b.x;
        // Ở bài toán này, ta có thể thấy do phép so sánh là <,
        // việc thực hiện sort cho y, z và i không quan trọng
        // nếu ta đã sort đúng cho x.
    }
};
```

## Template 5 - Lời Giải

```cpp
for (int i = 1; i <= n; i++) {
    v.push_back({x[i], y[i], z[i], i});
    sortX.push_back(x[i]); sortY.push_back(y[i]); sortZ.push_back(z[i]);
}

sort(sortX.begin(),sortX.end());
sort(sortY.begin(),sortY.end());
sort(sortZ.begin(),sortZ.end());

for (point& u : v) {
    u.x = lower_bound(sortX.begin(),sortX.end(),u.x) - sortX.begin() + 1;
    u.y = lower_bound(sortY.begin(),sortY.end(),u.y) - sortY.begin() + 1;
    u.z = lower_bound(sortZ.begin(),sortZ.end(),u.z) - sortZ.begin() + 1;
}
```

## Template 6 - Lời Giải

```cpp
const maxN = 1e5 + 5;

// TEMPLATE Fenwick Tree
// luu y day la fenwick tree nguoc, ham get se lay tong tu (u -> maxn)
long long bit[maxN];

void upd(ll u, ll v) {
    while (u) {
        bit[u] += v; 
        u -= (u&(-u));
    }
}

ll get(ll u) {
    ll sum = 0; 
    while (u < mxn) {
        sum += bit[u];
        u += (u&(-u));
    } 
    return sum;
}

bool ans[maxN];

vector<point> v;

void dnc(int l, int r) {
    if (l == r) return;

    int m = (l + r) >> 1; 
    int lptr = l, rptr = m + 1;

    dnc(l, m); dnc(m + 1, r);
    vector<point> tmp; 
    vector<int> revert;

    while (lptr <= m && rptr <= r) {
        if (v[lptr].y > v[rptr].y) {
            upd(v[lptr].z,1); // Cập nhật lên Fenwick Tree
            revert.push_back(v[lptr].z); // Lưu lại vị trí vừa cập nhật để đảo ngược
            tmp.push_back(v[lptr++]); // Vị trí mới sau khi Merge Sort
        }
        else {
            ans[v[rptr].i] |= get(v[rptr].z + 1); // Kiểm tra xem có phần tử nào thỏa mãn không
            tmp.push_back(v[rptr++]);
        }
    }

    while (lptr <= m) {
        tmp.push_back(v[lptr++]);
    }

    while (rptr <= r) {
        ans[v[rptr].i] |= get(v[rptr].z + 1); 
        tmp.push_back(v[rptr++]);
    }

    for (int i = l; i <= r; i++) v[i] = tmp[i-l];

    for (int i : revert) upd(i,-1);
}
```

## Template 7 - Lời Giải

```cpp
struct point {long long x, y, z, v, i;};
// v = 1 là điểm của học sinh
// v = 0 là điểm yêu cầu của giáo sư

struct cmp {
    bool operator() (point a, point b) {
        if (a.x != b.x) return a.x > b.x;
        return a.v > b.v;
        // Đây là thứ cần lưu ý đã được nói ở phía trên, 
        // việc ta sort ưu tiên theo v để đảm bảo rằng khi 
        // xét đến một giáo sư thì ta đã xét hết tất cả những điểm
        // của học sinh để tránh sót những điểm thỏa mà chưa được 
        // xét tới do phép so sánh được sử dụng trong bài là <=
    }
};
```

## Template 8 - Lời Giải

```cpp
vector<long long> sortX, sortY, sortZ;

for (int i = 0; i < n; i++) {
    int a, b; cin >> a >> b;
    v.push_back({a,b,a+b,1,i});
    sortX.push_back(a); sortY.push_back(b); sortZ.push_back(a+b);
}

for (int i = n; i < n+mm; i++) {
    long long a, b, c; cin >> a >> b >> c;
    v.push_back({a,b,c,0,i});
    sortX.push_back(a); sortY.push_back(b); sortZ.push_back(c);
}

sort(sortX.begin(),sortX.end());
sort(sortY.begin(),sortY.end());
sort(sortZ.begin(),sortZ.end());

for (point& i : v) {
    i.x = lower_bound(sortX.begin(),sortX.end(),i.x)-sortX.begin()+1;
    i.y = lower_bound(sortY.begin(),sortY.end(),i.y)-sortY.begin()+1;
    i.z = lower_bound(sortZ.begin(),sortZ.end(),i.z)-sortZ.begin()+1;
}
```

## Template 9 - Lời Giải

```cpp
// fenwick tree duoc su dung trong bai la fenwick tree nguoc, 
// ham get lay tong tu (u->mxn)
vector<point> v;
long long n, mm, ans[mxn];

void cdq(int l, int r) {
    if (l+1 == r) return;
    
    int m = (r+l)>>1;
    
    cdq(l,m); cdq(m,r);
    
    int lptr = l, rptr = m;
    vector<pair<int, int>> record; 
    vector<point> tmp;
    
    while (lptr < m && rptr < r) {
        if (v[lptr].y >= v[rptr].y) {
            bit.upd(v[lptr].z,v[lptr].v); 
            record.push_back({v[lptr].z,v[lptr].v}); 
            tmp.push_back(v[lptr++]);
        }
        else {
            ans[v[rptr].i] += bit.get(v[rptr].z);
            tmp.push_back(v[rptr++]);
        }
    }
    
    while (lptr < m) tmp.push_back(v[lptr++]);
    
    while (rptr < r) {
        ans[v[rptr].i] += bit.get(v[rptr].z); 
        tmp.push_back(v[rptr++]);
    }
    
    for (int i = l; i < r; i++) v[i] = tmp[i-l];
    
    for (pair<int, int> i : record) bit.upd(i.fi,-i.se);
    
    record.clear(); tmp.clear();
}
```

## Template 10 - Lời Giải

```cpp
#include <bits/stdc++.h>
using namespace std;
#define fi first
#define se second
const int mxn = 1e5+7;

int n, l, w, l_i[mxn]; 
long long w_i[mxn];
vector<vector<pair<int,int>>> g(mxn);

int sz[mxn];
bool del[mxn];

// template tìm centroid và kích thước subtree
    
void dfs_sz(int u, int v) {} // kích thước
    
int dfs_ctr(int u, int v, int szx) {} // tìm centroid

// điểm và sort dùng trong CDQ
struct point {
    int x, y, z, v, i; 
    
    point() {x = -mod;}
    
    point(int xx, long long yy, int zz, int vv, int ii) {
        x = xx; y = yy; z = zz; v = vv; i = ii;
    }
};
    
struct cmp {
    bool operator() (point a, point b) {
        if (a.x != b.x) return a.x < b.x;
        return a.v > b.v;
    }
};

// template BIT / Fenwick Tree
int bit[mxn];
long long ans[2];
    
void upd(int u, int v) {
    while (u < mxn) {
        bit[u] += v; 
        u += (u&(-u));
    }
}
                   
int get(int u) {
    int sum = 0; 
                   
    while (u) {
        sum += bit[u]; 
        u -= (u&(-u));
    } 
                   
    return sum;
}

// template CDQ
vector<point> v;
    
void cdq(int l_l, int r) {
    if (l_l == r) return;
    
    int m = (r+l_l)>>1; int a = l_l, b = m+1;
    
    cdq(l_l,m); cdq(m+1,r);
    
    vector<point> tmp; vector<pair<int,int>> revert;
    
    while (a <= m && b <= r) {
        if (v[a].y <= v[b].y) {
            if (v[a].v) {
                upd(v[a].z,v[a].v); 
                revert.push_back({v[a].z,v[a].v}); 
            }
            tmp.push_back(v[a++]);
        }
        else {
            if (v[b].i) ans[v[b].i] += get(v[b].z-1); 
            tmp.push_back(v[b++]);
        }
    }
                            
    while (a <= m) tmp.push_back(v[a++]);
    
    while (b <= r) {
        if (v[b].i) ans[v[b].i] += get(v[b].z-1); 
        tmp.push_back(v[b++]);
    }
                 
    for (int i = l_l; i <= r; i++) v[i] = tmp[i-l_l];
    
    for (pair<int,int> i : revert) upd(i.fi,-i.se);
}

// hàm dfs để tính độ dài và tổng trọng số từ gốc đến 1 đỉnh
void dfs_l_w(int u, int vv) {
    for (pair<int,int> i : g[u]) {
        if (i.fi != vv && !del[i.fi]) {
            l_i[i.fi] = l_i[u]+1;
            w_i[i.fi] = w_i[u]+i.se;
    
            dfs_l_w(i.fi,u);
        }
    }
}

// hàm thêm 1 subtree khi Centroid Decomposition
void add(int u, int vv, int time) {
    if (l_i[u] <= l && w_i[u] <= w) {
        ans[1]++; // thêm điểm vào CDQ
        v.push_back({l_i[u],w_i[u],time,1,0}); // điểm này để các điểm khác đếm
        v.push_back({l-l_i[u],w-w_i[u],time,0,1}); // điểm này dùng để đếm các điểm khác
    }
    for (pair<int,int> i : g[u]) {
        if (i.fi != vv && !del[i.fi]) {
            add(i.fi,u,time);
        }
    }
}

// hàm cập nhật đáp án khi Centroid Decomposition
void upd(int u) {
    l_i[u] = w_i[u] = 0; 
    
    dfs_l_w(u,u); 
    
    v.clear(); v = {point()};
    
    int cnt = 2;
    // for qua các subtree có cạnh nối trực tiếp với centroid đang xét
    for (pair<int,int> i : g[u]) {
        if (!del[i.fi]) {
            add(i.fi,u,cnt);
            cnt++;
        }
    }
    
    if (v.size() == 1) return;
    
    sort(v.begin(),v.end(),cmp()); // sort theo 1 chiều để thực hiện CDQ
    
    cdq(1,(int)v.size()-1);
}

// hàm thực hiện Centroid Decomposition
void solve(int u) {
    dfs_sz(u,u); 
    
    int n_root = dfs_ctr(u,u,sz[u]);
    
    upd(n_root); 
    
    del[n_root] = 1;
    
    for (pair<int,int> i : g[n_root]) {
        if (!del[i.fi]) solve(i.fi);
    }
}

signed main() {
    ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    
    cin >> n >> l >> w;
    
    for (int i = 2; i <= n; i++) {
        int a, b; 
        cin >> a >> b;
        g[a].push_back({i,b}); 
        g[i].push_back({a,b});
    }
    
    solve(1);
    
    cout << ans[1];
}
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/algo/basic/chen-danqi-dnc>)
- [Mở bản Markdown offline](<../../Tối ưu hoá/Chia để trị Chen Danqi.md>)

Các tên bài toán hoặc bộ bài tập được nhắc trong nội dung:

- `Ta có thể viết bài toán này lại thành $C(x) = xA(x)B(x)$ với hệ số bậc $k$ của`
- `điều kiện tương tự bài toán nền tảng (hệ số của $f(x)$ sẽ có sau khi có hệ số`
- `chung cho các bài toán.`
- `VNOJ - icpc23 regional i.`
- `Codeforces - 1093E.`
- `MarisaOJ - 564 (Bài toán này có cách sử dụng CDQ đặc biệt ở thứ tự sort).`
- `Atcoder - abc213 H (CDQ Convolution).`

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
