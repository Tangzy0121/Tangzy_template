// ============================================================
// Category: 数据结构 (Data Structures)
// Template: 树状数组 (Fenwick Tree / BIT) - 二维区间修改区间查询 (2D Range BIT)
// Description: 树状数组 (Fenwick Tree / BIT) - 二维区间修改区间查询 (2D Range BIT)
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
struct FenwickRange2D {
  Fenwick2D<T> t1, t2, t3, t4;
  FenwickRange2D(int n, int m) : t1(n, m), t2(n, m), t3(n, m), t4(n, m) {}
  void add(int x, int y, T v) {
    t1.update(x, y, v); t2.update(x, y, v * x);
    t3.update(x, y, v * y); t4.update(x, y, v * x * y);
  }
  void add(int x1, int y1, int x2, int y2, T v) {
    add(x1, y1, v); add(x2 + 1, y1, -v);
    add(x1, y2 + 1, -v); add(x2 + 1, y2 + 1, v);
  }
  T preSum(int x, int y) {
    return t1.query(x, y) * (x + 1) * (y + 1) - t2.query(x, y) * (y + 1)
    - t3.query(x, y) * (x + 1) + t4.query(x, y);
  }
  T query(int x1, int y1, int x2, int y2) {
    return preSum(x2, y2) - preSum(x1 - 1, y2) - preSum(x2, y1 - 1) + preSum(x1 - 1, y1 - 1);
  }
};
