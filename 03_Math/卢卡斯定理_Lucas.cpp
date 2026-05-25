// ============================================================
// Category: 数学 (Mathematics)
// Template: 卢卡斯定理 (Lucas)
// Description: 模 p 为质数时, C(n,m) \equiv C(n/p, m/p) \cdot C(n \bmod p, m \bmod p) \pmod p。适用于 n,m 很大但 p 较小的情况。 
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


template<typename Z>
Z lucas(i64 n, i64 m, int p) {
  if (m == 0) return Z(1);
  return lucas<Z>(n / p, m / p, p) * comb.binom(n % p, m % p);
}
