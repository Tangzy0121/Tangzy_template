// ============================================================
// Category: 数据结构 (Data Structures)
// Template: Splay
// Description: 含懒标记的 Splay 树, 支持区间修改、翻转、查询等。每次操作后 splay 到根保证均摊 O(log n)。 
// ============================================================

#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>

using f32 = double;
using u32 = uint32_t;
using i64 = int64_t;
using u64 = uint64_t;
using f64 = double;
using f80 = long double;
using f128 = __float128;
using i128 = __int128_t;
using u128 = __uint128_t;

using namespace std;


template<typename Info, bool WithLazy = false, typename Tag = int>
struct Splay {
  struct Node {
    Info info;
    int ch[2], fa, sz;
    Tag tag;
  };
  vector<Node> nodes; int root = 0, tot = 0;
  Splay(int maxn) : nodes(maxn + 2) {}
  int newNode(const Info &v) {
    int p = ++tot;
    nodes[p].info = v;
    nodes[p].sz = 1;
    return p;
  }
  void push_up(int p) { nodes[p].sz = nodes[nodes[p].ch[0]].sz + nodes[nodes[p].ch[1]].sz + 1; }
  void apply(int p, const Tag &t) {
    nodes[p].info.apply(t);
    nodes[p].tag += t;
  }
  void push_down(int p) {
    if (nodes[p].tag != Tag()) {
      if (nodes[p].ch[0]) apply(nodes[p].ch[0], nodes[p].tag);
      if (nodes[p].ch[1]) apply(nodes[p].ch[1], nodes[p].tag);
      nodes[p].tag = Tag();
    }
  }
  void rotate(int x) {
    int y = nodes[x].fa, z = nodes[y].fa, k = (nodes[y].ch[1] == x);
    if (z) nodes[z].ch[nodes[z].ch[1] == y] = x; nodes[x].fa = z;
    nodes[y].ch[k] = nodes[x].ch[k ^ 1]; if (nodes[x].ch[k ^ 1]) nodes[nodes[x].ch[k ^ 1]].fa = y;
    nodes[x].ch[k ^ 1] = y; nodes[y].fa = x; push_up(y); push_up(x);
  }
  void splay(int x, int goal = 0) {
    for (int f; (f = nodes[x].fa) != goal; rotate(x))
    if (nodes[f].fa != goal) rotate((nodes[f].ch[0] == x) ^ (nodes[nodes[f].fa].ch[0] == f) ? x : f);
    if (!goal) root = x;
  }
  int kth(int k) { int p = root;
    while (true) { push_down(p); int lsz = nodes[nodes[p].ch[0]].sz;
      if (k <= lsz) p = nodes[p].ch[0];
      else if (k == lsz + 1) {
        splay(p);
        return p;
      }
      else {
        k -= lsz + 1;
        p = nodes[p].ch[1];
      }
    }
  }
  // 在 k 后插入区间 [l, r] 通过 build 建立平衡 BST 后 merge
  int build(const vector<Info> &a, int l, int r) {
    if (l > r) return 0;
    int mid = (l + r) >> 1, p = newNode(a[mid]);
    nodes[p].ch[0] = build(a, l, mid - 1); if (nodes[p].ch[0]) nodes[nodes[p].ch[0]].fa = p;
    nodes[p].ch[1] = build(a, mid + 1, r); if (nodes[p].ch[1]) nodes[nodes[p].ch[1]].fa = p;
    push_up(p); return p;
  }
  void insert(int k, const vector<Info> &a) {
    int t = build(a, 0, a.size() - 1);
    int l = kth(k), r = kth(k + 1); splay(l); splay(r, l);
    nodes[r].ch[0] = t; nodes[t].fa = r; push_up(r); push_up(l);
  }
  void update(int l, int r, const Tag &t) { // [l, r] 闭区间
    int L = kth(l), R = kth(r + 2); splay(L); splay(R, L);
    apply(nodes[R].ch[0], t); push_up(R); push_up(L);
  }
  Info query(int l, int r) {
    int L = kth(l), R = kth(r + 2); splay(L); splay(R, L);
    return nodes[nodes[R].ch[0]].info;
  }
};
