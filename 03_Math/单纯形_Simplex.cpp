// ============================================================
// Category: 数学 (Mathematics)
// Template: 单纯形 (Simplex)
// Description: 单纯形 (Simplex)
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
struct Simplex {
  int n, m;
  vector<vector<T>> a;
  vector<int> basis;
  int rows, cols;
  static constexpr T eps = 1e-9;

  Simplex(int n, int m) : n(n), m(m) {
    rows = m + 1; cols = n + m + 1;
    a.assign(rows, vector<T>(cols, 0));
    basis.resize(m);
    for (int i = 0; i < m; i++) {
      a[i][n + i] = 1;
      basis[i] = n + i;
    }
  }

  void setObjective(const vector<T>& c) {
    for (int j = 0; j < n; j++) a[rows - 1][j] = -c[j];
  }

  void addConstraint(const vector<T>& coeff, T rhs) {
    static int rowIdx = 0;
    for (int j = 0; j < n; j++) a[rowIdx][j] = coeff[j];
    a[rowIdx][cols - 1] = rhs;
    rowIdx++;
  }

  int pivot(int r, int c) {
    T piv = a[r][c];
    for (int j = 0; j < cols; j++) a[r][j] /= piv;
    for (int i = 0; i < rows; i++) {
      if (i != r && fabs(a[i][c]) > eps) {
        T factor = a[i][c];
        for (int j = 0; j < cols; j++) a[i][j] -= factor * a[r][j];
      }
    }
    basis[r] = c;
    return 0;
  }

  int solve() {
    while (true) {
      int c = -1;
      for (int j = 0; j < cols - 1; j++) {
        if (a[rows - 1][j] < -eps && (c == -1 || a[rows - 1][j] < a[rows - 1][c])) c = j;
      }
      if (c == -1) break;
      int r = -1; T minRatio = numeric_limits<T>::max();
      for (int i = 0; i < rows - 1; i++) {
        if (a[i][c] > eps) {
          T ratio = a[i][cols - 1] / a[i][c];
          if (ratio < minRatio) { minRatio = ratio; r = i; }
        }
      }
      if (r == -1) return 1;
      pivot(r, c);
    }
    return 0;
  }

  T optimalValue() { return a[rows - 1][cols - 1]; }

  vector<T> solution() {
    vector<T> x(n, 0);
    for (int i = 0; i < m; i++) {
      if (basis[i] < n) x[basis[i]] = a[i][cols - 1];
    }
    return x;
  }
};
