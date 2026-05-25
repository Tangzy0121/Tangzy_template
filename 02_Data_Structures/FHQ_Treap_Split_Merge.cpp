// ============================================================
// Category: 数据结构 (Data Structures)
// Template: FHQ Treap (Split / Merge)
// Description: FHQ Treap (Split / Merge)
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


mt19937 rnd(time(0));
template<typename Info, bool WithLazy = false, typename Tag = int>
struct FHQTreap {
  int root = 0; vector<Info> infos; vector<Tag> tags;
  vector<int> sz, ls, rs, free_list; vector<unsigned> pri;
  int allocate(const Info &x) {
    int p = free_list.back(); free_list.pop_back();
    infos[p] = x; pri[p] = rnd(); sz[p] = 1; ls[p] = rs[p] = 0;
    if constexpr (WithLazy) tags[p] = Tag();
    return p;
  }
  void push_up(int p) { sz[p] = sz[ls[p]] + sz[rs[p]] + 1; }
  void apply(int p, const Tag &t) {
    infos[p].apply(t);
    if constexpr (WithLazy) tags[p] += t;
  }
  void push_down(int p) {
    if (ls[p]) apply(ls[p], tags[p]);
    if (rs[p]) apply(rs[p], tags[p]);
    tags[p] = Tag();
  }
  int merge(int p, int q) {
    if (!p || !q) return p | q;
    if (pri[p] < pri[q]) {
      if constexpr (WithLazy) push_down(p);
      rs[p] = merge(rs[p], q);
      push_up(p);
      return p;
    }
    else {
      if constexpr (WithLazy) push_down(q);
      ls[q] = merge(p, ls[q]);
      push_up(q);
      return q;
    }
  }
  pair<int, int> split_kth(int p, int k) { // 前 k 个在左
    if (!p) return {0, 0};
    if constexpr (WithLazy) push_down(p);
    if (k <= sz[ls[p]]) {
      auto [l, r] = split_kth(ls[p], k);
      ls[p] = r;
      push_up(p);
      return {l, p};
    }
    else {
      auto [l, r] = split_kth(rs[p], k - sz[ls[p]] - 1);
      rs[p] = l;
      push_up(p);
      return {p, r};
    }
  }
  pair<int, vector<int>> build_cartesian(const vector<Info> &a) {
    int n = a.size(); vector<int> nodes(n), stk(n + 1); int top = 0;
    for (int i = 0; i < n; i++) {
      nodes[i] = allocate(a[i]);
      while (top && pri[nodes[i]] < pri[stk[top]]) ls[nodes[i]] = stk[top--];
      if (top) rs[stk[top]] = nodes[i];
      stk[++top] = nodes[i];
    }
    auto init = [&](auto &self, int p) -> void { if (!p) return;
    self(self, ls[p]); self(self, rs[p]); push_up(p); };
    init(init, stk[1]);
    return {stk[1], nodes};
  }
  void insert(int k, const Info &x) {
    auto [l, r] = split_kth(root, k);
    root = merge(merge(l, allocate(x)), r);
  }
  void update_range(int l, int r, const Tag &t) {
    auto [a, bc] = split_kth(root, l - 1); auto [b, c] = split_kth(bc, r - l + 1);
    apply(b, t); root = merge(a, merge(b, c));
  }
  Info query_range(int l, int r) {
    auto [a, bc] = split_kth(root, l - 1); auto [b, c] = split_kth(bc, r - l + 1);
    Info res = infos[b]; root = merge(a, merge(b, c)); return res;
  }
  void erase_range(int l, int r) {
    auto [a, bc] = split_kth(root, l - 1); auto [b, c] = split_kth(bc, r - l + 1); root = merge(a, c);
  }
  FHQTreap(int maxn) : infos(maxn + 1), sz(maxn + 1), ls(maxn + 1), rs(maxn + 1), pri(maxn + 1), free_list(maxn) {
    if constexpr (WithLazy) tags.resize(maxn + 1);
    iota(free_list.begin(), free_list.end(), 1);
  }
};
