// ============================================================
// Category: 数据结构 (Data Structures)
// Template: 李超线段树 (Li Chao Tree)
// Description: 李超线段树 (Li Chao Tree)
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


template<typename T>
struct LiChao {
  struct Line { T k, b; Line(T k_ = 0, T b_ = numeric_limits<T>::min() / 2) : k(k_), b(b_) {}
    T eval(T x) const { return k * x + b; }
  };
  int n, L, R; vector<Line> tr;
  LiChao(int l, int r) : L(l), R(r), n((r - l + 1) << 2), tr(n, Line()) {}
  void add_line(Line f, int p = 1, int l = 0, int r = 0) {
    if (p == 1) {
      l = L;
      r = R;
    }
    int mid = (l + r) >> 1;
    if (f.eval(mid) > tr[p].eval(mid)) swap(tr[p], f);
    if (l == r) return;
    if (f.eval(l) > tr[p].eval(l)) add_line(f, p << 1, l, mid);
    if (f.eval(r) > tr[p].eval(r)) add_line(f, p << 1 | 1, mid + 1, r);
  }
  void add_segment(Line f, int Lx, int Rx, int p = 1, int l = 0, int r = 0) {
    if (p == 1) {
      l = L;
      r = R;
    }
    if (Lx <= l && r <= Rx) {
      add_line(f, p, l, r);
      return;
    }
    int mid = (l + r) >> 1;
    if (Lx <= mid) add_segment(f, Lx, Rx, p << 1, l, mid);
    if (Rx > mid) add_segment(f, Lx, Rx, p << 1 | 1, mid + 1, r);
  }
  T query(int x, int p = 1, int l = 0, int r = 0) {
    if (p == 1) {
      l = L;
      r = R;
    }
    T res = tr[p].eval(x);
    if (l == r) return res;
    int mid = (l + r) >> 1;
    if (x <= mid) return max(res, query(x, p << 1, l, mid));
    else return max(res, query(x, p << 1 | 1, mid + 1, r));
  }
  void add_line(T k, T b) { add_line(Line(k, b)); }
};
