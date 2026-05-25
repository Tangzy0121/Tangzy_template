// ============================================================
// Category: 数学 (Mathematics)
// Template: 自适应辛普森积分 (Adaptive Simpson)
// Description: 自适应辛普森积分 (Adaptive Simpson)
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


double simpson(auto &&f, double l, double r) {
  return (r - l) / 6 * (f(l) + 4 * f((l + r) / 2) + f(r));
}
double asr(auto &&f, double l, double r, double eps, double A) {
  double mid = (l + r) / 2;
  double L = simpson(f, l, mid), R = simpson(f, mid, r);
  if (fabs(L + R - A) <= 15 * eps) return L + R + (L + R - A) / 15;
  return asr(f, l, mid, eps / 2, L) + asr(f, mid, r, eps / 2, R);
}
double Simpson(auto &&f, double l, double r, double eps = 1e-9) {
  return asr(f, l, r, eps, simpson(f, l, r));
}
