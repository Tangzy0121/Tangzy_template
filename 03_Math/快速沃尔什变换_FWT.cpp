// ============================================================
// Category: 数学 (Mathematics)
// Template: 快速沃尔什变换 (FWT)
// Description: 快速沃尔什变换 (FWT)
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
void fwt_or(vector<T> &a, bool invert) {
  int n = a.size();
  for (int len = 1; len < n; len <<= 1)
  for (int i = 0; i < n; i += len * 2)
  for (int j = 0; j < len; j++)
  if (invert) a[i + j + len] -= a[i + j];
  else a[i + j + len] += a[i + j];
}
template<typename T>
void fwt_and(vector<T> &a, bool invert) {
  int n = a.size();
  for (int len = 1; len < n; len <<= 1)
  for (int i = 0; i < n; i += len * 2)
  for (int j = 0; j < len; j++)
  if (invert) a[i + j] -= a[i + j + len];
  else a[i + j] += a[i + j + len];
}
template<typename T>
void fwt_xor(vector<T> &a, bool invert) {
  int n = a.size();
  for (int len = 1; len < n; len <<= 1)
  for (int i = 0; i < n; i += len * 2)
  for (int j = 0; j < len; j++) {
    T u = a[i + j], v = a[i + j + len];
    a[i + j] = u + v; a[i + j + len] = u - v;
  }
  if (invert) { T inv = T(1) / T(n);
    for (auto &x : a) x *= inv;
  }
}
