// ============================================================
// Category: 数学 (Mathematics)
// Template: 数论基础 (Number Theory Foundations) - 约数枚举 (Divisor Enumeration)
// Description: 数论基础 (Number Theory Foundations) - 约数枚举 (Divisor Enumeration)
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


constexpr int MX = 1000001;
vector<int> divisors[MX];
void init_divisors() {
  for (int i = 1; i < MX; i++) {
    for (int j = i; j < MX; j += i) divisors[j].push_back(i);
  }
}
