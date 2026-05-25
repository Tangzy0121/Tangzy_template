// ============================================================
// Category: 图论 (Graph Theory)
// Template: 线段树优化建图 (Segment Tree Graph)
// Description: 线段树优化建图 (Segment Tree Graph)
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


struct SegGraph {
  int n, offset;
  // n: 原始点数, offset: 用于区分出树和入树的乘数
  SegGraph(int _n, int offset) : n(1 << (__lg(_n - 1) + 1)), offset(offset * n) {}
  tuple<int, int, int> children(int x) {
    if (x * 2 >= n) return {x * 2 - n, x * 2 + 1 - n, offset + x};
    return {offset + x * 2, offset + x * 2 + 1, offset + x};
  }
  vector<int> get_nodes(int l, int r) {
    static vector<int> res; res.clear();
    l += n; r += n + 1;
    if (l & 1) res.push_back((l++) - n);
    if (r & 1) res.push_back((--r) - n);
    l >>= 1; r >>= 1;
    for (; l < r; l >>= 1, r >>= 1) {
      if (l & 1) res.push_back(offset + (l++));
      if (r & 1) res.push_back(offset + (--r));
    }
    return res;
  }
  pair<int, int> range(int p) {
    if (p < n) return {p, p};
    p %= n;
    int len = 1 << (__lg(n - 1) + 1 - __lg(p));
    int left = (p ^ (1 << __lg(p))) * len;
    return {left, left + len - 1};
  }
};
