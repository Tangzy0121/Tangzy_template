// ============================================================
// Category: 数学 (Mathematics)
// Template: 数论基础 (Number Theory Foundations) - 素数判定 (Prime Testing)
// Description: 数论基础 (Number Theory Foundations) - 素数判定 (Prime Testing)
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


// 试除法 O(sqrt(n))
bool is_prime(long long n) {
  if (n < 2) return false;
  for (long long i = 2; i * i <= n; i++) if (n % i == 0) return false;
  return true;
}

// 线性筛模板 (预处理)
vector<int> minp, primes;
void sieve(int n) {
  minp.assign(n + 1, 0); primes.clear();
  for (int i = 2; i <= n; i++) {
    if (minp[i] == 0) {
      minp[i] = i;
      primes.push_back(i);
    }
    for (auto p : primes) {
      if (i * p > n) break;
      minp[i * p] = p;
      if (p == minp[i]) break;
    }
  }
}
bool isPrime(int n) { return minp[n] == n; }
