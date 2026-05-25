// ============================================================
// Category: 数据结构 (Data Structures)
// Template: 树状数组 (Fenwick Tree / BIT) - 区间修改区间查询 (1D Range BIT)
// Description: 树状数组 (Fenwick Tree / BIT) - 区间修改区间查询 (1D Range BIT)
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


template <typename T>
struct RangeAdder {
  int n; Fenwick<T> t1, t2;
  RangeAdder(int n) : n(n), t1(n + 1), t2(n + 1) {}
  void add(int l, int r, T v) {
    t1.add(l, v); t1.add(r + 1, -v);
    t2.add(l, v * l); t2.add(r + 1, -v * (r + 1));
  }
  T preSum(int i) { return t1.sum(i) * (i + 1) - t2.sum(i); }
  T query(int l, int r) { return preSum(r) - preSum(l - 1); }
};
