// ============================================================
// Category: 数据结构 (Data Structures)
// Template: 线段树 (Segment Tree) - 懒标记线段树 (区间修改)
// Description: 线段树 (Segment Tree) - 懒标记线段树 (区间修改)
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


template<class Info, class Tag>
struct LazySegmentTree {
  int n; vector<Info> info; vector<Tag> tag;
  LazySegmentTree() : n(0) {}
  LazySegmentTree(int n_, Info v_ = Info()) { init(n_, v_); }
  template<class T> LazySegmentTree(vector<T> init_) { init(init_); }
  void init(int n_, Info v_ = Info()) { init(vector(n_, v_)); }
  template<class T> void init(vector<T> init_) {
    n = init_.size(); info.assign(4 << std::__lg(n), Info()); tag.assign(4 << std::__lg(n), Tag());
    function<void(int, int, int)> build = [&](int p, int l, int r) {
      if (r - l == 1) {
        info[p] = init_[l];
        return;
      }
      int m = (l + r) / 2; build(2 * p, l, m); build(2 * p + 1, m, r); pull(p);
    };
    build(1, 0, n);
  }
  void pull(int p) { info[p] = info[2 * p] + info[2 * p + 1]; }
  void apply(int p, const Tag &v) {
    info[p].apply(v);
    tag[p].apply(v);
  }
  void push(int p) {
    apply(2 * p, tag[p]);
    apply(2 * p + 1, tag[p]);
    tag[p] = Tag();
  }
  void modify(int p, int l, int r, int x, const Info &v) {
    if (r - l == 1) {
      info[p] = v;
      return;
    }
    int m = (l + r) / 2; push(p);
    if (x < m) modify(2 * p, l, m, x, v); else modify(2 * p + 1, m, r, x, v);
    pull(p);
  }
  void modify(int p, const Info &v) { modify(1, 0, n, p, v); }
  Info rangeQuery(int p, int l, int r, int x, int y) {
    if (l >= y || r <= x) return Info();
    if (l >= x && r <= y) return info[p];
    int m = (l + r) / 2; push(p);
    return rangeQuery(2 * p, l, m, x, y) + rangeQuery(2 * p + 1, m, r, x, y);
  }
  Info rangeQuery(int l, int r) { return rangeQuery(1, 0, n, l, r); }
  void rangeApply(int p, int l, int r, int x, int y, const Tag &v) {
    if (l >= y || r <= x) return;
    if (l >= x && r <= y) {
      apply(p, v);
      return;
    }
    int m = (l + r) / 2; push(p);
    rangeApply(2 * p, l, m, x, y, v); rangeApply(2 * p + 1, m, r, x, y, v);
    pull(p);
  }
  void rangeApply(int l, int r, const Tag &v) { rangeApply(1, 0, n, l, r, v); }
  template<class F>
  int findFirst(int p, int l, int r, int x, int y, F &&pred) {
    if (l >= y || r <= x || (l >= x && r <= y && !pred(info[p]))) return -1;
    if (r - l == 1) return l;
    int m = (l + r) / 2; push(p);
    int res = findFirst(2 * p, l, m, x, y, forward<F>(pred));
    if (res == -1) res = findFirst(2 * p + 1, m, r, x, y, forward<F>(pred));
    return res;
  }
  template<class F> int findFirst(int l, int r, F &&pred) { return findFirst(1, 0, n, l, r, forward<F>(pred)); }
  template<class F>
  int findLast(int p, int l, int r, int x, int y, F &&pred) {
    if (l >= y || r <= x || (l >= x && r <= y && !pred(info[p]))) return -1;
    if (r - l == 1) return l;
    int m = (l + r) / 2; push(p);
    int res = findLast(2 * p + 1, m, r, x, y, forward<F>(pred));
    if (res == -1) res = findLast(2 * p, l, m, x, y, forward<F>(pred));
    return res;
  }
  template<class F> int findLast(int l, int r, F &&pred) { return findLast(1, 0, n, l, r, forward<F>(pred)); }
};
