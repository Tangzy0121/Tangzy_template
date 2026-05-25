// ============================================================
// Category: 数学 (Mathematics)
// Template: 原根 \& BSGS
// Description: 原根 \& BSGS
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


i64 primitive_root(i64 p) { // p 为质数
  vector<i64> factors; i64 phi = p - 1, x = phi;
  for (i64 i = 2; i * i <= x; i++) {
    if (x % i == 0) {
      factors.push_back(i);
      while (x % i == 0) x /= i;
    }
  }
  if (x > 1) factors.push_back(x);
  for (i64 g = 2; g < p; g++) {
    bool ok = true;
    for (i64 f : factors) {
      if (Z(g).pow(phi / f) == 1) {
        ok = false;
        break;
      }
    }
    if (ok) return g;
  }
  return -1;
}

i64 BSGS(i64 a, i64 b, i64 p) { // a^x = b mod p
  i64 m = sqrt(p) + 1;
  unordered_map<i64, i64> mp;
  i64 cur = 1;
  for (i64 i = 0; i < m; i++) {
    if (!mp.count(cur)) mp[cur] = i;
    cur = cur * a % p;
  }
  i64 factor = Z(a).inv().pow(m).val();
  cur = b;
  for (i64 i = 0; i < m; i++) {
    if (mp.count(cur)) return i * m + mp[cur];
    cur = cur * factor % p;
  }
  return -1;
}
