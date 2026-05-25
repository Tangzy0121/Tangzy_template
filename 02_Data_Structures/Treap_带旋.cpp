// ============================================================
// Category: 数据结构 (Data Structures)
// Template: Treap (带旋)
// Description: Treap (带旋)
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
template<typename T>
struct Treap {
  int tp = 0, root = 0; vector<T> v; vector<int> ls, rs, cnt, sz; vector<unsigned> pri;
  void push_up(int p) { sz[p] = cnt[p] + sz[ls[p]] + sz[rs[p]]; }
  void rotate_right(int &p) {
    tie(p, ls[p], rs[ls[p]]) = tuple(ls[p], rs[ls[p]], p);
    push_up(rs[p]); push_up(p);
  }
  void rotate_left(int &p) {
    tie(p, rs[p], ls[rs[p]]) = tuple(rs[p], ls[rs[p]], p);
    push_up(ls[p]); push_up(p);
  }
  int new_node(const T &x) {
    int p = ++tp;
    pri[p] = rnd();
    v[p] = x;
    cnt[p] = sz[p] = 1;
    return p;
  }
  void insert(int &p, const T &x) {
    if (!p) {
      p = new_node(x);
      return;
    }
    if (x == v[p]) {
      cnt[p]++;
      sz[p]++;
    }
    else if (x < v[p]) {
      insert(ls[p], x);
      if (pri[ls[p]] < pri[p]) rotate_right(p);
      push_up(p);
    }
    else {
      insert(rs[p], x);
      if (pri[rs[p]] < pri[p]) rotate_left(p);
      push_up(p);
    }
  }
  void erase(int &p, const T &x) {
    if (!p) return;
    if (x > v[p]) {
      erase(rs[p], x);
      push_up(p);
    }
    else if (x < v[p]) {
      erase(ls[p], x);
      push_up(p);
    }
    else if (cnt[p] > 1) {
      cnt[p]--;
      sz[p]--;
    }
    else if (ls[p] && rs[p]) {
      if (pri[ls[p]] < pri[rs[p]]) {
        rotate_right(p);
        erase(rs[p], x);
      }
      else {
        rotate_left(p);
        erase(ls[p], x);
      }
      push_up(p);
    }
    else { p = ls[p] | rs[p]; }
  }
  int less(int p, const T &x) { // < x 的个数
    if (!p) return 0;
    if (x == v[p]) return sz[ls[p]];
    if (x < v[p]) return less(ls[p], x);
    return sz[ls[p]] + cnt[p] + less(rs[p], x);
  }
  T get_kth(int p, int k) { // 第 k 小, k 从 1 开始
    if (k <= sz[ls[p]]) return get_kth(ls[p], k);
    if (k <= sz[ls[p]] + cnt[p]) return v[p];
    return get_kth(rs[p], k - sz[ls[p]] - cnt[p]);
  }
  Treap(int maxn) : v(maxn + 1), ls(maxn + 1), rs(maxn + 1), cnt(maxn + 1), sz(maxn + 1), pri(maxn + 1) {}
  void insert(const T &x) { insert(root, x); }
  void erase(const T &x) { erase(root, x); }
  int less(const T &x) { return less(root, x); }
  T get_kth(int k) { return get_kth(root, k); }
};
