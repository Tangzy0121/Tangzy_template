// ============================================================
// Category: 数据结构 (Data Structures)
// Template: 动态开点线段树 (Dynamic Segment Tree)
// Description: 动态开点线段树 (Dynamic Segment Tree)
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
struct DynamicSegTree {
  int n, root = 0, sz = 0;
  vector<Info> infos; vector<Tag> tags; vector<int> left, right;
  DynamicSegTree(int n_, int q) : n(n_ + 1) {
    int m = min(512 * 1024 * 1024 / (int)(sizeof(Info) + sizeof(Tag) + 8), q * __lg(n_) * 4);
    infos.resize(m + 1); if constexpr (WithLazy) tags.resize(m + 1);
    left.resize(m + 1); right.resize(m + 1);
  }
  void apply(int p, const Tag &t) {
    infos[p].apply(t);
    if constexpr (WithLazy) tags[p] = tags[p] + t;
  }
  void push_down(int p) {
    apply(left[p], tags[p]);
    apply(right[p], tags[p]);
    tags[p] = Tag();
  }
  void push_up(int p) { infos[p] = infos[left[p]] + infos[right[p]]; }
  void new_node(int &p) {
    if (!p) { p = ++sz;
    infos[p] = Info();
    };
  }
  void insert(int &p, int l, int r, int x, const Info &v) {
    new_node(p); if (l == r) {
      infos[p] = v;
      return;
    }
    int mid = (l + r) >> 1; if constexpr (WithLazy) push_down(p);
    if (x <= mid) insert(left[p], l, mid, x, v);
    else insert(right[p], mid + 1, r, x, v);
    push_up(p);
  }
  void update(int &p, int l, int r, int L, int R, const Tag &t) {
    new_node(p); if (L <= l && r <= R) {
      apply(p, t);
      return;
    }
    int mid = (l + r) >> 1; if constexpr (WithLazy) push_down(p);
    if (L <= mid) update(left[p], l, mid, L, R, t);
    if (R > mid) update(right[p], mid + 1, r, L, R, t);
    push_up(p);
  }
  Info query(int &p, int l, int r, int L, int R) {
    new_node(p); if (L <= l && r <= R) return infos[p];
    int mid = (l + r) >> 1; if constexpr (WithLazy) push_down(p);
    if (R <= mid) return query(left[p], l, mid, L, R);
    if (L > mid) return query(right[p], mid + 1, r, L, R);
    return query(left[p], l, mid, L, R) + query(right[p], mid + 1, r, L, R);
  }
  void insert(int x, const Info &v) { insert(root, 0, n - 1, x, v); }
  void update(int l, int r, const Tag &t) { update(root, 0, n - 1, l, r, t); }
  Info query(int l, int r) { return query(root, 0, n - 1, l, r); }
};
