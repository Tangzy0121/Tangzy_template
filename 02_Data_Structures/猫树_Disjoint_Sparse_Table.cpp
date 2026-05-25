// ============================================================
// Category: 数据结构 (Data Structures)
// Template: 猫树 (Disjoint Sparse Table)
// Description: 猫树 (Disjoint Sparse Table)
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


template<typename T, typename F>
struct DisjointSparseTable {
  int n; vector<vector<T>> mat; F func;
  DisjointSparseTable(const vector<T> &a, const F &f) : n((int)a.size()), func(f) {
    mat.push_back(a);
    for (int p = 1; (1 << p) < n; p++) {
      mat.emplace_back(n);
      for (int mid = 1 << p; mid < n; mid += 1 << (p + 1)) {
        mat[p][mid - 1] = a[mid - 1];
        for (int j = mid - 2; j >= mid - (1 << p); j--)
        mat[p][j] = func(a[j], mat[p][j + 1]);
        mat[p][mid] = a[mid];
        for (int j = mid + 1; j < min(n, mid + (1 << p)); j++)
        mat[p][j] = func(mat[p][j - 1], a[j]);
      }
    }
  }
  T query(int l, int r) const { // [l, r)
    if (r - l == 1) return mat[0][l];
    int p = __lg((unsigned)(l ^ (r - 1)));
    return func(mat[p][l], mat[p][r - 1]);
  }
};
