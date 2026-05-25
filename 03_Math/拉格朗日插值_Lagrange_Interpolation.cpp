// ============================================================
// Category: 数学 (Mathematics)
// Template: 拉格朗日插值 (Lagrange Interpolation)
// Description: 拉格朗日插值 (Lagrange Interpolation)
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
T lagrange(const vector<int> &xs, const vector<T> &ys, int k) {
  T res = 0; int n = (int)xs.size();
  for (int i = 0; i < n; i++) {
    T num = ys[i], den = 1;
    for (int j = 0; j < n; j++) if (i != j) {
      num *= (k - xs[j]); den *= (xs[i] - xs[j]);
    }
    res += num / den;
  }
  return res;
}
// 优化: 当 xs 是连续整数 [0,n-1] 时, 预处理 fac/invfac 可 O(n)
