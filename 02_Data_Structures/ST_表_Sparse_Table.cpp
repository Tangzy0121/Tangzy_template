// ============================================================
// Category: 数据结构 (Data Structures)
// Template: ST 表 (Sparse Table)
// Description: ST 表 (Sparse Table)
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


template <typename T, class F>
struct SparseTable {
  int n;
  vector<vector<T>> mat;
  F func;
  SparseTable(const vector<T> &a, F f) : func(f) {
    n = static_cast<int>(a.size());
    int max_log = bit_width(uint64_t(n));
    mat.resize(max_log);
    mat[0] = a;
    for (int j = 1; j < max_log; j++) {
      mat[j].resize(n - (1 << j) + 1);
      for (int i = 0; i <= n - (1 << j); i++) {
        mat[j][i] = func(mat[j - 1][i], mat[j - 1][i + (1 << (j - 1))]);
      }
    }
  }
  T query(int from, int to) const {
    int lg = bit_width(uint64_t(to - from)) - 1;
    return func(mat[lg][from], mat[lg][to - (1 << lg)]);
  }
};
