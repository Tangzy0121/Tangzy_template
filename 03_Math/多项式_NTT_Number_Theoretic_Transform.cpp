// ============================================================
// Category: 数学 (Mathematics)
// Template: 多项式 NTT (Number Theoretic Transform)
// Description: 多项式 NTT (Number Theoretic Transform)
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


using Z = ModInt<998244353>;
vector<Z> roots{0, 1};

void ensure_roots(int n) {
  if (int(roots.size()) >= n) return;
  int k = __lg(roots.size());
  roots.resize(n);
  for (int i = 1 << k; i < n; i++) {
    if (i == (1 << __lg(i))) roots[i] = Z(3).pow((Z::mod() - 1) / (2 * i));
    else roots[i] = roots[i & -i] * roots[i ^ (i & -i)];
  }
}

void ntt(vector<Z> &a, bool invert) {
  int n = a.size(); ensure_roots(n);
  for (int i = 1, j = 0; i < n; i++) {
    int bit = n >> 1;
    for (; j & bit; bit >>= 1) j ^= bit;
    j ^= bit; if (i < j) swap(a[i], a[j]);
  }
  for (int len = 1; len < n; len <<= 1) {
    for (int i = 0; i < n; i += len * 2) {
      for (int j = 0; j < len; j++) {
        Z u = a[i + j], v = a[i + j + len] * roots[len + j];
        a[i + j] = u + v; a[i + j + len] = u - v;
      }
    }
  }
  if (invert) { reverse(a.begin() + 1, a.end());
    Z inv_n = Z(n).inv();
    for (auto &x : a) x *= inv_n;
  }
}
vector<Z> convolution(vector<Z> a, vector<Z> b) {
  int n = 1; while (n < int(a.size() + b.size()) - 1) n <<= 1;
  a.resize(n); b.resize(n); ntt(a, false); ntt(b, false);
  for (int i = 0; i < n; i++) a[i] *= b[i];
  ntt(a, true); a.resize(int(a_.size() + b_.size()) - 1);
  return a;
}
