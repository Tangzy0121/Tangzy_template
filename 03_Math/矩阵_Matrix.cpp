// ============================================================
// Category: 数学 (Mathematics)
// Template: 矩阵 (Matrix)
// Description: 矩阵 (Matrix)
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
struct Matrix {
  int n; vector<vector<T>> a;
  Matrix(int n_) : n(n_), a(n, vector<T>(n)) {}
  Matrix(int n_, const vector<vector<T>> &v) : n(n_), a(v) {}
  Matrix operator*(const Matrix &rhs) const {
    Matrix res(n);
    for (int i = 0; i < n; i++)
    for (int k = 0; k < n; k++)
    if (a[i][k] != 0)
    for (int j = 0; j < n; j++)
    res.a[i][j] += a[i][k] * rhs.a[k][j];
    return res;
  }
  Matrix pow(long long k) const {
    Matrix res(n), base = *this;
    for (int i = 0; i < n; i++) res.a[i][i] = 1;
    for (; k; k >>= 1, base = base * base) if (k & 1) res = res * base;
    return res;
  }
  vector<T>& operator[](int i) { return a[i]; }
  const vector<T>& operator[](int i) const { return a[i]; }
};
