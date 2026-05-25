// ============================================================
// Category: 数据结构 (Data Structures)
// Template: 树状数组 (Fenwick Tree / BIT) - 二维树状数组 (2D BIT)
// Description: 树状数组 (Fenwick Tree / BIT) - 二维树状数组 (2D BIT)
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
struct Fenwick2D {
  int n, m; vector<vector<T>> data;
  Fenwick2D(int n, int m) : n(n), m(m), data(n + 1, vector<T>(m + 1)) {}
  void update(int x, int y, T v) {
    for (int i = x; i <= n; i += i & -i)
    for (int j = y; j <= m; j += j & -j) data[i][j] += v;
  }
  T query(int x, int y) {
    T res{};
    for (int i = x; i > 0; i -= i & -i)
    for (int j = y; j > 0; j -= j & -j) res += data[i][j];
    return res;
  }
  T query(int x1, int y1, int x2, int y2) {
    return query(x2, y2) - query(x1 - 1, y2) - query(x2, y1 - 1) + query(x1 - 1, y1 - 1);
  }
};
