// ============================================================
// Category: 数学 (Mathematics)
// Template: 数论杂项 (Miscellaneous Number Theory) - 快速 GCD 与 扩展 GCD (Fast GCD \& exGCD)
// Description: 数论杂项 (Miscellaneous Number Theory) - 快速 GCD 与 扩展 GCD (Fast GCD \& exGCD)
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
T fastGcd(T a, T b) {
  if (a == 0 || b == 0) return a | b;
  T k = __builtin_ctzll(a | b);
  a >>= __builtin_ctzll(a);
  for (; b; b -= a) {
    b >>= __builtin_ctzll(b);
    if (a > b) swap(a, b);
  }
  return a << k;
}

template<typename T>
array<T, 3> exgcd(T a, T b) {
  if (b == 0) return {1, 0, a};
  auto [x, y, g] = exgcd(b, a % b);
  return {y, x - a / b * y, g};
}

template<typename T>
T invGcd(T a, T n) {
  return (exgcd(a, n)[0] + n) % n;
}
