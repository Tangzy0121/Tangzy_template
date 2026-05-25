// ============================================================
// Category: 字符串 (Strings)
// Template: 字符串哈希 (String Hash)
// Description: 字符串哈希 (String Hash)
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


using u64 = uint64_t;
mt19937_64 rng_hash(chrono::steady_clock::now().time_since_epoch().count());

struct StringHash {
  int n; static const u64 MOD = (1ULL << 61) - 1;
  u64 base; vector<u64> h, p;
  static u64 mul(u64 a, u64 b) {
    u64 a1 = a >> 31, a0 = a & ((1ULL << 31) - 1);
    u64 b1 = b >> 31, b0 = b & ((1ULL << 31) - 1);
    u64 m = a1 * b0 + a0 * b1;
    return (a1 * b1 << 1) + a0 * b0 + ((m & ((1ULL << 30) - 1)) << 31) + (m >> 30);
  }
  StringHash(const string &s) : n(s.size()) {
    base = rng_hash() % (MOD - 100) + 100;
    h.resize(n + 1); p.resize(n + 1); p[0] = 1;
    for (int i = 0; i < n; i++) {
      h[i + 1] = (mul(h[i], base) + s[i]) % MOD;
      p[i + 1] = mul(p[i], base);
    }
  }
  u64 get(int l, int r) { // [l, r)
    return (h[r] - mul(h[l], p[r - l]) + MOD) % MOD;
  }
  bool same(int l1, int r1, int l2, int r2) {
    return get(l1, r1) == get(l2, r2);
  }
};
