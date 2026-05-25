// ============================================================
// Category: 数学 (Mathematics)
// Template: 数论基础 (Number Theory Foundations) - 质因数分解 (Prime Factorization)
// Description: 数论基础 (Number Theory Foundations) - 质因数分解 (Prime Factorization)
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


// 1. 预处理不同质因子
constexpr int MX = 1000001;
vector<int> prime_factors[MX];
void init_prime_factors() {
  for (int i = 2; i < MX; i++) {
    if (prime_factors[i].empty()) {
      for (int j = i; j < MX; j += i) prime_factors[j].push_back(i);
    }
  }
}

// 2. 基于 LPF 的 O(log x) 分解
int lpf[MX];
void init_lpf() {
  for (int i = 2; i < MX; i++) {
    if (lpf[i] == 0) {
      for (int j = i; j < MX; j += i) if (lpf[j] == 0) lpf[j] = i;
    }
  }
}
vector<pair<int, int>> prime_factorization(int x) {
  vector<pair<int, int>> res;
  while (x > 1) {
    int p = lpf[x], e = 0;
    while (x % p == 0) {
      x /= p;
      e++;
    }
    res.emplace_back(p, e);
  }
  return res;
}
