// ============================================================
// Category: 数学 (Mathematics)
// Template: 高斯消元 (Gaussian Elimination)
// Description: 高斯消元 (Gaussian Elimination)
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
struct Gauss {
  int n, m; vector<vector<T>> a;
  Gauss(int n_, int m_) : n(n_), m(m_), a(n, vector<T>(m)) {}
  vector<T>& operator[](int i) { return a[i]; }
  void set_row(int i, const vector<T> &coeff, T rhs) {
    for (int j = 0; j < m - 1; j++) a[i][j] = coeff[j];
    a[i][m - 1] = rhs;
  }
  pair<int, bool> eliminate() { // returns {rank, has_infinite_solutions}
    int rank = 0; T det = 1;
    for (int col = 0; col < m - 1 && rank < n; col++) {
      int pivot = -1;
      for (int i = rank; i < n; i++) if (a[i][col] != 0) {
        pivot = i;
        break;
      }
      if (pivot == -1) continue;
      swap(a[rank], a[pivot]); if (rank != pivot) det = -det;
      det *= a[rank][col];
      T inv = a[rank][col].inv();
      for (int j = col; j < m; j++) a[rank][j] *= inv;
      for (int i = 0; i < n; i++) if (i != rank && a[i][col] != 0) {
        T factor = a[i][col];
        for (int j = col; j < m; j++) a[i][j] -= factor * a[rank][j];
      }
      rank++;
    }
    for (int i = rank; i < n; i++) if (a[i][m - 1] != 0) return {rank, false}; // 无解
    return {rank, rank < m - 1};
  }
  vector<T> solve() { vector<T> x(m - 1);
    for (int i = 0; i < m - 1; i++) x[i] = (i < n ? a[i][m - 1] : T(0));
    return x;
  }
};
