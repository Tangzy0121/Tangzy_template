// ============================================================
// Category: 数学 (Mathematics)
// Template: 中国剩余定理 (CRT + exCRT)
// Description: 中国剩余定理 (CRT + exCRT)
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


// exCRT: 合并 x = r1 (mod m1) 和 x = r2 (mod m2)
pair<i64, i64> merge_crt(i64 r1, i64 m1, i64 r2, i64 m2) {
  auto [x, y, g] = exgcd(m1, m2);
  if ((r2 - r1) % g) return {-1, -1}; // 无解
  i64 lcm = m1 / g * m2;
  i64 t = (__int128)(r2 - r1) / g * x % (m2 / g);
  i64 r = (r1 + (__int128)m1 * t) % lcm;
  if (r < 0) r += lcm;
  return {r, lcm};
}
// 批量: 逐个合并, 返回 {true, a, m} 或 {false, 0, 0}
