// ============================================================
// Category: 数据结构 (Data Structures)
// Template: 可持久化线段树 (主席树)
// Description: 可持久化线段树 (主席树)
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


struct PersistentSegTree {
  struct Node { int lc, rc, cnt; };
  vector<Node> nodes; vector<int> roots; int n;
  PersistentSegTree(int n_) : n(n_), roots(1) { nodes.push_back({0, 0, 0}); }
  void insert(int pre, int &cur, int l, int r, int val) {
    cur = nodes.size(); nodes.push_back(nodes[pre]); nodes[cur].cnt++;
    if (l == r) return;
    int mid = (l + r) >> 1;
    if (val <= mid) insert(nodes[pre].lc, nodes[cur].lc, l, mid, val);
    else insert(nodes[pre].rc, nodes[cur].rc, mid + 1, r, val);
  }
  int kth(int pre, int cur, int l, int r, int k) {
    if (l == r) return l;
    int mid = (l + r) >> 1;
    int left = nodes[nodes[cur].lc].cnt - nodes[nodes[pre].lc].cnt;
    if (k <= left) return kth(nodes[pre].lc, nodes[cur].lc, l, mid, k);
    return kth(nodes[pre].rc, nodes[cur].rc, mid + 1, r, k - left);
  }
};
