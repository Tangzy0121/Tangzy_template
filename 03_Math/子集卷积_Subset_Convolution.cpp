// ============================================================
// Category: 数学 (Mathematics)
// Template: 子集卷积 (Subset Convolution)
// Description: 子集卷积 (Subset Convolution)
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
vector<T> subsetConvolution(const vector<T>& a, const vector<T>& b) {
  int n = a.size(), k = __lg(n);
  vector f(k + 1, vector<T>(n, 0));
  vector g(k + 1, vector<T>(n, 0));

  for (int mask = 0; mask < n; mask++) {
    int pc = __builtin_popcount(mask);
    f[pc][mask] = a[mask];
    g[pc][mask] = b[mask];
  }

  for (int i = 0; i <= k; i++) {
    fwtOr(f[i], false);
    fwtOr(g[i], false);
  }

  vector h(k + 1, vector<T>(n, 0));
  for (int i = 0; i <= k; i++) {
    for (int j = 0; j <= i; j++) {
      for (int mask = 0; mask < n; mask++) {
        h[i][mask] += f[j][mask] * g[i - j][mask];
      }
    }
  }

  for (int i = 0; i <= k; i++) fwtOr(h[i], true);

  vector<T> res(n);
  for (int mask = 0; mask < n; mask++) {
    res[mask] = h[__builtin_popcount(mask)][mask];
  }
  return res;
}
