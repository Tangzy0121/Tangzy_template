// ============================================================
// Category: 数学 (Mathematics)
// Template: 莫比乌斯反演
// Description: 莫比乌斯反演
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


struct Mobius {
  int n; vector<int> mu, primes, minp;
  Mobius(int n_) : n(n_), mu(n + 1, 1), minp(n + 1) {
    for (int i = 2; i <= n; i++) {
      if (!minp[i]) {
        minp[i] = i;
        mu[i] = -1;
        primes.push_back(i);
      }
      for (int p : primes) {
        if (1LL * i * p > n) break;
        minp[i * p] = p;
        if (i % p == 0) {
          mu[i * p] = 0;
          break;
        }
        mu[i * p] = -mu[i];
      }
    }
  }
};
