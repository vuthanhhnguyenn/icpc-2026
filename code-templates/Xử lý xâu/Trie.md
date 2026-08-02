---
title: "Trie"
category: "Xử lý xâu"
source: "https://wiki.vnoi.info/algo/string/trie"
source_markdown: ../../Xử lý xâu/Trie.md
code_blocks: 11
---

# Trie

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Cài đặt bằng mảng

```cpp
const int NUMBEROFNODES = ...;
struct Trie{
    struct Node{
        int child[26];
        int exist, cnt;
    } nodes[NUMBEROFNODES];

    int cur; // Hiện trong trie đang có bao nhiêu đỉnh
    Trie() : cur(0) { // Tạo nút gốc cho Trie là đỉnh 0 khi khởi tạo Trie
        memset(nodes[0].child, -1, sizeof(nodes[cur].child));
        nodes[0].exist = nodes[0].cnt = 0;
    };

    int new_node() { // Tạo và trả về giá trị của đỉnh mới được tạo ra
        cur++;
        memset(nodes[cur].child, -1, sizeof(nodes[cur].child));
        nodes[cur].exist = nodes[cur].cnt = 0;
        return cur;
    }

    void add_string(string s) {
        int pos = 0;
        for (auto f : s) {
            int c = f - 'a';
            if (nodes[pos].child[c] == -1) { // Nếu cạnh tương ứng chữ cái c
                                             // chưa tồn tại thì ta tạo ra đỉnh mới
                nodes[pos].child[c] = new_node();
            }
            pos = nodes[pos].child[c];
            nodes[pos].cnt++; // Có thêm một xâu trong trie có tiền tố
                              // là xâu được thể hiện bằng đỉnh hiện tại
        }
        nodes[pos].exist++; // Đã tìm được đỉnh tương ứng với xâu s,
                            // ta tăng biến exist của đỉnh lên 1
    }

    bool delete_string_recursive(int pos, string& s, int i) { // Trả về liệu đỉnh pos
                                                              // có bị xóa đi hay không
        if (i != (int)s.size()) { // Nếu chưa đến đỉnh tương ứng với xâu s
                                  // thì tiếp tục đệ quy xuống dưới
            int c = s[i] - 'a';
            bool isChildDeleted = delete_string_recursive(nodes[pos].child[c], s, i + 1);
            if (isChildDeleted) nodes[pos].child[c] = -1; // Nếu đỉnh con tương ứng bị xóa thì
                                                          // ta gán lại đỉnh tương ứng bằng -1
        }
        else nodes[pos].exist--; // Nếu đã đến đỉnh tương ứng với xâu s
                                 // thì ta giảm biến exist của đỉnh đi 1

        if (pos != 0) { // Nếu đỉnh đang xét không phải gốc thì ta giảm biến cnt của đỉnh đi 1
                        // và kiểm tra đỉnh có bị xóa đi hay không
                        // Đỉnh bị xóa nếu không còn xâu nào đi qua nó, nói cách khác là
                        // không còn xâu nào có tiền tố là xâu được thể hiện bởi đỉnh pos
            nodes[pos].cnt--;
            if (nodes[pos].cnt == 0) return true;
        }
        return false;
    }

    void delete_string(string s) {
        if (find_string(s) == false) return; // Kiểm tra xâu s có trong
                                             // trie hay không
        delete_string_recursive(0, s, 0); // Gọi hàm đệ quy xóa xâu s khỏi trie
    }

    bool find_string(string s) {
        int pos = 0;
        for (auto f : s) {
            int c = f - 'a';
            if (nodes[pos].child[c] == -1) return false;
            pos = nodes[pos].child[c];
        }
        return (nodes[pos].exist != 0); // Kiểm tra có xâu nào
                                        // kết thúc tại đỉnh này hay không
    }
};
```

## Template 2 - Cài đặt bằng con trỏ

```cpp
struct Trie{
    struct Node{
        Node* child[26];
        int exist, cnt;

        Node() {
            for (int i = 0; i < 26; i++) child[i] = NULL;
            exist = cnt = 0;
        }
    };

    int cur;
    Node* root;
    Trie() : cur(0) {
        root = new Node();
    };

    void add_string(string s) {
        Node* p = root;
        for (auto f : s) {
            int c = f - 'a';
            if (p->child[c] == NULL) p->child[c] = new Node();

            p = p->child[c];
            p->cnt++;
        }
        p->exist++;
    }

    bool delete_string_recursive(Node* p, string& s, int i) {
        if (i != (int)s.size()) {
            int c = s[i] - 'a';
            bool isChildDeleted = delete_string_recursive(p->child[c], s, i + 1);
            if (isChildDeleted) p->child[c] = NULL;
        }
        else p->exist--;

        if (p != root) {
            p->cnt--;
            if (p->cnt == 0) {
                delete(p); // Khác với cài đặt bằng mảng,
                           // ta có thể thực sự xóa đỉnh này đi
                return true;
            }
        }
        return false;
    }

    void delete_string(string s) {
        if (find_string(s) == false) return;

        delete_string_recursive(root, s, 0);
    }

    bool find_string(string s) {
        Node* p = root;
        for (auto f : s) {
            int c = f - 'a';
            if (p->child[c] == NULL) return false;
            p = p->child[c];
        }
        return (p->exist != 0);
    }
};
```

## Template 3 - Trie nhị phân

```cpp
const int NUMBEROFNODES = ...;
const int LG = ...;
struct Trie{
    struct Node{
        int child[2];
        int exist, cnt;
    } nodes[NUMBEROFNODES];

    int cur;
    Trie() : cur(0) {
        memset(nodes[0].child, -1, sizeof(nodes[cur].child));
        nodes[0].exist = nodes[0].cnt = 0;
    };

    int new_node() {
        cur++;
        memset(nodes[cur].child, -1, sizeof(nodes[cur].child));
        nodes[cur].exist = nodes[cur].cnt = 0;
        return cur;
    }

    void add_number(int x) {
        int pos = 0;
        for (int i = LG; i >= 0; i--) {
            int c = (x >> i) & 1;
            if (nodes[pos].child[c] == -1) nodes[pos].child[c] = new_node();
            pos = nodes[pos].child[c];
            nodes[pos].cnt++;
        }
        nodes[pos].exist++;
    }

    void delete_number(int x) {
        if (find_number(x) == false) return;
        int pos = 0;
        for (int i = LG; i >= 0; i--) {
            int c = (x >> i) & 1;

            int tmp = nodes[pos].child[c];
            nodes[tmp].cnt--;
            if (nodes[tmp].cnt == 0) {
                nodes[pos].child[c] = -1;
                return;
            }

            pos = tmp;
        }
        nodes[pos].exist--;
    }

    bool find_number(int x) {
        int pos = 0;
        for (int i = LG; i >= 0; i--) {
            int c = (x & (1 << i) ? 1 : 0);
            if (nodes[pos].child[c] == -1) return false;
            pos = nodes[pos].child[c];
        }
        return (nodes[pos].exist != 0);
    }
};
```

## Template 4 - Lời giải

```cpp
void dfs(int pos, string& current_string, vector<string>& res) {
    for (int i = 1; i <= nodes[pos].exist; i++) res.push_back(current_string);

    for (int i = 0; i < 26; i++) if (nodes[pos].child[i] != -1) {
        current_string += char(i + 'a');
        dfs(nodes[pos].child[i], current_string, res);
        current_string.pop_back();
    }
}

vector<string> sort_strings() {
    vector<string> res;
    string current_string = "";
    dfs(0, current_string, res);
    return res;
}
```

## Template 5 - Lời giải

```cpp
string find_kth_string(int k) {
    int pos = 0;
    string res = "";

    while (true) {
        if (nodes[pos].exist >= k) break;
        k -= nodes[pos].exist;

        for (int i = 0; i < 26; i++) if (nodes[pos].child[i] != -1) {
            int nxt = nodes[pos].child[i];
            if (nodes[nxt].cnt >= k) {
                res += char(i + 'a');
                pos = nxt;
                break;
            }
            k -= nodes[nxt].cnt;
        }
    }

    return res;
}
```

## Template 6 - Lời giải

```cpp
int query(int x) {
    int pos = 0, res = 0;
    for (int i = LG; i >= 0; i--) {
        int c = (x >> i) & 1;

        if (nodes[pos].child[c ^ 1] != -1) {
            res += (1ll << i);
            pos = nodes[pos].child[c ^ 1];
        }
        else {
            pos = nodes[pos].child[c];
        }
    }
    return res;
}
```

## Template 7 - Lời giải

```cpp
#include <bits/stdc++.h>
using namespace std;

const int LG = 18;
const int INF = 1e9;
struct Trie{
    struct Node{
        Node* child[2];
        int mn;

        Node() {
            for (int i = 0; i < 2; i++) child[i] = NULL;
            mn = INF;
        }
    };

    int cur;
    Node* root;
    Trie() : cur(0) {
        root = new Node();
    };

    void add_number(int x) {
        Node* p = root;
        for (int i = LG; i >= 0; i--) {
            int c = (x >> i) & 1;
            if (p->child[c] == NULL) p->child[c] = new Node();

            p = p->child[c];
            p->mn = min(p->mn, x);
        }
    }

    int query(int x, int val) {
        Node* p = root;
        int res = 0;
        for (int i = LG; i >= 0; i--) {
            int c = (x >> i) & 1;
            if (p->child[c ^ 1] != NULL && p->child[c ^ 1]->mn <= val) {
                res += ((c ^ 1) << i);
                p = p->child[c ^ 1];
            }
            else {
                if (p->child[c] == NULL || p->child[c]->mn > val) return -1;
                p = p->child[c];
                res += (c << i);
            }
        }
        return res;
    }
};

const int N = 1e5;
Trie tries[N + 5];
vector<int> d[N + 5];

signed main() {

    ios_base::sync_with_stdio(false); cin.tie(NULL); cout.tie(NULL);

    for (int i = 1; i <= N; i++) {
        for (int j = i; j <= N; j += i) d[j].push_back(i);
    }

    int q;
    cin >> q;
    while (q--) {
        int t;
        cin >> t;

        if (t == 1) {
            int u;
            cin >> u;
            for (auto x : d[u]) tries[x].add_number(u);
        }
        else {
            int x, k, s;
            cin >> x >> k >> s;

            if (x % k != 0) cout << "-1\n";
            else cout << tries[k].query(x, s - x) << "\n";
        }
    }

}
```

## Template 8 - Lời giải

```cpp
#include <bits/stdc++.h>

using namespace std;

const int NUMBEROFNODES = 5400005;
const int LG = 18;
struct Trie{
    struct Node{
        int child[2];
        int cnt;
    } nodes[NUMBEROFNODES];

    int cur;
    Trie() : cur(0) {
        memset(nodes[0].child, -1, sizeof(nodes[cur].child));
        nodes[0].cnt = 0;
    };

    int new_node() {
        cur++;
        memset(nodes[cur].child, -1, sizeof(nodes[cur].child));
        nodes[cur].cnt = 0;
        return cur;
    }

    void add_number(int x) {
        int pos = 0;
        for (int i = LG; i >= 0; i--) {
            int c = (x >> i) & 1;
            if (nodes[pos].child[c] == -1) nodes[pos].child[c] = new_node();
            pos = nodes[pos].child[c];
            nodes[pos].cnt++;
        }
    }

    int query(int x) {
        int pos = 0, res = 0;
        for (int i = LG; i >= 0; i--) {
            int c = (x >> i) & 1;

            if (nodes[pos].child[c] != -1 && nodes[nodes[pos].child[c]].cnt == (1 << i)) {
                pos = nodes[pos].child[c ^ 1];
                res += (1 << i);
            }
            else pos = nodes[pos].child[c];

            if (pos == -1) break;
        }
        return res;
    }
};

signed main() {

    ios_base::sync_with_stdio(false); cin.tie(NULL); cout.tie(NULL);

    int n, m;
    cin >> n >> m;

    Trie trie;
    vector<int> v;
    for (int i = 1; i <= n; i++) {
        int x; cin >> x;
        v.push_back(x);
    }

    sort(v.begin(), v.end());
    v.erase(unique(v.begin(), v.end()), v.end());
    for (auto x : v) trie.add_number(x);

    int cur_xor = 0;
    while (m--) {
        int x; cin >> x;
        cur_xor ^= x;
        cout << trie.query(cur_xor) << "\n";
    }

}
```

## Template 9 - Lời giải

```cpp
#include <bits/stdc++.h>

#define ll long long

using namespace std;

ll sqr(ll x) {
    return x * x;
}

struct Trie{
    struct Node{
        Node* child[26][26];
        int cnt;

        Node() {
            for (int i = 0; i < 26; i++)
                for (int j = 0; j < 26; j++) child[i][j] = NULL;
            cnt = 0;
        }
    };

    Node* root;
    Trie() {
        root = new Node();
    };

    void add_string(string s) {
        Node* p = root;
        int n = (int)s.size();
        for (int i = 0; i < n; i++) {
            int c1 = s[i] - 'a';
            int c2 = s[n - i - 1] - 'a';

            if (p->child[c1][c2] == NULL) p->child[c1][c2] = new Node();
            p = p->child[c1][c2];
            p->cnt++;
        }
    }

    ll solve(Node* p, int depth) {
        ll res = (p == root ? 0 : (ll)(p->cnt / 2) * (sqr(depth) - sqr(depth - 1)));
        for (int c1 = 0; c1 < 26; c1++) {
            for (int c2 = 0; c2 < 26; c2++) if (p->child[c1][c2] != NULL) {
                res += solve(p->child[c1][c2], depth + 1);
            }
        }
        return res;
    }
};

signed main() {

    ios_base::sync_with_stdio(false); cin.tie(NULL); cout.tie(NULL);

    int t;
    cin >> t;
    while (t--) {
        Trie trie;
        int n;
        cin >> n;

        for (int i = 1; i <= n; i++) {
            string s;
            cin >> s;
            trie.add_string(s);
        }

        cout << trie.solve(trie.root, 0) << "\n";
    }

}
```

## Template 10 - Lời giải

```cpp
#include <bits/stdc++.h>

using namespace std;

int get_val(char f) {
    if (f == 'A') return 0;
    if (f == 'G') return 1;
    if (f == 'C') return 2;
    return 3;
}

char get_char(int x) {
    if (x == 0) return 'A';
    if (x == 1) return 'G';
    if (x == 2) return 'C';
    return 'U';
}

const int NUMBEROFNODES = 2e6 + 5;
const int INF = 1e9;
struct Trie{
    struct Node{
        int child[4];
        int l, r;
        int exist;
    } nodes[numberOfNodes];

    int cur;
    Trie() : cur(0) {
        memset(nodes[0].child, -1, sizeof(nodes[cur].child));
        nodes[0].l = INF; nodes[0].r = -INF;
        nodes[0].exist = 0;
    };

    int new_node() {
        cur++;
        memset(nodes[cur].child, -1, sizeof(nodes[cur].child));
        nodes[cur].l = INF; nodes[cur].r = -INF;
        nodes[cur].exist = 0;
        return cur;
    }

    void add_string(string s, int id) {
        int pos = 0;
        for (auto f : s) {
            int c = get_val(f);
            if (nodes[pos].child[c] == -1) nodes[pos].child[c] = new_node();
            pos = nodes[pos].child[c];

            nodes[pos].l = min(nodes[pos].l, id);
            nodes[pos].r = max(nodes[pos].r, id);
        }
        nodes[pos].exist++;
    }

    pair<int, int> get_range(string s) {
        int pos = 0;
        for (auto f : s) {
            int c = get_val(f);
            if (nodes[pos].child[c] == -1) return {-1, -1};
            pos = nodes[pos].child[c];
        }
        return {nodes[pos].l, nodes[pos].r};
    }

    void dfs(int pos, string& current_string, vector<string>& res) {
        for (int i = 1; i <= nodes[pos].exist; i++) res.push_back(current_string);

        for (int i = 0; i < 4; i++) if (nodes[pos].child[i] != -1) {
            current_string += get_char(i);
            dfs(nodes[pos].child[i], current_string, res);
            current_string.pop_back();
        }
    }

    vector<string> sort_strings() {
        vector<string> res;
        string current_string = "";
        dfs(0, current_string, res);
        return res;
    }
};

struct ReversedTrie{
    struct Node{
        int child[4];
        vector<int> ids;
    } nodes[NUMBEROFNODES];

    int cur;
    ReversedTrie() : cur(0) {
        memset(nodes[0].child, -1, sizeof(nodes[cur].child));
        nodes[0].ids.clear();
    };

    int new_node() {
        cur++;
        memset(nodes[cur].child, -1, sizeof(nodes[cur].child));
        nodes[cur].ids.clear();
        return cur;
    }

    void add_string(string s, int id) {
        reverse(s.begin(), s.end());
        int pos = 0;
        for (auto f : s) {
            int c = get_val(f);
            if (nodes[pos].child[c] == -1) nodes[pos].child[c] = new_node();
            pos = nodes[pos].child[c];
            nodes[pos].ids.push_back(id);
        }
    }

    int query(string s, pair<int, int> range) {
        reverse(s.begin(), s.end());
        int pos = 0;
        for (auto f : s) {
            int c = get_val(f);
            if (nodes[pos].child[c] == -1) return 0;
            pos = nodes[pos].child[c];
        }

        int l = lower_bound(nodes[pos].ids.begin(), nodes[pos].ids.end(), range.first) - nodes[pos].ids.begin();
        int r = upper_bound(nodes[pos].ids.begin(), nodes[pos].ids.end(), range.second) - nodes[pos].ids.begin() - 1;

        return r - l + 1;
    }
};

vector<string> sort_strings(vector<string> v) {
    Trie list;
    for (auto s : v) list.add_string(s, -1);
    return list.sort_strings();
}

signed main() {

    ios_base::sync_with_stdio(false); cin.tie(NULL); cout.tie(NULL);

    int n, m;
    cin >> n >> m;

    vector<string> v;
    for (int i = 1; i <= n; i++) {
        string s;
        cin >> s;
        v.push_back(s);
    }
    v = sort_strings(v);

    Trie trie1;
    ReversedTrie trie2;
    for (int i = 1; i <= n; i++) {
        trie1.add_string(v[i - 1], i);
        trie2.add_string(v[i - 1], i);
    }

    while (m--) {
        string p, q;
        cin >> p >> q;

        pair<int, int> range = trie1.get_range(p);
        if (range.first == -1) cout << "0\n";
        else cout << trie2.query(q, range) << "\n";
    }

}
```

## Template 11 - Lời giải

```cpp
#include <bits/stdc++.h>

#define ll long long

using namespace std;

const int MOD = 998244353;
void add(int& a, int b) {
    if ((a += b) >= MOD) a -= MOD;
}

const int NUMBEROFNODES = 18000005;
const int LG = 60;
struct Trie{
    struct Node{
        int child[2];
        int sum;
    } nodes[NUMBEROFNODES];

    int cur;
    Trie() : cur(0) {
        memset(nodes[0].child, -1, sizeof(nodes[cur].child));
        nodes[0].sum = 0;
    };

    int new_node() {
        cur++;
        memset(nodes[cur].child, -1, sizeof(nodes[cur].child));
        nodes[cur].sum = 0;
        return cur;
    }

    void add_value(ll x, int val) {
        int pos = 0;
        for (int i = LG; i >= 0; i--) {
            int c = (x >> i) & 1;
            if (nodes[pos].child[c] == -1) nodes[pos].child[c] = new_node();
            pos = nodes[pos].child[c];
            add(nodes[pos].sum, val);
        }
    }

    int query(ll x, ll k) {
        int pos = 0, res = 0;
        for (int i = LG; i >= 0; i--) {
            int c1 = (x >> i) & 1;
            int c2 = (k >> i) & 1;

            if (c2 == 1) {
                if (nodes[pos].child[c1 ^ 1] == -1) break;
                pos = nodes[pos].child[c1 ^ 1];
            }
            else {
                if (nodes[pos].child[c1 ^ 1] != -1) add(res, nodes[nodes[pos].child[c1 ^ 1]].sum);
                if (nodes[pos].child[c1] == -1) break;
                pos = nodes[pos].child[c1];
            }

            if (i == 0) add(res, nodes[pos].sum);
        }
        return res;
    }
};

const int N = 3e5 + 5;
int n;
ll k;
ll a[N];

signed main() {

    ios_base::sync_with_stdio(false); cin.tie(NULL); cout.tie(NULL);

    cin >> n >> k;
    for (int i = 1; i <= n; i++) cin >> a[i];
    sort(a + 1, a + n + 1);

    Trie trie;

    int res = n;
    for (int i = 1; i <= n; i++) {
        int val = trie.query(a[i], k);
        trie.add_value(a[i], val + 1);
        add(res, val);
    }
    cout << res;

}
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/algo/string/trie>)
- [Mở bản Markdown offline](<../../Xử lý xâu/Trie.md>)

Các tên bài toán hoặc bộ bài tập được nhắc trong nội dung:

- `VNOJ Tag Problem List`

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
