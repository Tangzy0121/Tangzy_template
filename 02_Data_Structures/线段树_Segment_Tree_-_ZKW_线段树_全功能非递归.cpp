// ============================================================
// Category: 数据结构 (Data Structures)
// Template: 线段树 (Segment Tree) - ZKW 线段树 (全功能非递归)
// Description: 线段树 (Segment Tree) - ZKW 线段树 (全功能非递归)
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


template<typename Node, bool WithLazy = false, typename Tag = int>
struct SegTree {
  void push_up(int p) { nodes[p] = nodes[p << 1] + nodes[p << 1 | 1]; }
  void push_down(int p) {
    apply(p << 1, tag[p]);
    apply(p << 1 | 1, tag[p]);
    tag[p] = Tag();
  }
  void apply(int p, const Tag &tag) {
    if constexpr (WithLazy) if (p < n) tag[p] = tag[p] + tag;
    nodes[p].apply(tag);
  }
  public:
  int _n, n, logn; vector<Node> nodes; conditional_t<WithLazy, vector<Tag>, nullptr_t> tag;
  seg_tree(int n) : seg_tree(vector<Node>(n + 1)) {}
  seg_tree(const vector<Node> &v) : _n(v.size()), n(1 << (__lg(v.size() - 1) + 1)) {
    logn = __lg(n); nodes.resize(n << 1);
    if constexpr (WithLazy) tag.resize(n);
    for (size_t i = 0; i < v.size(); i ++) nodes[i + n] = v[i];
    for (int i = n - 1; i > 0; i --) push_up(i);
  }
  void insert(int p, const Node& x) {
    p += n; if constexpr (WithLazy) for (int i = logn; i >= 1; i --) push_down(p >> i);
    nodes[p] = x; for (p >>= 1; p >= 1; p >>= 1) push_up(p);
  }
  void update(int l, int r, const Tag& tag) {
    l += n, r += n + 1;
    if constexpr (WithLazy) for (int i = logn; i >= 1; i --) {
      if (((l >> i) << i) != l) push_down(l >> i); if (((r >> i) << i) != r) push_down((r - 1) >> i);
    }
    for (int l2 = l, r2 = r; l2 < r2; l2 >>= 1, r2 >>= 1) {
      if (l2 & 1) apply(l2 ++, tag); if (r2 & 1) apply(-- r2, tag);
    }
    for (int i = 1; i <= logn; i ++) {
      if (((l >> i) << i) != l) push_up(l >> i); if (((r >> i) << i) != r) push_up((r - 1) >> i);
    }
  }
  void force_update(int l, int r, const Tag& tag) {
    l += n, r += n + 1;
    if constexpr (WithLazy) for (int i = logn; i >= 1; i --) {
      if (((l >> i) << i) != l) push_down(l >> i); if (((r >> i) << i) != r) push_down((r - 1) >> i);
    }
    static vector<pair<int, bool>> q; q.clear();
    for (int l2 = l, r2 = r; l2 < r2; l2 >>= 1, r2 >>= 1) {
      if (l2 & 1) q.emplace_back(l2 ++, false); if (r2 & 1) q.emplace_back(-- r2, false);
    }
    for (int i = 0; i < (int)q.size(); i ++) {
      int p = q[i].first;
      if constexpr (WithLazy) {
        auto [force, to_lazy, ltag] = nodes[p].force_apply(tag);
        if (force) {
          q[i].second = true;
          push_down(p);
          q.emplace_back(p << 1, false);
          q.emplace_back(p << 1 | 1, false);
        }
        if (to_lazy && p < n) tag[p] = tag[p] + ltag;
      }
      else if (nodes[p].force_apply(tag)) {
        q[i].second = true;
        q.emplace_back(p << 1, false);
        q.emplace_back(p << 1 | 1, false);
      }
    }
    for (int i = q.size() - 1; i >= 0; i --) if (q[i].second) push_up(q[i].first);
    for (int i = 1; i <= logn; i ++) {
      if (((l >> i) << i) != l) push_up(l >> i); if (((r >> i) << i) != r) push_up((r - 1) >> i);
    }
  }
  template<typename Add, typename Rollback>
  void divide(const Add &add, const Rollback &rollback) {
    auto dfs = [&](auto &self, int p) -> void {
      int len = 1 << (logn - __lg(p)); int l = (p ^ (1 << __lg(p))) * len;
      if (add(nodes[p], p, l, l + len - 1) && p < n) {
        self(self, p << 1);
        self(self, p << 1 | 1);
      }
      rollback(nodes[p], p, l, l + len - 1);
    };
    dfs(dfs, 1);
  }
  Node query(int l, int r) {
    l += n, r += n + 1;
    if constexpr (WithLazy) for (int i = logn; i >= 1; i --) {
      if (((l >> i) << i) != l) push_down(l >> i); if (((r >> i) << i) != r) push_down((r - 1) >> i);
    }
    Node le_v, ri_v; bool le_e = true, ri_e = true;
    for (; l < r; l >>= 1, r >>= 1) {
      if (l & 1) {
        le_v = le_e ? nodes[l++] : le_v + nodes[l++];
        le_e = false;
      }
      if (r & 1) {
        ri_v = ri_e ? nodes[--r] + ri_v : nodes[--r] + ri_v;
        ri_e = false;
      }
    }
    if (le_e) return ri_v; if (ri_e) return le_v; return le_v + ri_v;
  }
  template<typename M>
  int get_last_match(int l, const M &match) {
    Node res, tmp; bool emp = true;
    auto merge = [&](Node &x) { return tmp = emp ? x : res + x; };
    auto set = [&]() {
      res = tmp;
      emp = false;
      l ++;
    }
    l += n; if constexpr (WithLazy) for (int i = logn; i >= 1; i --) push_down(l >> i);
    do {
      l >>= __builtin_ctz(l);
      if (!match(merge(nodes[l]))) {
        while (l < n) {
          if constexpr (WithLazy) push_down(l);
          l <<= 1;
          if (match(merge(nodes[l]))) set();
        }
        return l - n - 1;
      }
      set();
    } while (__builtin_popcount(l) != 1);
    return _n;
  }
  friend ostream& operator<<(ostream& os, const seg_tree& seg) {
    for (int l = 0; l <= seg.logn; l ++) {
      for (int i = 1 << l; i < 1 << (l + 1); i ++) {
        int len = 1 << (seg.logn - l); int left = (i ^ (1 << l)) * len;
        if (left < seg._n) os << '<' << left << '-' << min(left + len - 1, seg._n - 1) << ": " << seg.nodes[i] << ">, ";
      }
      os << endl;
    }
    return os;
  }
};
