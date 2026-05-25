// ============================================================
// Category: 数学 (Mathematics)
// Template: 数论杂项 (Miscellaneous Number Theory) - 欧拉函数与扩展欧拉定理 (Phi \& Extended Euler Theorem)
// Description: 数论杂项 (Miscellaneous Number Theory) - 欧拉函数与扩展欧拉定理 (Phi \& Extended Euler Theorem)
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


struct Phi {
  size_t N;
  vector<unsigned> phi;
  vector<unsigned> min_prime;
  vector<size_t> primes;
  Phi(int n) : N(n), phi(n + 1), min_prime(n + 1) {
    phi[1] = 1;
    for (size_t i = 2; i <= N; i ++) {
      if (min_prime[i] == 0) {
        min_prime[i] = i;
        phi[i] = i - 1;
        primes.push_back(i);
      }
      for (auto p : primes) {
        if (p > min_prime[i] || i * p > N) break;
        min_prime[i * p] = p;
        phi[i * p] = phi[i] * (p - (min_prime[i] != p));
      }
    }
  }
  size_t operator[](size_t x) {
    if (x <= N) return phi[x];
    size_t phi_val = x;
    for (auto p : primes) {
      if (p * p > x) break;
      if (x % p == 0) {
        phi_val = phi_val / p * (p - 1);
        while (x % p == 0) x /= p;
      }
    }
    if (x > 1) phi_val = phi_val / x * (x - 1);
    return phi_val;
  }

  template<typename T>
  static T mod(T x, T m) { return x >= m ? x % m + m : x; }

  template<typename T>
  static T qpow(T a, T b, T m) {
    a = mod(a, m);
    T res = 1;
    for (; b; b >>= 1, a = mod(a * a, m)) {
      if (b & 1) res = mod(res * a, m);
    }
    return res;
  }
} phi(1e5);
