---
title: "Aho-Corasick"
category: "Xử lý xâu"
source: "https://wiki.vnoi.info/algo/string/aho-corasick"
source_markdown: ../../Xử lý xâu/Aho-Corasick.md
code_blocks: 9
---

# Aho-Corasick

> Đây là các đoạn C++ được trích nguyên từ bài Wiki. Kiểm tra lại giới hạn và kiểu dữ liệu trước khi dùng trong bài mới.

## Template 1 - Xây dựng Trie

```c++
struct trie{
    struct node{
        int cnt = 0, nxt[26];
        node() {fill(nxt, nxt+26, -1);}
    };
    vector<node> g = {node()};
    void insert_string(const string &s){
        int p = 0;
        for (char c: s){
            if (g[p].nxt[c - 'a'] == -1){
                g[p].nxt[c - 'a'] = g.size();
                g.emplace_back();
            }
            p = g[p].nxt[c - 'a'];
        }
        g[p].cnt++;
    }
};
```

## Template 2 - Xây dựng Trie

```c++
vector<int> prefix_function(const string &s){
    vector<int> pi(s.size());
    for (int i=1, p=0; i<s.size(); i++){
        while (p && s[p] != s[i])
            p = pi[p-1];
        p = pi[i] = p + (s[p] == s[i]);
    }
    return pi;
}

void print_matches(const string &s, const string &t){
    vector<int> pi = prefix_function(s);
    for (int i=0, p=0; i<t.size(); i++){
        while (p && s[p] != t[i])
            p = pi[p-1];
        p += s[p] == t[i];
        if (p == s.size()) cout << i << "\n";
    }
}
```

## Template 3 - Tập tất cả $j$ được in ra ở bước thứ $i$ chính là tất cả các

```c++
struct aho_corasick{
    struct node{
        int suffix_link = -1, nxt[26];
        vector<int> leaf;
        node() {fill(nxt, nxt+26, -1);}
    };
    vector<node> g = {node()};
    void print_sindex(int p){
        for (int v = p; v != -1; v = g[v].suffix_link)
            for (int j: g[v].leaf)
                cout << j << "\n";
    }
    void print_occurences(const string &t){
        for (int i=0, p=0; i<t.size(); i++){
            while (p != -1 && g[p].nxt[t[i] - 'a'] == -1)
                p = g[p].suffix_link;
            p = p == -1 ? 0 : g[p].nxt[t[i] - 'a'];

            cout << "ENDING AT POSITION " << i << ":\n";
            print_sindex(p);
        }
    }
};
```

## Template 4 - Xây dựng liên kết hậu tố

```c++
struct aho_corasick{
    struct node{
        int suffix_link = -1, cnt = 0, nxt[26], go[26];
        node() {fill(nxt, nxt+26, -1);}
    };
    vector<node> g = {node()};
    void build_automaton(){
        for (deque<int> q = {0}; q.size(); q.pop_front()){
            int v = q.front(), suffix_link = g[v].suffix_link;
            for (int i=0; i<26; i++){
                int nxt = g[v].nxt[i], go_sf = v ? g[suffix_link].go[i] : 0;
                if (nxt == -1) g[v].go[i] = go_sf;
                else{
                    g[v].go[i] = nxt;
                    g[nxt].suffix_link = go_sf;
                    q.push_back(nxt);
                }
            }
        }
    }
};
```

## Template 5 - Cài đặt hoàn chỉnh

```c++
struct aho_corasick{
    struct node{
        int suffix_link = -1, exit_link = -1, cnt = 0, nxt[26];
        node() {fill(nxt, nxt+26, -1);}
    };
    vector<node> g = {node()};
    void insert_string(const string &s){
        int p = 0;
        for (char c: s){
            if (g[p].nxt[c - 'a'] == -1){
                g[p].nxt[c - 'a'] = g.size();
                g.emplace_back();
            }
            p = g[p].nxt[c - 'a'];
        }
        g[p].cnt++;
    }
    void build_automaton(){
        for (deque<int> q = {0}; q.size(); q.pop_front()){
            int v = q.front(), suffix_link = g[v].suffix_link;
            if (v) g[v].exit_link = g[suffix_link].cnt ? suffix_link : g[suffix_link].exit_link;
            for (int i=0; i<26; i++){
                int &nxt = g[v].nxt[i], nxt_sf = v ? g[suffix_link].nxt[i] : 0;
                if (nxt == -1) nxt = nxt_sf;
                else{
                    g[nxt].suffix_link = nxt_sf;
                    q.push_back(nxt);
                }
            }
        }
    }
};
```

## Template 6 - Giải bài toán ví dụ

```c++
#include <bits/stdc++.h>
using namespace std;

struct aho_corasick{
    struct node{
        int suffix_link = -1, exit_link = -1, nxt[128];
        vector<int> leaf;
        node() {fill(nxt, nxt+128, -1);}
    };
    vector<node> g = {node()};
    void insert_string(const string &s, int sidx){
        int p = 0;
        for (char c: s){
            if (g[p].nxt[c] == -1){
                g[p].nxt[c] = g.size();
                g.emplace_back();
            }
            p = g[p].nxt[c];
        }
        g[p].leaf.push_back(sidx);
    }
    void build_automaton(){
        for (deque<int> q = {0}; q.size(); q.pop_front()){
            int v = q.front(), suffix_link = g[v].suffix_link;
            if (v) g[v].exit_link = g[suffix_link].leaf.size() ? suffix_link : g[suffix_link].exit_link;
            for (int i=0; i<128; i++){
                int &nxt = g[v].nxt[i], nxt_sf = v ? g[suffix_link].nxt[i] : 0;
                if (nxt == -1) nxt = nxt_sf;
                else{
                    g[nxt].suffix_link = nxt_sf;
                    q.push_back(nxt);
                }
            }
        }
    }
    vector<int> get_sindex(int p){
        vector<int> a;
        for (int v = g[p].leaf.size() ? p : g[p].exit_link; v != -1; v = g[v].exit_link)
            for (int j: g[v].leaf)
                a.push_back(j);
        return a;
    }
};

signed main(){
    cin.tie(0)->sync_with_stdio(0);
    string n_line;
    while (getline(cin, n_line)){
        int n = stoi(n_line);

        vector<int> s_size(n);
        aho_corasick ac;
        for (int i=0; i<n; i++){
            string s; getline(cin, s);
            ac.insert_string(s, i);
            s_size[i] = s.size();
        }
        ac.build_automaton();

        vector<vector<int>> result(n);
        string t; getline(cin, t);
        for (int i=0, p=0; i<t.size(); i++){
            p = ac.g[p].nxt[t[i]];
            for (int j: ac.get_sindex(p))
                result[j].push_back(i - s_size[j] + 1);
        }
        
        for (const vector<int> &v: result){
            if (v.size() == 0) cout << "\n";
            else for (int i=0; i<v.size(); i++)
                cout << v[i] << " \n"[i == v.size()-1];
        }
    }
}
```

## Template 7 - Cài đặt liên kết thoát

```c++
#include <bits/stdc++.h>
using namespace std;

struct query{
    int r, k, idx, coef;
};

struct aho_corasick{
    struct node{
        int suffix_link = -1, exit_link = -1, cnt = 0, apr = 0, nxt[26];
        node() {fill(nxt, nxt+26, -1);}
    };
    vector<node> g = {node()};
    vector<int> insert_string(const string &s){
        vector<int> ptr = {0};
        for (char c: s){
            if (g[ptr.back()].nxt[c - 'a'] == -1){
                g[ptr.back()].nxt[c - 'a'] = g.size();
                g.emplace_back();
            }
            ptr.push_back(g[ptr.back()].nxt[c - 'a']);
        }
        g[ptr.back()].cnt++;
        return ptr;
    }
    void build_automaton(){
        for (deque<int> q = {0}; q.size(); q.pop_front()){
            int v = q.front(), suffix_link = g[v].suffix_link;
            if (v) g[v].exit_link = g[suffix_link].cnt ? suffix_link : g[suffix_link].exit_link;
            for (int i=0; i<26; i++){
                int &nxt = g[v].nxt[i], nxt_sf = v ? g[suffix_link].nxt[i] : 0;
                if (nxt == -1) nxt = nxt_sf;
                else{
                    g[nxt].suffix_link = nxt_sf;
                    q.push_back(nxt);
                }
            }
        }
    }
    void update(int ptr){
        for (ptr = g[ptr].cnt ? ptr : g[ptr].exit_link; ptr != -1; ptr = g[ptr].exit_link)
            g[ptr].apr++;
    }
};

signed main(){
    cin.tie(0)->sync_with_stdio(0);
    int n, q; cin >> n >> q;

    vector<string> s(n);
    for (int i=0; i<n; i++) cin >> s[i];

    aho_corasick ac;
    vector<vector<int>> ptrs(n);
    for (int i=0; i<n; i++) ptrs[i] = ac.insert_string(s[i]);
    ac.build_automaton();

    vector<query> a;
    for (int i=0; i<q; i++){
        int l, r, k; cin >> l >> r >> k;
        a.push_back({r-1, k-1, i, 1});
        if (l != 1) a.push_back({l-2, k-1, i, -1});
    }
    sort(a.begin(), a.end(), [](const query &a, const query &b){return a.r < b.r;});

    vector<int> result(q);

    int ptr_s = 0;
    for (const query &qr: a){
        for (; ptr_s <= qr.r; ptr_s++)
            for (int pos: ptrs[ptr_s])
                ac.update(pos);
        int v = ptrs[qr.k].back();
        result[qr.idx] += qr.coef * ac.g[v].apr;
    }

    for (int v: result) cout << v << "\n";
}
```

## Template 8 - Cài đặt Euler tour trên cây

```c++
#include <bits/stdc++.h>
using namespace std;

struct query{
    int r, k, idx, coef;
};

struct aho_corasick{
    struct node{
        int suffix_link = -1, exit_link = -1, cnt = 0, nxt[26];
        node() {fill(nxt, nxt+26, -1);}
    };
    vector<node> g = {node()};
    vector<int> insert_string(const string &s){
        vector<int> ptr = {0};
        for (char c: s){
            if (g[ptr.back()].nxt[c - 'a'] == -1){
                g[ptr.back()].nxt[c - 'a'] = g.size();
                g.emplace_back();
            }
            ptr.push_back(g[ptr.back()].nxt[c - 'a']);
        }
        g[ptr.back()].cnt++;
        return ptr;
    }
    void build_automaton(){
        for (deque<int> q = {0}; q.size(); q.pop_front()){
            int v = q.front(), suffix_link = g[v].suffix_link;
            if (v) g[v].exit_link = g[suffix_link].cnt ? suffix_link : g[suffix_link].exit_link;
            for (int i=0; i<26; i++){
                int &nxt = g[v].nxt[i], nxt_sf = v ? g[suffix_link].nxt[i] : 0;
                if (nxt == -1) nxt = nxt_sf;
                else{
                    g[nxt].suffix_link = nxt_sf;
                    q.push_back(nxt);
                }
            }
        }
    }
    vector<vector<int>> to_tree(){
        vector<vector<int>> tree(g.size());
        for (int i=1; i<g.size(); i++)
            tree[g[i].suffix_link].push_back(i);
        return tree;
    }
};

struct BIT{
    static const int OFFSET = 2;
    vector<int> g;
    BIT(int n): g(n + OFFSET, 0) {}
    void update(int p, int v){
        for (p += OFFSET; p < g.size(); p += p & (-p))
            g[p] += v;
    }
    int query(int p){
        int v = 0;
        for (p += OFFSET; p; p -= p & (-p))
            v += g[p];
        return v;
    }
};

void dfs(const vector<vector<int>> &g, int &tdfs, vector<int> &tin, vector<int> &tout, int v){
    tin[v] = tdfs++;
    for (int u: g[v])
        dfs(g, tdfs, tin, tout, u);
    tout[v] = tdfs-1;
}
signed main(){
    cin.tie(0)->sync_with_stdio(0);
    int n, q; cin >> n >> q;

    vector<string> s(n);
    for (int i=0; i<n; i++) cin >> s[i];

    aho_corasick ac;
    vector<vector<int>> ptrs(n);
    for (int i=0; i<n; i++) ptrs[i] = ac.insert_string(s[i]);
    ac.build_automaton();

    vector<vector<int>> g = ac.to_tree();
    vector<int> tin(g.size()), tout(g.size());
    int tdfs = 0;
    dfs(g, tdfs, tin, tout, 0);

    vector<query> a;
    for (int i=0; i<q; i++){
        int l, r, k; cin >> l >> r >> k;
        a.push_back({r-1, k-1, i, 1});
        if (l != 1) a.push_back({l-2, k-1, i, -1});
    }
    sort(a.begin(), a.end(), [](const query &a, const query &b){return a.r < b.r;});

    vector<int> result(q);
    BIT bit(g.size());

    int ptr_s = 0;
    for (const query &qr: a){
        for (; ptr_s <= qr.r; ptr_s++)
            for (int pos: ptrs[ptr_s])
                bit.update(tin[pos], 1);
        int v = ptrs[qr.k].back();
        result[qr.idx] += qr.coef * (bit.query(tout[v]) - bit.query(tin[v] - 1));
    }

    for (int v: result) cout << v << "\n";
}
```

## Template 9 - Cài đặt ý tưởng chia căn

```c++
#include <bits/stdc++.h>
using namespace std;
const int SQRT = 450;

struct query{
    int l, r, k, idx;
};

struct aho_corasick{
    struct node{
        int suffix_link = -1, exit_link = -1, cnt = 0, nxt[26];
        node() {fill(nxt, nxt+26, -1);}
    };
    vector<node> g = {node()};
    vector<int> insert_string(const string &s){
        vector<int> ptr = {0};
        for (char c: s){
            if (g[ptr.back()].nxt[c - 'a'] == -1){
                g[ptr.back()].nxt[c - 'a'] = g.size();
                g.emplace_back();
            }
            ptr.push_back(g[ptr.back()].nxt[c - 'a']);
        }
        g[ptr.back()].cnt++;
        return ptr;
    }
    void build_automaton(){
        for (deque<int> q = {0}; q.size(); q.pop_front()){
            int v = q.front(), suffix_link = g[v].suffix_link;
            if (v) g[v].exit_link = g[suffix_link].cnt ? suffix_link : g[suffix_link].exit_link;
            for (int i=0; i<26; i++){
                int &nxt = g[v].nxt[i], nxt_sf = v ? g[suffix_link].nxt[i] : 0;
                if (nxt == -1) nxt = nxt_sf;
                else{
                    g[nxt].suffix_link = nxt_sf;
                    q.push_back(nxt);
                }
            }
        }
    }
    vector<vector<int>> to_tree(){
        vector<vector<int>> tree(g.size());
        for (int i=1; i<g.size(); i++)
            tree[g[i].suffix_link].push_back(i);
        return tree;
    }
};

void dfs(const vector<vector<int>> &g, int &tdfs, vector<int> &tin, vector<int> &tout, int v){
    tin[v] = tdfs++;
    for (int u: g[v])
        dfs(g, tdfs, tin, tout, u);
    tout[v] = tdfs-1;
}
signed main(){
    cin.tie(0)->sync_with_stdio(0);
    int n, q; cin >> n >> q;

    vector<string> s(n);
    for (int i=0; i<n; i++) cin >> s[i];

    vector<int> pfs(n);
    for (int i=0; i<n; i++) pfs[i] = s[i].size();
    partial_sum(pfs.begin(), pfs.end(), pfs.begin());

    aho_corasick ac;
    vector<vector<int>> ptrs(n);
    for (int i=0; i<n; i++) ptrs[i] = ac.insert_string(s[i]);
    ac.build_automaton();

    vector<vector<int>> g = ac.to_tree();
    vector<int> tin(g.size()), tout(g.size());
    int tdfs = 0;
    dfs(g, tdfs, tin, tout, 0);

    vector<query> a(q);
    for (int i=0; i<q; i++){
        int l, r, k; cin >> l >> r >> k;
        a[i] = {l-1, r-1, k-1, i};
    }
    sort(a.begin(), a.end(), [&pfs](const query &a, const query &b) -> bool{
        int la = a.l == 0 ? 0 : pfs[a.l-1], lb = b.l == 0 ? 0 : pfs[b.l-1];
        int ra = pfs[a.r], rb = pfs[b.r];

        int block_a = la / SQRT, block_b = lb / SQRT;
        if (block_a != block_b) return block_a < block_b;
        return ra == rb ? 0 : (ra < rb) ^ (block_a % 2);
    });

    vector<int> apr(g.size()), bapr((g.size()-1) / SQRT + 1);
    auto update_string = [&ptrs, &apr, &bapr, &tin](int ptr, int coef){
        for (int pos: ptrs[ptr]){
            pos = tin[pos];
            apr[pos] += coef;
            bapr[pos/SQRT] += coef;
        }
    };

    int l = 0, r = -1;
    vector<int> result(q);
    for (const query &qr: a){
        for (; r+1 <= qr.r; r++) update_string(r+1, 1);
        for (; l-1 >= qr.l; l--) update_string(l-1, 1);

        for (; r > qr.r; r--) update_string(r, -1);
        for (; l < qr.l; l++) update_string(l, -1);

        int v = ptrs[qr.k].back();
        int &rs = result[qr.idx];
        for (int i=tin[v]; i<=tout[v];){
            if (i + SQRT > tout[v]+1 || i % SQRT) rs += apr[i], i++;
            else rs += bapr[i / SQRT], i += SQRT;
        }
    }

    for (int v: result) cout << v << "\n";
}
```

## Cách sử dụng và bài toán liên quan

- [Bài Wiki gốc](<https://wiki.vnoi.info/algo/string/aho-corasick>)
- [Mở bản Markdown offline](<../../Xử lý xâu/Aho-Corasick.md>)

Các tên bài toán hoặc bộ bài tập được nhắc trong nội dung:

- `Trước khi đi vào cách xây dựng liên kết hậu tố, ta giải một bài toán tương`
- `đương với bài toán ban đầu, như sau:`
- `Bài toán được trình bày trong phần Giới thiệu chính là bài Kattis`
- `1. Codeforces 1202E: You Are Given Some Strings...`
- `3. Codeforces 696D: Legen...`
- `o Gợi ý 1: Biến đổi bài toán về tìm đường đi qua đúng $l$ cạnh có`
- `4. Codeforces 163E: e-Goverment`
- `5. Codeforces 1207G: Indie Album`

## Ghi chú

- Các template có thể phụ thuộc vào `#include`, kiểu dữ liệu hoặc hàm hỗ trợ ở phần trước của bài.
- Không coi đoạn code trích xuất là một chương trình hoàn chỉnh nếu bài gốc chỉ minh họa một hàm.
