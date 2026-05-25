// ============================================================
// Category: 数据结构 (Data Structures)
// Template: 0/1 线段树 (Binary Segment Tree)
// Description: 0/1 线段树 (Binary Segment Tree)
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


struct Seg01 {
  struct Node {
    int ones, state;
    bool flip;
  };
  int n; vector<Node> tr;
  Seg01(int n_) : n(n_), tr(4 * n + 5) { build(1, 1, n); }
  void build(int o, int l, int r) {
    tr[o].state = -1; if (l == r) return;
    int m = (l + r) >> 1; build(o<<1, l, m); build(o<<1|1, m+1, r);
  }
  void apply(int o, int l, int r) {
    tr[o].state = -tr[o].state;
    tr[o].ones = (r - l + 1) - tr[o].ones;
    tr[o].flip ^= 1;
  }
  void push(int o, int l, int r) {
    if (tr[o].flip) {
      int m = (l + r) >> 1;
      apply(o<<1, l, m);
      apply(o<<1|1, m+1, r);
      tr[o].flip = 0;
    }
  }
  void pull(int o) {
    if (tr[o<<1].state == tr[o<<1|1].state) tr[o].state = tr[o<<1].state;
    else tr[o].state = 0;
    tr[o].ones = tr[o<<1].ones + tr[o<<1|1].ones;
  }
  void flip(int o, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) {
      apply(o, l, r);
      return;
    }
    push(o, l, r); int m = (l + r) >> 1;
    if (ql <= m) flip(o<<1, l, m, ql, qr);
    if (qr > m)  flip(o<<1|1, m+1, r, ql, qr);
    pull(o);
  }
  int next0(int o, int l, int r, int ql) {
    if (tr[o].state < 0 || r < ql) return -1;
    if (l == r) return l;
    push(o, l, r); int m = (l + r) >> 1;
    int left = next0(o<<1, l, m, ql);
    return left != -1 ? left : next0(o<<1|1, m+1, r, ql);
  }
  int next1(int o, int l, int r, int ql) {
    if (tr[o].state > 0 || r < ql) return -1;
    if (l == r) return l;
    push(o, l, r); int m = (l + r) >> 1;
    int left = next1(o<<1, l, m, ql);
    return left != -1 ? left : next1(o<<1|1, m+1, r, ql);
  }
  int kth1(int o, int l, int r, int &k) {
    if (l == r) return l;
    push(o, l, r); int m = (l + r) >> 1;
    if (k <= tr[o<<1].ones) return kth1(o<<1, l, m, k);
    k -= tr[o<<1].ones; return kth1(o<<1|1, m+1, r, k);
  }
  int ones(int o, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) return tr[o].ones;
    push(o, l, r); int m = (l + r) >> 1, res = 0;
    if (ql <= m) res += ones(o<<1, l, m, ql, qr);
    if (qr > m)  res += ones(o<<1|1, m+1, r, ql, qr);
    return res;
  }
  void add(int i) { /* flip(1,1,n, i, next0(1,1,n,i)) */ }
  void sub(int i) { /* flip(1,1,n, i, next1(1,1,n,i)) */ }
};
