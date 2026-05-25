// ============================================================
// Category: 数据结构 (Data Structures)
// Template: 二维 ST 表
// Description: 矩形 RMQ, 预处理 O(nm log n log m), 查询 O(1)。 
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


template<typename T, auto Func = [](T a, T b) { return max(a, b); }>
struct SparseTable2D {
  int n, m, logn, logm; vector<vector<vector<vector<T>>>> st;
  SparseTable2D(const vector<vector<T>> &a) : n(a.size()), m(a[0].size()),
  logn(__lg(n) + 1), logm(__lg(m) + 1),
  st(logn, vector<vector<vector<T>>>(logm, vector<vector<T>>(n, vector<T>(m)))) {
    for (int i = 0; i < n; i++) for (int j = 0; j < m; j++) st[0][0][i][j] = a[i][j];
    for (int ki = 0; ki < logn; ki++) for (int kj = 0; kj < logm; kj++) {
      if (ki == 0 && kj == 0) continue;
      for (int i = 0; i + (1<<ki) <= n; i++) for (int j = 0; j + (1<<kj) <= m; j++) {
        if (ki) st[ki][kj][i][j] = Func(st[ki-1][kj][i][j], st[ki-1][kj][i+(1<<(ki-1))][j]);
        else st[ki][kj][i][j] = Func(st[ki][kj-1][i][j], st[ki][kj-1][i][j+(1<<(kj-1))]);
      }
    }
  }
  T query(int x1, int y1, int x2, int y2) { // 闭区间
    int ki = __lg(x2 - x1 + 1), kj = __lg(y2 - y1 + 1);
    T r1 = Func(st[ki][kj][x1][y1], st[ki][kj][x2-(1<<ki)+1][y1]);
    T r2 = Func(st[ki][kj][x1][y2-(1<<kj)+1], st[ki][kj][x2-(1<<ki)+1][y2-(1<<kj)+1]);
    return Func(r1, r2);
  }
};
