// ============================================================
// Category: 数学 (Mathematics)
// Template: 类欧几里得算法
// Description: f(a,b,c,n) = \sum_{i=0}^n \lfloor\frac{ai+b}{c}\rfloor, O(log n) 递归。类似可求平方和。 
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


// sum_{i=0}^n floor((a*i + b) / c)
i64 floor_sum(i64 a, i64 b, i64 c, i64 n) {
  i64 res = 0;
  if (a >= c) {
    res += (a / c) * n * (n + 1) / 2;
    a %= c;
  }
  if (b >= c) {
    res += (b / c) * (n + 1);
    b %= c;
  }
  i64 m = (a * n + b) / c;
  if (m == 0) return res;
  return res + n * m - floor_sum(c, c - b - 1, a, m - 1);
}
