// ============================================================
// Category: 数据结构 (Data Structures)
// Template: 树套树 (BIT + 动态开点线段树)
// Description: 树套树 (BIT + 动态开点线段树)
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


struct SegNode { int l, r, sum; SegNode *ls, *rs;
  SegNode(int l_, int r_) : l(l_), r(r_), sum(0), ls(nullptr), rs(nullptr) {}
  void add(int p, int v) {
    sum += v; if (l == r) return;
    int m = (l + r) >> 1;
    if (p <= m) {
      if (!ls) ls = new SegNode(l, m);
      ls->add(p, v);
    }
    else {
      if (!rs) rs = new SegNode(m + 1, r);
      rs->add(p, v);
    }
  }
};
struct FenwickSegTree {
  int n, mx; vector<SegNode*> roots;
  FenwickSegTree(int n_, int mx_) : n(n_), mx(mx_), roots(n + 1) {
    for (int i = 0; i <= n; i++) roots[i] = new SegNode(0, mx);
  }
  void update(int i, int pos, int delta) {
    for (; i <= n; i += i & -i) roots[i]->add(pos, delta);
  }
  int kth(int l, int r, int k) {
    vector<SegNode*> add_roots, sub_roots;
    for (int i = r; i; i -= i & -i) add_roots.push_back(roots[i]);
    for (int i = l - 1; i; i -= i & -i) sub_roots.push_back(roots[i]);
    int L = 0, R = mx;
    while (L < R) {
      int m = (L + R) >> 1, left_sum = 0;
      for (auto p : add_roots) left_sum += (p->ls ? p->ls->sum : 0);
      for (auto p : sub_roots) left_sum -= (p->ls ? p->ls->sum : 0);
      if (left_sum >= k) {
        for (auto &p : add_roots) p = p->ls ? p->ls : new SegNode(L, m);
        for (auto &p : sub_roots) p = p->ls ? p->ls : new SegNode(L, m);
        R = m;
      }
      else {
        k -= left_sum;
        for (auto &p : add_roots) p = p->rs ? p->rs : new SegNode(m + 1, R);
        for (auto &p : sub_roots) p = p->rs ? p->rs : new SegNode(m + 1, R);
        L = m + 1;
      }
    }
    return L;
  }
  int rank(int l, int r, int v) { // < v 的个数
    int res = 0;
    auto query = [&](int i) {
      for (; i; i -= i & -i) { /* 查询 roots[i] 中 < v 的计数 */ }
    };
    return 0; // 简化, 实际需在 SegNode 实现 range_query(0, v-1)
  }
  int prev(int l, int r, int v) {
    int rk = rank(l, r, v);
    return rk == 0 ? -1 : kth(l, r, rk);
  }
  int next(int l, int r, int v) {
    int rk = rank(l, r, v + 1);
    return rk > r - l + 1 ? -1 : kth(l, r, rk);
  }
};
